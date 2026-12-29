// The overworld, part 1; see overworld.hpp.
#include "best_times.hpp"
#include "scene_objects.hpp"
#include "animations.hpp"
#include "bottom_bar.hpp"
#include "epilogue.hpp"
#include "events.hpp"
#include "golf_building.hpp"
#include "map_walk.hpp"
#include "palettes.hpp"
#include "scenes.hpp"
#include "temple_scene.hpp"
#include "top_bar.hpp"
#include "treasure_collection.hpp"
#include "overworld.hpp"

#include "../cutscenes/cutscenes.hpp"
#include "../engine/states.hpp"
#include "../data/overworld/overworld.hpp"

#include <initializer_list>

namespace wl3::overworld {

namespace {

constexpr uint8_t WRAM2 = 2;
constexpr uint8_t OW_LCDC_WIN = LCDC_ON | LCDC_WIN_9C00 | LCDC_WIN_ON | LCDC_OBJ_16 | LCDC_OBJ_ON | LCDC_BG_ON;
constexpr uint16_t OW_WRAM_SIZE = 0x07a0; // SIZEOF("OW WRAM"), from wOWPendingTileUpdate on

static_assert(SST_OVERWORLD_OW_SCENE == 5);
static_assert(SST_OVERWORLD_09 == 9);
static_assert(SST_OVERWORLD_CUTSCENE == 17);
static_assert(SST_OVERWORLD_GOLF_BUILDING == 32);
static_assert(NORTH == 0 && WEST == 1 && SOUTH == 2 && EAST == 3);
static_assert(TRANSITION_NEW_GAME == 0xff);

// a map side's graphics, tilemap and attrmap
struct MapSide {
	uint8_t gfx_bank;
	uint16_t gfx;
};

constexpr MapSide SIDE_GFX[4] = {
	{BANK_Overworld1Gfx, ADDR_Overworld1Gfx},
	{BANK_Overworld2Gfx, ADDR_Overworld2Gfx},
	{BANK_Overworld5Gfx, ADDR_Overworld5Gfx},
	{BANK_Overworld6Gfx, ADDR_Overworld6Gfx},
};

} // namespace

// ---------------------------------------------------------------------------
// common.asm, state_table.asm, level_select.asm

void Overworld::handle()
{
	run_state();

	// a level was chosen
	if (game_.state() != ST_LEVEL)
		return;
	play_sfx(gb_, SFX_SELECTION);
	select_level();
	uint8_t level = progress_.level();
	if (level == GOLF_BUILDING) {
		game_.state() = ST_GOLF_BUILDING;
	} else if (level == THE_TEMPLE) {
		sound_.sfx().hi() = 0xff; // stop_sfx
		sound_.sfx().lo() = 0x00;
	}
}

void Overworld::run_state()
{
	uint8_t state = game_.sub_state();
	switch (state) {
	// the fades in and out of each part of the map
	case 0: case 4: case 35:
		home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); // FastFadeToWhite
		return;
	case 2: case 6: case 37:
		home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); // SlowFadeFromWhite
		return;
	case 8: case 12: case 16: case 20: case 22: case 26: case 31:
		home::fade_bg_to_white(gb_, FADE_SPEED_NORMAL); // FadeBGToWhite_Normal
		return;
	case 10: case 14: case 18: case 24: case 28: case 33:
		home::darken_bg_to_pal(gb_, FADE_SPEED_NORMAL); // DarkenBGToPal_Normal
		return;
	case 1: init(); return;
	case 3: wait_for_a(); return;
	case SST_OVERWORLD_OW_SCENE: init_scene(); return;
	case 7: update_scene(); return;
	case SST_OVERWORLD_09: init_map_side(); return;
	case 11: update_map_side(); return;
	case 13: TreasureCollection(gb_).init(); return;
	case 15: TreasureCollection(gb_).update(); return;
	case 17: init_cutscene(gb_); return; // InitCutscene
	case 19: update_cutscene(); return;
	case 21: after_cutscene(); return; // Func_80db1
	// InitBestTimeList, BestTimeList, InitTempleScene, UpdateTempleScene
	// Func_80e33
	case 23: BestTimes(gb_).init(); return;
	case 25: BestTimes(gb_).update(); return;
	case 27: TempleScene(gb_).init(); return;
	case 29: TempleScene(gb_).update(); return;
	case 30: leave_temple_scene(); return;
	// the golf building's and the epilogue's (GolfBuilding, Func_80e55,
	// InitEpilogue, Func_80e75, Func_80e85)
	case 32: GolfBuilding(gb_).init(); return;
	case 34: GolfBuilding(gb_).update(); return;
	case 36: Epilogue(gb_).init(); return;
	case 38: Epilogue(gb_).update(); return;
	case 39: save_after_level(gb_); return;
	}
	impossible(gb_); // past the table's 40 states
}

