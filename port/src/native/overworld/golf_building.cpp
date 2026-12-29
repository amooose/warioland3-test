// The golf building, outside (bank2b.asm). See overworld.hpp.
#include "golf_building.hpp"
#include "scene_wario.hpp"
#include "scene_common.hpp"
#include "overworld.hpp"
#include "../home/vblank_routines.hpp"
#include "../data/overworld/golf_building.hpp"

namespace wl3::overworld {

// ApplySceneWarioMovementLeft / Right: Wario's x after the step
uint8_t GolfBuilding::walk(bool right)
{
	return SceneCommon(gb_).walk(right);
}

// _GolfBuilding: the building's screen, Wario coming in from the side
// he came from (or on it, with all the crayons)
void GolfBuilding::init()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	stop_music2(gb_);
	display_.scroll_to(0, 0);
	VBLANK_GOLF_BUILDING.install(gb_);
	SceneCommon(gb_).clear_scene_ram();
	SceneCommon(gb_).clear_scene_objs();
	fill_bg_pals();
	home::copy_far_bytes(gb_, pals::INIT.bank, pals::INIT.addr, screen_.ob_pals(), 8 * PAL_SIZE);
	home::load_far_tiles(gb_, rom::PROLOGUE_BACKGROUND_GFX.bank, rom::PROLOGUE_BACKGROUND_GFX.addr);
	decompress(rom::GOLF_BUILDING_ATTRMAP.bank, rom::GOLF_BUILDING_ATTRMAP.addr, v1BGMap0, true);
	decompress(rom::GOLF_BUILDING_TILEMAP.bank, rom::GOLF_BUILDING_TILEMAP.addr, v0BGMap0, false);
	place_wario();
	SceneWario(gb_).update();
	display_.show(LCDC_DEFAULT);
	++game_.sub_state();
}

// _GolfBuilding.Func_ada43: Wario walking in from the north (left) or
// the west (right); with all the crayons, at the door when he came out
// of it (phase 4), else walking in
void GolfBuilding::place_wario()
{
	auto walk_in = [this] { // .Func_ada4a
		static constexpr uint16_t DATA = ADDR__GolfBuilding__data;
		uint16_t side = static_cast<uint16_t>(DATA + static_cast<uint8_t>(map_path_.next_map_side() * 4));
		scene_objects_.owui_obj1_y_coord() = 0x58;
		scene_objects_.owui_obj1_x_coord() = RomPtr(gb_, rom::GOLF_BUILDING_BANK, side)[0];
		scene_phase() = RomPtr(gb_, rom::GOLF_BUILDING_BANK, side)[2];
		scene_objects_.owui_obj2_y_coord() = 0xff;
		set_wario_state(0);
	};
	if (progress_.crayon_flags() != ALL_CRAYONS) {
		walk_in();
		return;
	}
	if (progress_.ow_level() == LEVEL_GOLF_BUILDING) {
		scene_objects_.owui_obj1_y_coord() = 0x58;
		scene_objects_.owui_obj1_x_coord() = 0x50;
		scene_phase() = 0x04;
		scene_objects_.owui_obj2_y_coord() = 0xff;
		set_wario_state(1);
		return;
	}
	walk_in();
	scene_phase() += 2; // walking up to the door
}

// _GolfBuilding.FillBGPalettes: the building's palettes, each crayon
// colouring in its parts
void GolfBuilding::fill_bg_pals()
{
	struct Part {
		uint8_t offset, count; // in the palettes
	};
	static constexpr Part RED[] = {{7 * PAL_SIZE, PAL_SIZE}};
	static constexpr Part BROWN[] = {{0 * PAL_SIZE + 2, 2}, {1 * PAL_SIZE, 2}, {2 * PAL_SIZE, 6}, {3 * PAL_SIZE + 2, 2}};
	static constexpr Part YELLOW[] = {{4 * PAL_SIZE + 2, 6}};
	static constexpr Part GREEN[] = {{1 * PAL_SIZE + 2, 6}, {5 * PAL_SIZE + 2, 6}};
	static constexpr Part CYAN[] = {{0 * PAL_SIZE + 4, 2}, {3 * PAL_SIZE, 2}, {4 * PAL_SIZE, 2}, {5 * PAL_SIZE, 2}};
	static constexpr Part BLUE[] = {{0 * PAL_SIZE + 6, 2}, {2 * PAL_SIZE + 6, 2}, {3 * PAL_SIZE + 4, 4}};
	static constexpr Part PINK[] = {{6 * PAL_SIZE, PAL_SIZE}};
	struct Crayon {
		int bit;
		const Part *parts;
		size_t count;
	};
	static constexpr Crayon CRAYONS[] = {
		{CRAYON_RED_F, RED, 1}, {CRAYON_BROWN_F, BROWN, 4}, {CRAYON_YELLOW_F, YELLOW, 1},
		{CRAYON_GREEN_F, GREEN, 2}, {CRAYON_CYAN_F, CYAN, 4}, {CRAYON_BLUE_F, BLUE, 3},
		{CRAYON_PINK_F, PINK, 1},
	};

	home::load_bg_pals(gb_, pals::FILL_BG.at(gb_));
	routines_.copy(screen_.bg_pals(), screen_.shown_bg_pals(), 8 * PAL_SIZE);
	for (const Crayon &crayon : CRAYONS) {
		if (!(progress_.crayon_flags() & (1 << crayon.bit)))
			continue;
		for (size_t i = 0; i < crayon.count; i++) {
			const Part &part = crayon.parts[i];
			routines_.copy(pals::FILL_BG_2.at(gb_) + part.offset, screen_.shown_bg_pals() + part.offset, part.count);
		}
	}
	routines_.copy(screen_.shown_bg_pals(), screen_.bg_pals(), 8 * PAL_SIZE);
}

