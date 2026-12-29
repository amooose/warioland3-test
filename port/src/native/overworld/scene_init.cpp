// The map scenes' objects at their start (bank2d.asm). See overworld.hpp.
#include "scene_init.hpp"
#include "animations.hpp"
#include "palettes.hpp"
#include "overworld.hpp"
#include "../data/overworld/scene_init.hpp"

namespace wl3::overworld {

namespace {

constexpr uint8_t PLAY = 0x80; // event_status: the event's playing
constexpr uint8_t DONE = 0x01; // and after it

} // namespace

// InitSceneObjParams: the scene object's place and state, from the start
void SceneInit::place(SceneObject obj, Place place)
{
	obj.y() = place.y;
	obj.x() = place.x;
	obj.start(place.state);
}

// Func_b586d: a block of the map's tiles (Func_854ee's data)
void SceneInit::tiles(uint16_t data)
{
	Palettes(gb_).update_tiles(data);
}

// SetBGMapBytesPriority
void SceneInit::priority(uint8_t *attrs, uint8_t count)
{
	do {
		*attrs++ |= 1 << B_BG_PRIO;
	} while (--count);
}

// decompress_tiles0: the scene's tiles, from tile
void SceneInit::gfx(uint8_t bank, uint16_t src, uint8_t tile)
{
	decompress(bank, src, static_cast<uint16_t>(v0Tiles0 + tile * TILE_SIZE), false);
}

// Whether the connection unlocking is this scene's
bool SceneInit::unlockable() const
{
	return map_path_.temp_unlockable_connection_id() == map_.scene_action_param();
}

void SceneInit::run()
{
	uint8_t c = progress_.event_status();
	uint8_t param = map_.scene_action_param();
	switch (map_.scene_map_side()) {
	case NORTH: north(param, c); return;
	case WEST: west(param, c); return;
	case SOUTH: south(param, c); return;
	case EAST: east(param, c); return;
	default: impossible(gb_); return;
	}
}

// ---------------------------------------------------------------------------
// The north

void SceneInit::north(uint8_t param, uint8_t c)
{
	switch (param) {
	case 0: // Func_b4001: falls back into _InitOWObjects, forever
		impossible(gb_);
		return;
	case NOWFUNC_CUT_TREE: // Func_b403e
		if (c != DONE)
			place(object(8), {0x44, 0x30, 0x01});
		if (!progress_.cur_event()) { // .Func_b4055
			place(object(15), {0x56, 0x1c, 0x19});
			place(object(14), {0x36, 0x50, 0x1b});
			if (progress_.is_night()) {
				object(15).state() = 0x18;
				object(14).state() = 0x1a;
			}
		}
		place(object(13), {0x84, 0x82, 0x00}); // Func_b4082
		return;
	case NOWFUNC_OPEN_GATE: // Func_b408e
		if (c != DONE)
			place(object(10), {0x40, 0x80, 0x03});
		return;
	case NOWFUNC_GARLIC: // Func_b409c
		if (home::is_treasure_collected(gb_, GREEN_MUSIC_BOX))
			return;
		if (!progress_.cur_event() && !map_path_.next_map_side()
			&& map_path_.map_side_level_id() == OWNORTH_SEA_TURTLE_ROCKS)
			return;
		place(object(3), {0x66, 0x74, 0x05});
		return;
	case NOWFUNC_MAGIC_SEED: // Func_b40c0
		if (!c)
			return;
		place(object(4), c == PLAY ? Place{0x00, 0x68, 0x07} : Place{0x4c, 0x66, 0x0b});
		return;
	case NOWFUNC_SUMMON_SNAKE: // Func_b40d9
		if (!c)
			return;
		if (c != DONE)
			place(object(1), {0x51, SCREEN_WIDTH_PX, 0x0f});
		place(object(2), {0x59, 0x2d, 0x1d});
		if (c != DONE)
			object(2).state() = 0;
		return;
	case NOWFUNC_FALL_LEAVES: // Func_b40ff
		if (!c)
			return;
		if (c & 0x80) {
			place(object(6), {0x38, 0x15, 0x14});
			place(object(7), {0x41, 0x19, 0x14});
		} else {
			scene_objects_.object_timer(6).step = 0x01;
			place(object(6), {0x48, 0x14, 0x11});
			scene_objects_.object_timer(7).step = 0x04;
			place(object(7), {0x38, 0x0f, 0x10});
		}
		return;
	case NOWFUNC_BLUE_MUSIC_BOX: case NOWFUNC_GOLD_MUSIC_BOX: // Func_b4140
		return;
	case NOWFUNC_CRAYON_RED: case NOWFUNC_CRAYON_BROWN: case NOWFUNC_CRAYON_YELLOW:
	case NOWFUNC_CRAYON_GREEN: case NOWFUNC_CRAYON_CYAN: case NOWFUNC_CRAYON_BLUE:
	case NOWFUNC_CRAYON_PINK: { // Func_b4141 to Func_b4176, Func_b4143: the
		// crayon, its palette by colour, and its shadow
		static constexpr uint8_t PALETTES[] = {0, 0, 2, 3, 3, 2, 1};
		if (!(c & 0x80))
			return;
		place(object(5), {0x00, 0x70, 0x1f});
		object(5).attributes() = PALETTES[param - NOWFUNC_CRAYON_RED];
		place(object(1), {0x00, 0x70, 0x21});
		return;
	}
	case NOWFUNC_BOTTOM_BAR: // Func_b417a
		if (c == PLAY)
			bottom_bar();
		return;
	case NOWFUNC_DAY_NIGHT_SPELL: // Func_b4247
		if (c == PLAY)
			top_bar();
		return;
	case NOWFUNC_PROLOGUE: { // Func_b42e7: only in the epilogues
		uint8_t transition = game_.transition_param();
		if (transition != TRANSITION_EPILOGUE_NOT_PERFECT && transition != TRANSITION_EPILOGUE_PERFECT)
			return;
		for (int n = 1; n <= 15; n++)
			object(n).clear();
		place(object(1), {0x28, 0x50, 0x00});
		return;
	}
	default:
		impossible(gb_);
		return;
	}
}

// Func_b417a: the bottom bar's B button indicator and treasure slots,
// below the screen, and the bar's tiles
void SceneInit::bottom_bar()
{
	place(object(1), {0xa0, 0x08, 0x22});
	place(object(5), {0xa8, 0x18, 0x24});
	place(object(8), {0xa8, 0x34, 0x24});
	place(object(9), {0xa8, 0x50, 0x24});
	place(object(10), {0xa8, 0x6c, 0x24});
	for (int n : {5, 8, 9, 10})
		object(n).attributes() |= 1 << 2;
	clear_bottom_left_bg_priority(gb_);
	set_vblank_overworld(gb_);
	decompress(rom::OVERWORLD_BOTTOM_BAR_TREASURES_TILEMAP.bank, rom::OVERWORLD_BOTTOM_BAR_TREASURES_TILEMAP.addr, v0BGMap1, false);
	decompress(rom::OVERWORLD_BOTTOM_BAR_TREASURES_ATTRMAP.bank, rom::OVERWORLD_BOTTOM_BAR_TREASURES_ATTRMAP.addr, v1BGMap1, true);
	screen_.wx() = 0;
	display_.set_window_x(0);
	screen_.wy() = SCREEN_HEIGHT_PX;
	display_.set_window_y(SCREEN_HEIGHT_PX);
	map_bars_.bottom_bar_action() = BOTBAR_CLOSED;
	// the empty treasure's tiles
	home::copy_far_bytes(gb_, rom::TREASURE_GFX.bank, rom::TREASURE_GFX.addr, v0Tiles1 + 0x10 * TILE_SIZE, 4 * TILE_SIZE);
}

// Func_b4247: the top bar's day and night button, below the screen
// (rows 19 to 22 of wAttrmap keep its tiles and attributes for the spell)
void SceneInit::top_bar()
{
	decompress(rom::OVERWORLD_TOP_BAR_DAY_NIGHT_ATTRMAP.bank, rom::OVERWORLD_TOP_BAR_DAY_NIGHT_ATTRMAP.addr,
		v1BGMap0 + 29 * TILEMAP_WIDTH, true);
	decompress(rom::OVERWORLD_TOP_BAR_DAY_NIGHT_TILEMAP.bank, rom::OVERWORLD_TOP_BAR_DAY_NIGHT_TILEMAP.addr,
		v0BGMap0 + 29 * TILEMAP_WIDTH, false);
	routines_.copy(v0BGMap0 + 30 * TILEMAP_WIDTH, map_.attributes(21), 2 * TILEMAP_WIDTH);
	display_.use_vram(1);
	routines_.copy(v0BGMap0 + 30 * TILEMAP_WIDTH, map_.attributes(19), 2 * TILEMAP_WIDTH);
	display_.use_vram(0);
	home::copy_far_bytes(gb_, pals::TOP_BAR.bank, pals::TOP_BAR.addr, screen_.ob_pals(4), 4 * PAL_SIZE);
	place(object(5), {0x00, 0x60, 0x00});
	set_vblank_overworld(gb_);
	draw_coin_count(gb_);
	object(6).state() = 0;
	object(7).state() = 0;
	object(2).state() = 0;
}

// ---------------------------------------------------------------------------
// The west

void SceneInit::west(uint8_t param, uint8_t c)
{
	static constexpr Place VOLCANO_SMOKE = {0x10, 0x54, 0x18}; // Func_b43dd.data_1
	static constexpr Place VOLCANO = {0x52, 0x5c, 0x00}; // Func_b43dd.data_6

	switch (param) {
	case 0: // Func_b4001
		impossible(gb_);
		return;
	case WOWFUNC_RAIN: // Func_b431f
		if (c == PLAY) {
			place(object(15), {0x56, 0x5c, 0x00});
			place(object(14), {0x3a, 0x5c, 0x03});
		} else if (c) {
			tiles(tables::WEST_2);
		}
		return;
	case WOWFUNC_CLEAR_TORNADO: // Func_b4351
		if (c != DONE)
			place(object(1), {0x44, 0x28, 0x02});
		return;
	case WOWFUNC_ELEVATOR_WORKING: // Func_b435f
		place(object(8), {0x3b, 0x80, 0x09});
		if (!static_cast<uint8_t>(c * 2) || progress_.cur_event())
			return;
		place(object(7), {0x3b, 0x80, 0x00});
		object(8).state() = progress_.is_night() ? 0x08 : 0x06;
		return;
	case WOWFUNC_MAGIC_SEED: // Func_b438f
		if (!c)
			return;
		place(object(4), c == PLAY ? Place{0x00, 0x68, 0x0a} : Place{0x5b, 0x60, 0x0e});
		return;
	case WOWFUNC_SUMMON_SNAKE: // Func_b43a8
		if (!c)
			return;
		if (c != DONE)
			place(object(1), {0x32, SCREEN_WIDTH_PX, 0x12});
		place(object(5), {0x3a, 0x2e, 0x13});
		if (c != DONE) {
			object(5).state() = 0;
			*map_.attributes(5, 16) &= ~(1 << B_BG_PRIO);
			*map_.attributes(6, 16) &= ~(1 << B_BG_PRIO);
			*map_.attributes(7, 0) &= ~(1 << B_BG_PRIO);
		}
		return;
	case WOWFUNC_EARTHQUAKE: // Func_b43dd
		if (!c)
			return;
		if (c == DONE) {
			tiles(tables::WEST_3);
			return;
		}
		place(object(11), VOLCANO_SMOKE);
		place(object(12), {0x3c, 0x4b, 0x00});
		place(object(13), {0x3c, 0x51, 0x00});
		place(object(14), {0x3c, 0x57, 0x00});
		place(object(15), {0x3c, 0x5d, 0x00});
		place(object(10), VOLCANO);
		routines_.copy(code::WEST_2.at(gb_) + 0x63, screen_.ob_pals(2), PAL_SIZE); // .pal
		gfx(rom::OVERWORLD_ROCKS_GFX.bank, rom::OVERWORLD_ROCKS_GFX.addr, 0x58); // LoadOverworldRocksGfx
		return;
	case WOWFUNC_VULCANO_ERUPTION: // Func_b4448
		if (!c)
			return;
		if ((c & 0x80) && unlockable()) {
			place(object(11), VOLCANO_SMOKE);
			place(object(10), VOLCANO);
			gfx(rom::OVERWORLD4_GFX.bank, rom::OVERWORLD4_GFX.addr, 0x00); // LoadOverworld4Gfx
			return;
		}
		tiles(tables::WEST_4);
		return;
	case WOWFUNC_RED_MUSIC_BOX: // Func_b4474
		if (!c)
			return;
		gfx(rom::OVERWORLD3_GFX.bank, rom::OVERWORLD3_GFX.addr, 0x00); // LoadOverworld3Gfx
		place(object(6), {0x78, 0x3c, 0x23});
		if (static_cast<uint8_t>(c * 2)) {
			tiles(tables::WEST_5);
			return;
		}
		object(6).state() = 0;
		++object(6).y();
		return;
	default:
		impossible(gb_);
		return;
	}
}

// ---------------------------------------------------------------------------
// The south

void SceneInit::south(uint8_t param, uint8_t c)
{
	static constexpr Place THUNDER_CLOUD = {0x68, 0x44, 0x0a}; // Func_b4520.data_3
	static constexpr Place FAN_STONE = {0x4d, 0x8a, 0x10}; // Func_b45c8.data_1
	static constexpr Place SNAKE_PLACE = {0x3f, 0x10, 0x1d}; // Func_b45f5.data_2

	switch (param) {
	case 0: // Func_b4001
		impossible(gb_);
		return;
	case SOWFUNC_SEND_SEEDS: // Func_b44b7
		if (c != PLAY || !unlockable())
			return;
		place(object(2), {0x38, 0x44, 0x00});
		place(object(3), {0x38, 0x54, 0x00});
		place(object(4), {0x38, 0x4c, 0x00});
		return;
	case SOWFUNC_MAGIC_SEED: // Func_b44e7
		if (!c)
			return;
		if (c == PLAY) {
			if (unlockable())
				place(object(4), {0x00, 0x16, 0x05});
			return;
		}
		place(object(4), {0x56, 0x1a, 0x01});
		return;
	case SOWFUNC_YELLOW_MUSIC_BOX: // Func_b4509
		place(object(6), {0x3d, 0x31, 0x07});
		if (c == DONE)
			object(6).state() += 2;
		return;
	case SOWFUNC_CANYON_THUNDER: // Func_b4520
		if (c == PLAY) {
			place(object(2), {0x48, 0x38, 0x00});
			place(object(10), {0x3d, 0x2f, 0x00});
			place(object(5), THUNDER_CLOUD);
			object(5).state() = 0;
			gfx(rom::OVERWORLD_THUNDER_GFX.bank, rom::OVERWORLD_THUNDER_GFX.addr, 0x00); // LoadOverworldThunderGfx
		} else if (c == DONE) {
			tiles(tables::SOUTH_2);
			place(object(5), THUNDER_CLOUD);
		}
		return;
	case SOWFUNC_RAISE_TOWER: // Func_b4567
		if (c == DONE) {
			tiles(tables::SOUTH_3);
			if (progress_.cur_event())
				return;
			place(object(15), {0x29, 0x78, 0x1f});
			if (progress_.is_night())
				object(15).state() = 0x1e;
			return;
		}
		if (!(c & 0x80))
			return;
		place(object(2), {0x49, 0x78, 0x00});
		place(object(3), {0x50, 0x78, 0x0c});
		for (int row = 9; row < 9 + 3; row++)
			priority(map_.attributes(row, 14), 2);
		gfx(rom::OVERWORLD_TOWER_GFX.bank, rom::OVERWORLD_TOWER_GFX.addr, 0x60); // LoadOverworldTowerGfx
		return;
	case SOWFUNC_FAN: // Func_b45c8
		if (c == DONE)
			return;
		if (c) {
			place(object(1), {0x5c, 0x82, 0x00});
			place(object(8), {0x64, 0x78, 0x19});
			gfx(rom::OVERWORLD_FAN_GFX.bank, rom::OVERWORLD_FAN_GFX.addr, 0x60); // LoadOverworldFanGfx
		}
		place(object(9), FAN_STONE);
		return;
	case SOWFUNC_SUMMON_SNAKE: // Func_b45f5
		if (!c)
			return;
		if (c != DONE)
			place(object(1), {0x37, SCREEN_WIDTH_PX, 0x16});
		place(object(7), SNAKE_PLACE);
		if (c != DONE)
			object(7).state() = 0;
		return;
	case SOWFUNC_EARTHQUAKE: // Func_b461b
	case SOWFUNC_GREEN_MUSIC_BOX: { // Func_b4637
		bool quake = param == SOWFUNC_EARTHQUAKE;
		if (!c)
			return;
		if (c & 0x80) {
			place(object(2), quake ? Place{0x5f, 0x3d, 0x00} : Place{0x20, 0x48, 0x00});
			gfx(rom::OVERWORLD_THUNDER_GFX.bank, rom::OVERWORLD_THUNDER_GFX.addr, 0x00); // LoadOverworldThunderGfx
			return;
		}
		tiles(quake ? tables::SOUTH_QUAKE : tables::SOUTH_NOT_QUAKE);
		return;
	}
	case SOWFUNC_EXPLOSIVES: // Func_b4653
		if (!(c & 0x80))
			return;
		place(object(2), {0x20, 0x44, 0x00});
		gfx(rom::OVERWORLD_EXPLOSION1_GFX.bank, rom::OVERWORLD_EXPLOSION1_GFX.addr, 0x00); // LoadOverworldExplosion1Gfx
		return;
	case SOWFUNC_FULL_MOON: // Func_b4665
		if (!c)
			return;
		place(object(14), {0x25, 0x70, 0x20});
		if (c == PLAY || !progress_.is_night())
			return;
		object(14).x() = 0x80;
		object(14).y() = 0x15;
		return;
	default:
		impossible(gb_);
		return;
	}
}

// ---------------------------------------------------------------------------
// The east

void SceneInit::east(uint8_t param, uint8_t c)
{
	static constexpr Place TOWER = {0x55, 0x28, 0x02}; // Func_b46d9.data_1
	static constexpr Place PIPE = {0x37, 0x7c, 0x1c}; // Func_b4832.data_1
	static constexpr Place VINES = {0x45, 0x87, 0x17}; // Func_b47f7.data_1

	switch (param) {
	case 0: // Func_b4001
		impossible(gb_);
		return;
	case EOWFUNC_FREEZE_SEA: // Func_b46a0
		if (!static_cast<uint8_t>(c * 2))
			routines_.copy(code::EAST_2.at(gb_) + 0xb, screen_.bg_pals(4), PAL_SIZE); // Func_b4874: the sea's palette
		if (c == PLAY) {
			place(object(1), {0x64, 0xe8, 0x01});
		} else if (c == DONE) { // the frozen sea
			sea(gb_).period() = 0;
			cliffs(gb_).period() = 0;
			home::copy_far_bytes(gb_, rom::OW_SCENE_FREEZE_SEA_TILEMAP.bank, rom::OW_SCENE_FREEZE_SEA_TILEMAP.addr + 10 * TILEMAP_WIDTH + 15, map_.tiles(10, 15), 0x91);
			home::copy_far_bytes(gb_, rom::OW_SCENE_FREEZE_SEA_ATTRMAP.bank, rom::OW_SCENE_FREEZE_SEA_ATTRMAP.addr + 15, map_.attributes(10, 15), 0x91);
		}
		return;
	case EOWFUNC_EARTHQUAKE: // Func_b46d9
		if (!c) {
			place(object(6), TOWER);
		} else if (c == PLAY) {
			place(object(6), TOWER);
			place(object(15), {0x10, 0x5c, 0x07});
			priority(map_.attributes(10, 3), 4);
			priority(map_.attributes(11, 3), 4);
		} else {
			tiles(tables::EAST_2);
		}
		return;
	case EOWFUNC_FORM_CASTLE: // Func_b4712
		if (!c)
			return;
		if (map_.temp_ow_scene_action() != UNLOCK_LEVEL) { // .Func_b4757: the castle
			place(object(7), {0x28, 0x28, 0x12});
			if (!progress_.is_night())
				object(7).state() = 0x13;
		}
		if (c == PLAY) {
			place(object(1), {0x3f, 0x1c, 0x00});
			object(7).state() = 0;
			gfx(rom::OVERWORLD_EXPLOSION2_GFX.bank, rom::OVERWORLD_EXPLOSION2_GFX.addr, 0x00); // LoadOverworldExplosion2Gfx
			return;
		}
		for (uint16_t data : {tables::EAST_3, tables::EAST_4, tables::EAST_5,
			tables::EAST_6, tables::EAST_7, tables::EAST_8})
			tiles(data);
		return;
	case EOWFUNC_EXPLOSIVES: // Func_b4771
		if (!(c & 0x80))
			return;
		place(object(2), {0x54, 0x22, 0x00});
		place(object(1), {0x4c, 0x48, 0x00});
		gfx(rom::OVERWORLD_EXPLOSION3_GFX.bank, rom::OVERWORLD_EXPLOSION3_GFX.addr, 0x00); // LoadOverworldExplosion3Gfx
		gfx(rom::OVERWORLD_SMOKE_GFX.bank, rom::OVERWORLD_SMOKE_GFX.addr, 0x32); // LoadOverworldSmokeGfx
		return;
	case EOWFUNC_VULCANO_ERUPTION: // Func_b4792
		if (!c)
			return;
		if ((c & 0x80) && unlockable()) {
			place(object(10), {0x54, 0x78, 0x09});
			place(object(12), {0x58, 0x44, 0x0c});
			place(object(13), {0x44, 0x3c, 0x0c});
			place(object(14), {0x3d, 0x45, 0x0f});
			place(object(15), {0x3e, 0x74, 0x0f});
			place(object(11), {0x10, 0x5c, 0x1e});
			gfx(rom::OVERWORLD_FIRE_GFX.bank, rom::OVERWORLD_FIRE_GFX.addr, 0x00); // LoadOverworldFireGfx
		}
		tiles(tables::EAST_9);
		return;
	case EOWFUNC_BURN_VINES: // Func_b47f7
		if (c == DONE)
			return;
		place(object(9), VINES);
		if (c) {
			place(object(1), {0x45, 0x87, 0x00});
			gfx(rom::OVERWORLD_TORCH_GFX.bank, rom::OVERWORLD_TORCH_GFX.addr, 0x40); // LoadOverworldTorchGfx
		}
		return;
	case EOWFUNC_SHOW_WARPED_VOID: // Func_b481b
		if (!c)
			return;
		place(object(5), {0x60, 0x88, 0x19});
		if (c & 0x80)
			object(5).state() = 0;
		return;
	case EOWFUNC_RAISE_PIPE: // Func_b4832
		if (!c)
			return;
		place(object(8), PIPE);
		if (c == DONE)
			return;
		object(8).y() += 0x08;
		place(object(2), {0x40, 0x7c, 0x21});
		priority(map_.attributes(7, 14), 3);
		priority(map_.attributes(8, 14), 3);
		priority(map_.attributes(9, 14), 2);
		return;
	case EOWFUNC_DAYTIME: // Func_b4873
		return;
	default:
		impossible(gb_);
		return;
	}
}

} // namespace wl3::overworld