// UpdateCutscene: a cutscene the top bar started is skipped with B, once
// it's past its first step
void Overworld::update_cutscene()
{
	if (map_bars_.ow_bars_state() && map_.scene_step() >= 0x01 && (input_.pressed() & (1 << B_PAD_B))) {
		++game_.sub_state();
		stop_sfx(gb_);
		return;
	}
	cutscenes::update(gb_);
	routines_.clear_unused_virtual_oam();
}

// Func_80e33: B back to the map, or on (the temple scene's end)
void Overworld::leave_temple_scene()
{
	if (input_.down() & (1 << B_PAD_B))
		game_.sub_state() = SST_OVERWORLD_08;
	else
		++game_.sub_state();
}

// SetCompassSprite: the compass, top left, pointing at the side
void Overworld::set_compass()
{
	scene_objects_.compass_obj() = 0x14; // .coords
	scene_objects_.compass_obj_x_coord() = 0x14;
	scene_objects_.compass_obj_frame() = map_path_.cur_map_side();
}

// LoadCompassSprite
void Overworld::load_compass()
{
	home::load_ow_sprite_with_scroll(gb_, sprites::LOAD_COMPASS.bank, sprites::LOAD_COMPASS.addr, scene_objects_.compass().oam());
}

// The level for wOWLevel: its variant (by the treasures that change it)
// and day or night.
void Overworld::select_level()
{
	uint8_t ow_level = progress_.ow_level();
	if (!ow_level || ow_level == LEVEL_GOLF_BUILDING) {
		progress_.level() = ow_level ? GOLF_BUILDING : THE_TEMPLE;
		return;
	}
	uint8_t level = static_cast<uint8_t>((ow_level - 1) * 8);
	progress_.level() = level;
	uint16_t requirements = static_cast<uint16_t>(rom::LEVEL_TREASURE_REQUIREMENTS.addr + level);
	uint8_t variant = 0;
	for (int pair = 0; pair < 3; pair++) {
		uint8_t first = treasure_collected(RomPtr(gb_, rom::LEVEL_TREASURE_REQUIREMENTS.bank, requirements)[2 * pair]);
		uint8_t second = treasure_collected(RomPtr(gb_, rom::LEVEL_TREASURE_REQUIREMENTS.bank, requirements)[2 * pair + 1]);
		if (first & second) {
			variant = static_cast<uint8_t>(3 - pair);
			break;
		}
	}
	// four variants each by day, then by night
	progress_.level() = static_cast<uint8_t>((level + variant) | ((progress_.day_night() & 0x01) * 4));
}

// ---------------------------------------------------------------------------
// init.asm: the map