// Func_adbfe: a frame outside the building (B leaves, but in the door's
// phase)
void GolfBuilding::update()
{
	// .Func_adc0b
	if (scene_phase() == 0x04 || !(input_.pressed() & (1 << B_PAD_B)))
		step();
	else
		leave();
	SceneWario(gb_).update();
	routines_.clear_unused_virtual_oam();
}

// Func_adbfe.exit: back to the map
void GolfBuilding::leave()
{
	sound_.sfx().hi() = 0xff; // stop_sfx
	sound_.sfx().lo() = 0x00;
	scene_objects_.owui_obj2_duration() = 0x01;
	game_.sub_state() = 0x08;
}

// Func_adbfe.Func_adc2f: the scene's phases (walking in from either side,
// up to the door; at the door: in, or off either side) and their steps
void GolfBuilding::step()
{
	uint8_t &frames = scene_frames();
	++frames;
	auto next = [&] { // .asm_adc43
		frames = 0;
		++scene_step();
	};
	auto phase = [&](uint8_t value) { // .asm_adc4a
		scene_phase() = value;
		frames = 0;
		scene_step() = 0;
	};
	uint8_t s = scene_step();
	uint8_t p = scene_phase();
	switch (p) {
	case 0: case 1: { // .Func_adc54 / .Func_adc7e: in from the left or
		// the right, then off back to the map
		bool right = p == 0;
		switch (s) {
		case 0: set_wario_state(right ? 0x08 : 0x07); next(); return;
		case 1:
			if (walk(right) != (right ? 0x90 : 0x10))
				return;
			set_wario_state(0);
			next();
			return;
		case 2:
			if (frames >= 0x14)
				next();
			return;
		case 3: leave(); return;
		default: return;
		}
	}
	case 2: case 3: { // .Func_adca9 / .Func_adcda: up to the door
		bool right = p == 2;
		switch (s) {
		case 0: set_wario_state(right ? 0x08 : 0x07); next(); return;
		case 1:
			if (walk(right) != 0x50)
				return;
			set_wario_state(right ? 0x0d : 0x0c);
			next();
			return;
		case 2:
			if (frames < 0x08)
				return;
			set_wario_state(right ? 0x34 : 0x35);
			phase(0x04);
			return;
		default: return;
		}
	}
	case 4: // .Func_add0b: at the door
		switch (s) {
		case 0: case 3: case 5: case 7: { // .Func_add21 and the like: once
			// Wario's in the state
			static constexpr uint8_t STATES[] = {0x01, 0, 0, 0x02, 0, 0x0c, 0, 0x0d};
			if (scene_objects_.owui_obj1_state() == STATES[s])
				next();
			return;
		}
		case 1: // .Func_add2a
			if (frames < 0x10)
				return;
			set_wario_state(0x3c);
			next();
			return;
		case 2: { // .Func_add36: in, or off to a side
			uint8_t pressed = input_.pressed();
			if (pressed & (1 << B_PAD_RIGHT)) {
				map_path_.next_map_side() = WEST;
				map_path_.map_side_level_id() = OW_EXIT_LEFT;
				map_wario_.map_level() = OW_EXIT_LEFT;
				set_wario_state(0x37);
				frames = 0;
				scene_step() = 0x07;
			} else if (pressed & (1 << B_PAD_LEFT)) {
				map_path_.next_map_side() = NORTH;
				map_path_.map_side_level_id() = OW_EXIT_RIGHT;
				map_wario_.map_level() = OW_EXIT_RIGHT;
				set_wario_state(0x36);
				frames = 0;
				scene_step() = 0x05;
			} else if (pressed & (PAD_A | PAD_UP)) {
				set_wario_state(0x30);
				play_sfx(gb_, SFX_12A);
				next();
			}
			return;
		}
		case 4: // .Func_add93: into the building
			if (frames < 0x14)
				return;
			progress_.ow_level() = LEVEL_GOLF_BUILDING;
			game_.sub_state() = 0;
			++game_.state();
			return;
		case 6: // .Func_addae
			if (frames >= 0x04)
				phase(0x01);
			return;
		case 8: // .Func_addc0
			if (frames >= 0x04)
				phase(0x00);
			return;
		default:
			impossible(gb_);
			return;
		}
	default:
		impossible(gb_);
		return;
	}
}

} // namespace wl3::overworld
