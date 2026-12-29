// A level's treasures. See level_treasures.hpp.
#include "level_treasures.hpp"
#include "../home/memory.hpp"
#include "../home/system.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

void LevelTreasures::clear()
{
	home::fill(gb_, &text_.tile_buffer(), 0, 16 * TILE_SIZE);
	home::fill(gb_, treasure_ids(), 0, 0x10);
}

void LevelTreasures::load_ids()
{
	const auto ids = static_cast<uint16_t>(rom::LEVEL_TREASURE_I_DS.addr + static_cast<uint8_t>(progress_.ow_level() * 4));
	for (int i = 0; i < NUM_LEVEL_TREASURES; i++)
		treasure_ids()[i] = mem_[static_cast<uint16_t>(ids + i)];
}

void LevelTreasures::load_pals()
{
	auto pal = [this](uint8_t treasure) { return (rom::TREASURE_OB_PALS.at(gb_) + treasure)[0]; };
	collection_.level_grey_treasure_pal() = pal(collection_.level_grey_treasure_id());
	collection_.level_red_treasure_pal() = pal(collection_.level_red_treasure_id());
	collection_.level_green_treasure_pal() = pal(collection_.level_green_treasure_id());
	collection_.level_blue_treasure_pal() = pal(collection_.level_blue_treasure_id());
}

// Its 4 tiles to dest; gives the last byte copied. The offset is id * $40
// only for an id under $80: the asm rotates bit 7 back in at the bottom.
uint8_t LevelTreasures::load_tiles_of(uint8_t treasure, uint8_t *&dest)
{
	const auto rotated = static_cast<uint8_t>(treasure << 2 | treasure >> 7);
	const auto offset = static_cast<uint16_t>((treasure & 0x40) << 6 | rotated << 4);
	const uint8_t last = home::copy(gb_, rom::TREASURE_GFX.at(gb_) + offset, dest, 4 * TILE_SIZE);
	dest += 4 * TILE_SIZE;
	return last;
}

void LevelTreasures::load_tiles()
{
	uint8_t *dest = &text_.tile_buffer();
	load_tiles_of(collection_.level_grey_treasure_id(), dest);
	load_tiles_of(collection_.level_red_treasure_id(), dest);
	load_tiles_of(collection_.level_green_treasure_id(), dest);
	const uint8_t last = load_tiles_of(collection_.level_blue_treasure_id(), dest);
	load_tiles_of(last, dest); // bug: a fifth, of whatever a holds
}

void LevelTreasures::copy_ids_to_bottom_bar()
{
	home::copy(gb_, treasure_ids(), &collection_.bottom_bar_treasure_i_ds(), NUM_LEVEL_TREASURES);
}

// A mark in the bar if the level's musical coins are all collected
void LevelTreasures::show_musical_coins()
{
	if (!home::level_musical_coins_collected(gb_))
		return;
	map_bars_.bottom_bar_flags() |= 1 << 6;
	scene_objects_.compass_obj_state() = 0;
	scene_objects_.compass_obj_script_var() = 0;
}

void LevelTreasures::hide_uncollected()
{
	const uint8_t collected = progress_.key_and_treasure_flags() >> 4;
	for (int i = 0; i < NUM_LEVEL_TREASURES; i++) {
		if (!(collected >> i & 1))
			treasure_ids()[i] = TREASURE_NONE;
	}
}

void LevelTreasures::look_up_collected()
{
	if (on_level())
		load_flags();
}

// Which are collected, to wKeyAndTreasureFlags
void LevelTreasures::load_flags()
{
	static constexpr uint8_t BITS[] = {GREY_TREASURE_F, RED_TREASURE_F, GREEN_TREASURE_F, BLUE_TREASURE_F};
	progress_.key_and_treasure_flags() = 0;
	const auto offset = static_cast<uint8_t>((progress_.ow_level() - 1) * 4); // no ids for level 0
	const RomPtr ids = rom::LEVEL_TREASURE_I_DS.at(gb_) + NUM_LEVEL_TREASURES + offset;
	for (int i = 0; i < NUM_LEVEL_TREASURES; i++) {
		if (home::is_treasure_collected(gb_, ids[i]))
			progress_.key_and_treasure_flags() |= 1 << BITS[i];
	}
}

void LevelTreasures::load_time_attack_score()
{
	if (!on_level())
		return;
	const Big16 &time = progress_.best_time((progress_.ow_level() - 1) & 0x7f);
	progress_.time_attack_score_hi() = time.hi();
	progress_.time_attack_score_lo() = time.lo();
}

void LevelTreasures::load_for_level()
{
	clear();
	load_ids();
	load_pals();
	load_tiles();
	set_vram1(false);
	home::copy(gb_, &text_.tile_buffer(), v0Tiles1 + 0x10 * TILE_SIZE, 0x100);
}

// In time attack the bar shows the best time instead
void LevelTreasures::load_for_bottom_bar()
{
	if (map_path_.map_side_level_id() >= OW_EXITS)
		return;
	clear();
	show_musical_coins();
	look_up_collected();
	if (progress_.game_mode_flags() & (1 << MODE_TIME_ATTACK_F)) {
		load_time_attack_score();
		return;
	}
	load_ids();
	copy_ids_to_bottom_bar();
	hide_uncollected();
	load_pals();
	load_tiles();
	vblank_.scene_tiles().set(&text_.tile_buffer(), 0x0900, 0x10 - 1); // 16 tiles
}

} // namespace wl3::overworld