void Overworld::init()
{
	stop_music();
	uint8_t transition = game_.transition_param();
	map_.last_transition_param() = transition;
	animation_.animated_tiles_enabled() = 0;
	// a new game has the 0th treasure
	if (transition == TRANSITION_NEW_GAME)
		set_bit(progress_.treasures_collected(), 0);
	get_crayon_flags(gb_);

	if (map_bars_.ow_bars_state() != OWBARS_INPUT_TOP) {
		uint8_t ow_level = progress_.ow_level();
		if (ow_level >= LEVEL_GOLF_BUILDING) {
			map_path_.next_map_side() = 0;
			map_path_.map_side_level_id() = 0;
			game_.sub_state() = SST_OVERWORLD_GOLF_BUILDING;
			save_after_level(gb_);
			return;
		}
		Events::SideLevel at = Events(gb_).map_level_id(ow_level);
		map_path_.next_map_side() = at.side;
		map_path_.map_side_level_id() = at.level;
	}
	clear_ow_wram();

	// by the transition to the map
	switch (transition) {
	case 0:
	case TRANSITION_RETURN_TO_MAP:
		load_map_without_scene();
		return;
	case TRANSITION_EPILOGUE_NOT_PERFECT:
	case TRANSITION_EPILOGUE_PERFECT:
		map_.stored_transition_param() = TRANSITION_RETURN_TO_MAP;
		progress_.cur_event() = EVENT_EPILOGUE;
		after_cutscene();
		return;
	case TRANSITION_GAME_OVER:
		save_after_level(gb_);
		return;
	case TRANSITION_NEW_GAME:
		progress_.cur_event() = EVENT_PROLOGUE;
		break;
	default: // a treasure: does it unlock an event?
		if (!Events(gb_).treasure_unlocks_event()) {
			load_map_without_scene();
			return;
		}
		break;
	}
	set_stored_transition_param_as_return_to_map();
	check_if_event_has_cutscene(gb_);
	if (progress_.event_with_cutscene()) {
		play_scene(SST_OVERWORLD_CUTSCENE);
		return;
	}
	after_cutscene();
}

// whether the event has a scene on the map to play
void Overworld::after_cutscene()
{
	if (!Scenes(gb_).get_params(progress_.cur_event())) {
		load_map_without_scene();
		return;
	}
	play_scene(SST_OVERWORLD_OW_SCENE);
}

void Overworld::play_scene(uint8_t state)
{
	update_stored_transition_param();
	game_.sub_state() = state;
}

void Overworld::load_map_without_scene()
{
	progress_.cur_event() = EVENT_00;
	game_.sub_state() = SST_OVERWORLD_09;
	save_after_level(gb_);
}

void Overworld::wait_for_a()
{
	if (has_bit(input_.pressed(), B_PAD_A))
		++game_.sub_state();
}

void Overworld::update_scene()
{
	Scenes scenes(gb_);
	scenes.update();
	scenes.draw_unlock_marker();
	scenes.draw_highlight_marker();
	SceneObjects(gb_).update();
	load_compass();
	routines_.clear_unused_virtual_oam();
}

void Overworld::update_map_side()
{
	MapWalk(gb_).update();
	load_compass();
	routines_.clear_unused_virtual_oam();
}

// A side of the map, by day or night.
void Overworld::init_map_side()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	stop_music();
	routines_.clear_virtual_oam();
	set_vblank_overworld(gb_);
	clear_ow_wram();
	Events(gb_).next_treasure_to_collect();

	// day or night (bit 0 of wDayNight)
	uint8_t day_night = progress_.day_night();
	uint8_t &time = progress_.is_night();
	if (!(day_night & 0x80)) {
		time = (day_night >> 4) & 0x0f;
		progress_.day_night() = static_cast<uint8_t>((progress_.day_night() & 0xfe) | (time & 0x01));
	} else {
		switch_day_night(gb_);
		time = day_night & ~((1 << 7) | (1 << 4));
		if (!game_.transition_param()) {
			time ^= 0x01;
			progress_.day_night() = static_cast<uint8_t>((progress_.day_night() & 0xfe) | (time & 0x01));
			clear_bit(progress_.day_night(), 7);
		}
	}
	map_.moon_rising() = time;
	map_.moon_moving() = 0;

	uint8_t side = map_path_.next_map_side();
	map_path_.cur_map_side() = side;
	switch (side) {
	case NORTH:
		init_map_side_gfx(0);
		load_bg_maps(rom::OVERWORLD_NORTH_TILEMAP.bank, rom::OVERWORLD_NORTH_TILEMAP.addr,
			rom::OVERWORLD_NORTH_ATTRMAP.bank, rom::OVERWORLD_NORTH_ATTRMAP.addr);
		break;
	case WEST:
		init_map_side_gfx(1);
		load_west_maps();
		break;
	case SOUTH:
		init_map_side_gfx(2);
		load_south_maps();
		break;
	case EAST:
		init_east_map_side();
		return;
	default:
		impossible(gb_);
		return;
	}
	finish_map_side();
}

