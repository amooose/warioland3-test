// A level's treasures. See level_treasures.hpp.
#include "level_treasures.hpp"
#include "../home/memory.hpp"
#include "../home/system.hpp"

namespace wl3::overworld {

void LevelTreasures::clear()
{
	home::fill(gb_, wTileBuffer, 0, 16 * TILE_SIZE);
	home::fill(gb_, wLevelTreasureIDs, 0, 0x10);
}

void LevelTreasures::load_ids()
{
	const auto ids = static_cast<uint16_t>(ADDR_LevelTreasureIDs + static_cast<uint8_t>(mem_.ow_level() * 4));
	for (int i = 0; i < NUM_LEVEL_TREASURES; i++)
		mem_[static_cast<uint16_t>(wLevelTreasureIDs + i)] = mem_[static_cast<uint16_t>(ids + i)];
}

void LevelTreasures::load_pals()
{
	auto pal = [this](uint8_t treasure) { return (ROM(gb_, TreasureOBPals) + treasure)[0]; };
	mem_.level_grey_treasure_pal() = pal(mem_.level_grey_treasure_id());
	mem_.level_red_treasure_pal() = pal(mem_.level_red_treasure_id());
	mem_.level_green_treasure_pal() = pal(mem_.level_green_treasure_id());
	mem_.level_blue_treasure_pal() = pal(mem_.level_blue_treasure_id());
}

// Its 4 tiles to dest; gives the last byte copied. The offset is id * $40
// only for an id under $80: the asm rotates bit 7 back in at the bottom.
uint8_t LevelTreasures::load_tiles_of(uint8_t treasure, uint16_t &dest)
{
	const auto rotated = static_cast<uint8_t>(treasure << 2 | treasure >> 7);
	const auto offset = static_cast<uint16_t>((treasure & 0x40) << 6 | rotated << 4);
	const uint8_t last = home::copy(gb_, ROM(gb_, TreasureGfx) + offset, dest, 4 * TILE_SIZE);
	dest = static_cast<uint16_t>(dest + 4 * TILE_SIZE);
	return last;
}

void LevelTreasures::load_tiles()
{
	uint16_t dest = wTileBuffer;
	load_tiles_of(mem_.level_grey_treasure_id(), dest);
	load_tiles_of(mem_.level_red_treasure_id(), dest);
	load_tiles_of(mem_.level_green_treasure_id(), dest);
	const uint8_t last = load_tiles_of(mem_.level_blue_treasure_id(), dest);
	load_tiles_of(last, dest); // bug: a fifth, of whatever a holds
}

void LevelTreasures::copy_ids_to_bottom_bar()
{
	home::copy(gb_, wLevelTreasureIDs, wBottomBarTreasureIDs, NUM_LEVEL_TREASURES);
}

// A mark in the bar if the level's musical coins are all collected
void LevelTreasures::show_musical_coins()
{
	if (!home::level_musical_coins_collected(gb_))
		return;
	mem_.bottom_bar_flags() |= 1 << 6;
	mem_.compass_obj_state() = 0;
	mem_.compass_obj_unk7() = 0;
}

void LevelTreasures::hide_uncollected()
{
	const uint8_t collected = mem_.key_and_treasure_flags() >> 4;
	for (int i = 0; i < NUM_LEVEL_TREASURES; i++) {
		if (!(collected >> i & 1))
			mem_[static_cast<uint16_t>(wLevelTreasureIDs + i)] = TREASURE_NONE;
	}
}

void LevelTreasures::look_up_collected()
{
	if (on_level())
		farcall_load_flags();
}

// Which are collected, to wKeyAndTreasureFlags
void LevelTreasures::load_flags()
{
	static constexpr uint8_t BITS[] = {GREY_TREASURE_F, RED_TREASURE_F, GREEN_TREASURE_F, BLUE_TREASURE_F};
	mem_.key_and_treasure_flags() = 0;
	const uint8_t wram_bank = mem_[rWBK];
	mem_[rWBK] = BANK_wOWLevel;
	const auto offset = static_cast<uint8_t>((mem_.ow_level() - 1) * 4); // no ids for level 0
	const RomPtr ids = ROM(gb_, LevelTreasureIDs) + NUM_LEVEL_TREASURES + offset;
	for (int i = 0; i < NUM_LEVEL_TREASURES; i++) {
		if (home::is_treasure_collected(gb_, ids[i]))
			mem_.key_and_treasure_flags() |= 1 << BITS[i];
	}
	mem_[rWBK] = wram_bank;
}

void LevelTreasures::load_time_attack_score()
{
	if (!on_level())
		return;
	const auto score = static_cast<uint16_t>(wLevelTimeAttackScores + static_cast<uint8_t>((mem_.ow_level() - 1) * 2));
	mem_[w2d0ee] = mem_[score];
	mem_[w2d0ee + 1] = mem_[static_cast<uint16_t>(score + 1)];
}

void LevelTreasures::load_for_level()
{
	const uint8_t wram_bank = mem_[rWBK];
	mem_[rWBK] = 2; // BANK("WRAM2")
	clear();
	load_ids();
	load_pals();
	load_tiles();
	set_vram1(false);
	home::copy(gb_, wTileBuffer, v0Tiles1 + 0x10 * TILE_SIZE, 0x100);
	mem_[rWBK] = wram_bank;
}

// In time attack the bar shows the best time instead
void LevelTreasures::load_for_bottom_bar()
{
	if (mem_.map_side_level_id() >= OW_EXITS)
		return;
	clear();
	show_musical_coins();
	look_up_collected();
	if (mem_.game_mode_flags() & (1 << MODE_TIME_ATTACK_F)) {
		load_time_attack_score();
		return;
	}
	load_ids();
	copy_ids_to_bottom_bar();
	hide_uncollected();
	load_pals();
	load_tiles();
	mem_.hdma_source_hi() = static_cast<uint8_t>(wTileBuffer >> 8);
	mem_.hdma_source_lo() = static_cast<uint8_t>(wTileBuffer);
	mem_.hdma_dest_hi() = 0x09;
	mem_.hdma_dest_lo() = 0;
	mem_.hdma_mode() = 0x10 - 1; // 16 tiles
}

} // namespace wl3::overworld

