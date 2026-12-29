// Small map routines (day_night.asm, crayon_flags.asm, init.asm,
// best_times/common.asm) the overworld modules call; see overworld.hpp.
#include "overworld.hpp"

#include "../cutscenes/cutscenes.hpp"
#include "../home/memory.hpp"
#include "../routines.hpp"
#include "../home/system.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

void switch_day_night(GB *gb)
{
	const state::Progress progress(gb);
	progress.day_night() = static_cast<uint8_t>(progress.day_night() ^ (1 << 4));
}

// the East side stays by day without the Sun Medallion
void do_day_night_spell(GB *gb)
{
	const state::MapPath map_path(gb);
	const state::Game game(gb);
	const state::Progress progress(gb);
	if (map_path.cur_map_side() == EAST && !game.got_sun_medallion()) {
		progress.day_night() = static_cast<uint8_t>(progress.day_night() & ~(1 << 4));
		return;
	}
	switch_day_night(gb);
}

// the crayons' bits of wTreasuresCollected (they span two bytes)
void get_crayon_flags(GB *gb)
{
	const state::Progress progress(gb);
	constexpr int HIGH = CRAYON_YELLOW_T / 8;
	uint8_t flags = static_cast<uint8_t>(progress.treasures_collected(HIGH) << 2 | progress.treasures_collected(HIGH - 1) >> 6);
	progress.crayon_flags() = flags & 0x7f;
}

// Func_80bd9: no BG priority for the tile at (0, 14) and the 3x4 block
// at (0, 15) of wAttrmap
void clear_bottom_left_bg_priority(GB *gb)
{
	const state::Map map(gb);
	auto clear = [&](int row, int col) { *map.attributes(row, col) &= ~(1 << B_BG_PRIO); };
	clear(14, 0);
	for (int row = 15; row < 19; row++)
		for (int col = 0; col < 3; col++)
			clear(row, col);
}

// Func_803e6: back from a level (not an exit), the save (or the perfect
// screen)
void save_after_level(GB *gb)
{
	const state::Game game(gb);
	const state::MapBars map_bars(gb);
	const state::MapPath map_path(gb);
	if (!game.transition_param() || map_bars.ow_bars_state() || map_path.map_side_level_id() >= OW_EXITS)
		return;
	home::save_game_or_enter_perfect_screen(gb);
}

// Func_80de0: start in time attack opens the best times
void check_best_times(GB *gb)
{
	const state::Progress progress(gb);
	const state::Input input(gb);
	const state::Game game(gb);
	if ((progress.game_mode_flags() & (1 << MODE_TIME_ATTACK_F)) && (input.pressed() & (1 << B_PAD_START)))
		game.sub_state() = SST_OVERWORLD_BEST_TIMES;
}

// DrawCoinCount (bank26.asm): wNumCoins's three BCD digits as tiles, from
// NumbersGfx (two tiles a digit) to v0Tiles1 tile $0a on
void draw_coin_count(GB *gb)
{
	const state::Progress progress(gb);
	uint8_t digits[3] = {static_cast<uint8_t>(progress.num_coins().hi() & 0x0f),
		static_cast<uint8_t>(progress.num_coins().lo() >> 4), static_cast<uint8_t>(progress.num_coins().lo() & 0x0f)};
	uint16_t dest = v0Tiles1 + 0xa * TILE_SIZE;
	for (uint8_t digit : digits) {
		home::copy(gb, rom::NUMBERS_GFX.at(gb) + (digit * 0x20), dest, 0x20);
		dest += 0x20;
	}
}

// GetLevelThatContainsTreasure (bank26.asm): LevelTreasureIDs has 4 a
// level; searched until found
uint8_t level_with_treasure(GB *gb, uint8_t treasure)
{
	Memory mem(gb);
	uint16_t at = rom::LEVEL_TREASURE_I_DS.addr;
	uint8_t index = 0xff;
	do {
		index++;
		if (at >= 0x4000) { // a fuzzed one, not in the table
			impossible(gb);
			break;
		}
	} while (mem[at++] != treasure);
	return index >> 2;
}

// CheckIfEventHasCutscene (cutscene/init.asm): wCurEvent to
// wEventWithCutscene if its CutsceneInitFunctions entry isn't
// NoInitCutscene, else 0
void check_if_event_has_cutscene(GB *gb)
{
	const state::Progress progress(gb);
	uint8_t event = progress.cur_event();
	progress.event_with_cutscene() = 0;
	uint16_t init = rom::CUTSCENE_INIT_FUNCTIONS.at(gb).word(event * 2);
	if (init != rom::NO_INIT_CUTSCENE)
		progress.event_with_cutscene() = event;
}

// _InitCutscene (cutscene/init.asm): the screen off and cleared, the
// cutscene's V-Blank function and init, then the LCD back on (with the
// flags the cutscene asked flipped)
void init_cutscene(GB *gb)
{
	const state::VBlank vblank(gb);
	const state::SceneObjects scene_objects(gb);
	const state::Map map(gb);
	const state::MapPals map_pals(gb);
	const state::Game game(gb);
	home::disable_lcd(gb);
	home::clear_virtual_oam(gb);
	stop_music2(gb);
	home::fill(gb, &vblank.lcdc_flags_to_flip(), 0, 0x30);
	set_vblank_cutscene(gb);
	cutscenes::load(gb);
	Display(gb).scroll_to(0, 0);
	scene_objects.unused_2d801() = 0;
	map.scene_step() = 0; // the scene's step and its frames
	map.scene_frames() = 0;
	map_pals.config1_total_steps() = 0;
	map_pals.config2_total_steps() = 0;
	Display(gb).show(static_cast<uint8_t>((LCDC_BG_ON | LCDC_OBJ_ON | LCDC_OBJ_16 | LCDC_WIN_9C00 | LCDC_ON) ^ vblank.lcdc_flags_to_flip()));
	vblank.lcdc_flags_to_flip() = 0;
	++game.sub_state();
}

// SetObjPositionToLevelCoords (treasure_collection/common.asm): a scene
// object's y and x at a level of the current map side (inc e between them)
void set_obj_position_to_level_coords(GB *gb, SceneObject obj, uint8_t level)
{
	Memory mem(gb);
	uint16_t coords = map_level_coords(gb, level);
	obj.y() = mem[coords];
	obj.x() = mem[static_cast<uint16_t>(coords + 1)];
}

// MapLevelCoords: a pointer per map side to its levels' coordinates, two
// words a level (GetCthWordFromAthTable with c = level * 2)
uint16_t map_level_coords(GB *gb, uint8_t level)
{
	const state::MapPath map_path(gb);
	uint16_t side = rom::MAP_LEVEL_COORDS.at(gb).word(map_path.cur_map_side() * 2);
	return static_cast<uint16_t>(side + static_cast<uint8_t>(level * 2) * 2);
}

} // namespace wl3::overworld