void Overworld::init_map_side_gfx(uint16_t side)
{
	load_map_side_pals(false);
	decompress(SIDE_GFX[side].gfx_bank, SIDE_GFX[side].gfx, v0Tiles0);
	load_common_gfx();
	decompress(rom::OVERWORLD_ARROWS_GFX.bank, rom::OVERWORLD_ARROWS_GFX.addr, v0Tiles1);
}

// The east, dark until the sun medallion is found.
void Overworld::init_east_map_side()
{
	uint8_t medallion = Events(gb_).unlocked_before(EVENT_SUMMON_SUN);
	game_.got_sun_medallion() = medallion;
	if (!medallion) {
		progress_.is_night() = 0x01;
		progress_.day_night() = static_cast<uint8_t>((progress_.day_night() | 0x01) & ~0x80);
	}
	if (game_.transition_param() == KEY_CARD_BLUE && !home::is_treasure_collected(gb_, KEY_CARD_RED))
		set_stored_transition_param_as_return_to_map();
	init_map_side_gfx(3);
	load_east_maps();
	finish_map_side();
}

// The map side's bars, Wario, the clouds and the level name.
void Overworld::finish_map_side()
{
	uint8_t &flags = progress_.game_mode_flags();
	collection_.missing_treasure_indicators_enabled() =
		has_bit(flags, MODE_TIME_ATTACK_F) ? 0 : static_cast<uint8_t>(flags & MODE_GAME_CLEARED);
	reset_clouds();
	decompress(rom::OVERWORLD_TOP_BAR_TILEMAP.bank, rom::OVERWORLD_TOP_BAR_TILEMAP.addr, v0BGMap0 + 29 * TILEMAP_WIDTH);
	decompress(rom::OVERWORLD_TOP_BAR_ATTRMAP.bank, rom::OVERWORLD_TOP_BAR_ATTRMAP.addr, v1BGMap0 + 29 * TILEMAP_WIDTH, true);
	uint8_t scy = map_bars_.ow_bars_state() ? 0xec : 0x04;
	display_.scroll_to(0, scy);
	sprites_state_.virtual_oam_byte_size() = 0;
	Scenes(gb_).init();
	Events(gb_).show_missing_treasure_indicators();
	clear_bottom_left_bg_priority(gb_);
	write_bg_map_from_wram();
	MapWalk(gb_).place_on_level();
	uint8_t level = map_path_.map_side_level_id();
	map_path_.level2() = level;
	map_wario_.map_level() = level;
	map_path_.level_arrow_directions1() = 0;
	MapWalk(gb_).set_wario_oam(OWWARIO_DOWN);
	SceneObjects(gb_).update_before();
	MapWalk(gb_).update_wario();
	SceneObjects(gb_).update_after();
	CommonAnimations(gb_).load_gfx();
	if (!has_bit(progress_.game_mode_flags(), MODE_TIME_ATTACK_F)) {
		decompress(rom::OVERWORLD_BOTTOM_BAR_TREASURES_TILEMAP.bank, rom::OVERWORLD_BOTTOM_BAR_TREASURES_TILEMAP.addr, v0BGMap1);
		decompress(rom::OVERWORLD_BOTTOM_BAR_TREASURES_ATTRMAP.bank, rom::OVERWORLD_BOTTOM_BAR_TREASURES_ATTRMAP.addr,
			v1BGMap1, true);
	} else {
		decompress(rom::OVERWORLD_BOTTOM_BAR_TIME_ATTACK_TILEMAP.bank, rom::OVERWORLD_BOTTOM_BAR_TIME_ATTACK_TILEMAP.addr, v0BGMap1);
		decompress(rom::OVERWORLD_BOTTOM_BAR_TIME_ATTACK_ATTRMAP.bank, rom::OVERWORLD_BOTTOM_BAR_TIME_ATTACK_ATTRMAP.addr,
			v1BGMap1, true);
	}

	screen_.wx() = 0;
	display_.set_window_x(0);
	screen_.wy() = SCREEN_HEIGHT_PX;
	display_.set_window_y(SCREEN_HEIGHT_PX);
	map_bars_.bottom_bar_action() = BOTBAR_CLOSED;
	game_.has_magnifying_glass() = treasure_collected(MAGNIFYING_GLASS);
	map_bars_.top_bar_selectable_buttons() = 1 << TOPBAR_COLLECTION_F; // always selectable
	Events(gb_).set_top_bar_buttons();
	show_top_bar();

	Events(gb_).load_level_name_if_valid();
	bool at_exit = map_path_.map_side_level_id() >= OW_EXITS;
	if (at_exit)
		clear_pal7_colours();
	map_bars_.level_name_state() = at_exit ? 0 : 1;
	draw_coin_count(gb_);
	set_compass();
	if (!map_bars_.ow_bars_state())
		BottomBar(gb_).draw();
	map_path_.level_arrow_directions1() = 0;
	map_pals_.transition_state() = 0;
	map_.scene_step() = 0;
	display_.show(OW_LCDC_WIN);
	++game_.sub_state();
}