using wl3::overworld::LevelTreasures;

PORT_EX(ClearTreasureData, 0, ALL_REGISTERS) { LevelTreasures(gb).clear(); }
PORT_EX(LoadLevelTreasures, 0, ALL_REGISTERS) { LevelTreasures(gb).load_ids(); }
PORT_EX(LoadTreasurePals, 0, ALL_REGISTERS) { LevelTreasures(gb).load_pals(); }
PORT_EX(LoadTreasureTiles, 0, ALL_REGISTERS) { LevelTreasures(gb).load_tiles(); }
PORT_EX(FillBottomBarTreasureIDs, 0, ALL_REGISTERS) { LevelTreasures(gb).copy_ids_to_bottom_bar(); }
PORT_EX(Func_9aaf4, 0, ALL_REGISTERS) { LevelTreasures(gb).show_musical_coins(); }
PORT_EX(WriteUncollectedBottomBarTreasureIDs, 0, ALL_REGISTERS) { LevelTreasures(gb).hide_uncollected(); }
PORT_EX(LoadLevelTreasureData, 0, ALL_REGISTERS) { LevelTreasures(gb).load_for_level(); }
PORT_EX(Func_9ab1c, 0, ALL_REGISTERS) { LevelTreasures(gb).look_up_collected(); }
PORT_EX(GetLevelTimeAttackScore, 0, ALL_REGISTERS) { LevelTreasures(gb).load_time_attack_score(); }
PORT_EX(Func_9aab5, 0, ALL_REGISTERS) { LevelTreasures(gb).load_for_bottom_bar(); }
PORT_EX(GetOWLevelCollectedTreasures, 0, ALL_REGISTERS) { LevelTreasures(gb).load_flags(); }