// The window's rows (the top bar) kept in wAttrmap; with the top bar open,
// its buttons drawn there and put back.
void Overworld::show_top_bar()
{
	constexpr uint16_t WINDOW_ROWS = v0BGMap0 + 30 * TILEMAP_WIDTH;
	uint8_t *tiles = map_.attributes(21), *attrs = map_.attributes(19);
	routines_.copy(WINDOW_ROWS, tiles, 2 * TILEMAP_WIDTH);
	set_vram1(true);
	routines_.copy(WINDOW_ROWS, attrs, 2 * TILEMAP_WIDTH);
	set_vram1(false);
	if (map_bars_.ow_bars_state() != OWBARS_INPUT_TOP)
		return;
	TopBar(gb_).init_buttons();
	routines_.copy(tiles, WINDOW_ROWS, 2 * TILEMAP_WIDTH);
	set_vram1(true);
	routines_.copy(attrs, WINDOW_ROWS, 2 * TILEMAP_WIDTH);
	set_vram1(false);
	game_.transition_param() = map_bars_.bar_transition_param();
	home::play_overworld_music(gb_);
}

// ---------------------------------------------------------------------------
// init.asm: a scene on the map

void Overworld::init_scene()
{
	routines_.disable_lcd();
	stop_music();
	clear_ow_wram();
	set_vblank_ow_scene(gb_);
	routines_.clear_virtual_oam();
	progress_.is_night() = 0;
	map_.temp_unused_scene_byte() = map_.unused_scene_byte();
	map_path_.temp_unlockable_connection_id() = map_.scene_action_param();
	map_.temp_ow_scene_action() = map_.scene_action();
	map_.temp_ow_scene_params_ptr() = map_.scene_params_ptr();

	uint8_t side = map_.scene_map_side();
	map_path_.cur_map_side() = side;
	switch (side) {
	case NORTH:
		init_north_scene();
		break;
	case WEST:
		init_scene_map_side(1, code::SCENE);
		break;
	case SOUTH:
		if (progress_.cur_event() == EVENT_SUMMON_MOON)
			progress_.is_night() = 0x01;
		init_scene_map_side(2, code::SCENE_SOUTH);
		break;
	case EAST: {
		uint8_t medallion = Events(gb_).unlocked_before(EVENT_SUMMON_SUN);
		game_.got_sun_medallion() = medallion;
		if (!medallion)
			progress_.is_night() = 0x01;
		init_scene_map_side(3, code::SCENE_EAST);
		break;
	}
	default:
		impossible(gb_);
		break;
	}
}

void Overworld::init_scene_map_side(uint16_t side, uint16_t maps_routine)
{
	load_pals_for_scene();
	decompress(SIDE_GFX[side].gfx_bank, SIDE_GFX[side].gfx, v0Tiles0);
	load_common_gfx();
	load_glow_gfx();
	switch (maps_routine) {
	case ADDR_Func_80ae7: load_west_maps(); break;
	case ADDR_Func_80af5: load_south_maps(); break;
	default: load_east_maps(); break;
	}
	finish_scene_map_side();
}

void Overworld::init_north_scene()
{
	load_pals_for_scene();
	load_common_gfx();
	decompress(SIDE_GFX[0].gfx_bank, SIDE_GFX[0].gfx, v0Tiles0);
	if (progress_.cur_event() != EVENT_DAY_OR_NIGHT_SPELL)
		load_glow_gfx();
	load_bg_maps(rom::OVERWORLD_NORTH_TILEMAP.bank, rom::OVERWORLD_NORTH_TILEMAP.addr,
		rom::OVERWORLD_NORTH_ATTRMAP.bank, rom::OVERWORLD_NORTH_ATTRMAP.addr);
	finish_scene_map_side();
}

void Overworld::finish_scene_map_side()
{
	reset_clouds();
	Scenes(gb_).init();
	write_bg_map_from_wram();
	display_.scroll_to(0, 0x04);
	map_.unused_scene_byte() = map_.temp_unused_scene_byte();
	map_.scene_action_param() = map_path_.temp_unlockable_connection_id();
	map_.scene_action() = map_.temp_ow_scene_action();
	map_.scene_map_side() = map_path_.cur_map_side();
	map_.scene_params_ptr() = map_.temp_ow_scene_params_ptr();
	SceneObjects(gb_).update();
	CommonAnimations(gb_).load_gfx();
	clear_pal7_colours();
	set_vram1(true);
	copy_level_name_gfx(v1Tiles2 + TILE_SIZE * 0x50);
	copy_level_name_gfx(v1Tiles2 + TILE_SIZE * 0x60);
	set_vram1(false);
	map_bars_.level_name_state() = 0;
	set_compass();
	map_path_.level_arrow_directions1() = 0;
	map_pals_.transition_state() = 0;
	map_.scene_step() = 0;
	bool window = !map_path_.cur_map_side() && progress_.cur_event() == EVENT_MAGNIFYING_GLASS;
	display_.show(window ? OW_LCDC_WIN : LCDC_DEFAULT);
	++game_.sub_state();
}

void Overworld::copy_level_name_gfx(uint16_t dest)
{
	home::copy_far_bytes(gb_, static_cast<uint8_t>(progress_.language() + 0x24), rom::LEVEL_NAMES_NORTH_JP_GFX + (7 * 0x20 * TILE_SIZE), dest, 0x00);
}

// ---------------------------------------------------------------------------
// init.asm: loading

void Overworld::load_bg_maps(uint8_t tilemap_bank, uint16_t tilemap, uint8_t attrmap_bank, uint16_t attrmap)
{
	map_.tilemap_bank() = tilemap_bank;
	decompress(attrmap_bank, attrmap, map_.attributes(), true);
	decompress(tilemap_bank, tilemap, map_.tiles());
}

void Overworld::load_common_gfx()
{
	decompress(rom::OVERWORLD_COMMON_GFX.bank, rom::OVERWORLD_COMMON_GFX.addr, v1Tiles0, true);
	decompress(rom::OVERWORLD_NUMBERS_GFX.bank, rom::OVERWORLD_NUMBERS_GFX.addr, v1Tiles0 + 0x60 * TILE_SIZE, true);
}

void Overworld::load_glow_gfx()
{
	decompress(rom::OVERWORLD_GLOW_GFX.bank, rom::OVERWORLD_GLOW_GFX.addr, v1Tiles0 + 0x20 * TILE_SIZE, true);
}

void Overworld::clear_ow_wram()
{
	home::fill(gb_, &map_.pending_tile_update(), 0, OW_WRAM_SIZE);
}

void Overworld::set_stored_transition_param_as_return_to_map()
{
	if (map_bars_.ow_bars_state())
		return; // a manual cutscene
	map_.stored_transition_param() = TRANSITION_RETURN_TO_MAP;
}

void Overworld::update_stored_transition_param()
{
	if (map_bars_.ow_bars_state() || map_.scene_action() == SPECIAL_ACTION)
		return;
	uint8_t last = map_.last_transition_param();
	if (last == TRANSITION_EPILOGUE_NOT_PERFECT || last == TRANSITION_EPILOGUE_PERFECT)
		return;
	map_.stored_transition_param() = last;
}

// an unlocked level's exit (to the next side of the map) lights up
void Overworld::load_pals_for_scene()
{
	map_.exit_unlocked() = 0;
	if (map_.scene_action() == UNLOCK_LEVEL) {
		uint16_t side = rom::UNLOCKABLE_CONNECTIONS.at(gb_).word(map_.scene_map_side() * 2);
		uint8_t action = map_.scene_action_param(); // wOWSceneActionParam
		if (RomPtr(gb_, rom::UNLOCKABLE_CONNECTIONS.bank, static_cast<uint16_t>(side + action * 2))[0] >= OW_EXITS)
			map_.exit_unlocked() = TRUE;
	}
	load_map_side_pals(true);
}

// The map side's palettes (bank21.asm): by day or night, coloured once all
// the crayons are found (in a scene, the north side not until the scene of
// the last crayon is over); in a scene, an unlocked exit greyed.
void Overworld::load_map_side_pals(bool scene)
{
	uint8_t side = map_path_.cur_map_side();
	uint16_t bg = static_cast<uint16_t>(pals::LOAD_MAP_SIDE.addr + side * 40 * PAL_SIZE); // GetMapSidePalGroup1
	if ((progress_.crayon_flags() & ALL_CRAYONS) == ALL_CRAYONS) {
		uint8_t last = map_.last_transition_param();
		bool crayon_scene = scene && last >= CRAYON_RED_T && last <= CRAYON_PINK_T;
		if (side == NORTH && !crayon_scene)
			bg = pals::LOAD_MAP_SIDE_BG;
		else if (side == WEST)
			bg = pals::LOAD_MAP_SIDE_BG_2;
	}
	if (progress_.is_night())
		bg = static_cast<uint16_t>(bg + 24 * PAL_SIZE); // night
	routines_.load_bg_pals(RomPtr(gb_, pals::LOAD_MAP_SIDE.bank, bg)); // bank21's palettes
	routines_.load_ob_pals(pals::LOAD_MAP_SIDE_2.at(gb_) + side * 8 * PAL_SIZE);
	if (scene && map_.exit_unlocked())
		Palettes(gb_).load_grey();
}

void Overworld::load_west_maps()
{
	load_bg_maps(rom::OVERWORLD_WEST_TILEMAP.bank, rom::OVERWORLD_WEST_TILEMAP.addr,
		rom::OVERWORLD_WEST_ATTRMAP.bank, rom::OVERWORLD_WEST_ATTRMAP.addr);
}

// with the castle, once revealed
void Overworld::load_south_maps()
{
	load_bg_maps(rom::OVERWORLD_SOUTH_TILEMAP.bank, rom::OVERWORLD_SOUTH_TILEMAP.addr,
		rom::OVERWORLD_SOUTH_ATTRMAP.bank, rom::OVERWORLD_SOUTH_ATTRMAP.addr);
	if (!Events(gb_).unlocked_before(EVENT_REVEAL_CASTLE))
		return;
	Palettes(gb_).update_tiles(tables::LOAD_SOUTH_MAPS);
}

void Overworld::load_east_maps()
{
	load_bg_maps(rom::OVERWORLD_EAST_TILEMAP.bank, rom::OVERWORLD_EAST_TILEMAP.addr,
		rom::OVERWORLD_EAST_ATTRMAP.bank, rom::OVERWORLD_EAST_ATTRMAP.addr);
}

void Overworld::write_bg_map_from_wram()
{
	routines_.copy_bc(map_.tiles(), v0BGMap0, 19 * TILEMAP_WIDTH);
	set_vram1(true);
	routines_.copy_bc(map_.attributes(), v1BGMap0, 19 * TILEMAP_WIDTH);
	set_vram1(false);
}

// the clouds' starting state
void Overworld::reset_clouds()
{
	static constexpr uint8_t PERIODS[4] = {0x1e, 0x04, 0x24, 0x24};
	for (int n = 0; n < 4; n++)
		big_cloud(gb_, n).start(PERIODS[n]);
	sea(gb_).start(0x0e);
	small_clouds(gb_).start(0x14);
	animation_.tiles_to_copy() = 0;
	map_.cloud_type() = 0;
	animation_.sea_shaking() = 0;
	cliffs(gb_).start(0x10);
	animation_.cliffs_gfx().hi() = 0;
	switch (map_path_.cur_map_side()) {
	case WEST:
	case EAST:
		map_.cloud_type() = 0x01;
		break;
	case SOUTH:
		big_cloud(gb_, 3).period() = 0x04;
		break;
	}
}

void Overworld::clear_pal7_colours()
{
	for (int i = 0; i < 6; i++)
		screen_.bg_pals(7)[COLOR_SIZE * 1 + i] = 0;
}

void run_overworld(GB *gb)
{
	Overworld(gb).handle();
}

} // namespace wl3::overworld
