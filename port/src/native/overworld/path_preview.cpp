// Holding B on a level (bank20.asm, Func_81477): Wario turns into arrows,
// and an arrow runs along each path out of the level, up to the next one.
// w2d0e3 is the step, w2d0e2 counts its frames. Each of the four arrows
// (right, left, up, down) keeps its state in a $20-byte slot from w2d800,
// swapped in and out of the path walking's variables (w2d880, w2d0a0,
// wOWCoords1) to move along its path as Wario does. See overworld.hpp.
#include "path_preview.hpp"
#include "map_walk.hpp"
#include "overworld.hpp"

namespace wl3::overworld {

namespace {

constexpr uint16_t SLOTS = w2d800;
constexpr uint16_t SLOT_SIZE = 0x20;
constexpr uint16_t SLOTS_SIZE = 0x8e;

// the arrow being moved: w2d880 (9 bytes), w2d0a0 (7) and wOWCoords1 (8)
constexpr uint16_t ARROW = w2d880;
constexpr uint16_t ARROW_Y = ARROW + 0;
constexpr uint16_t ARROW_X = ARROW + 1;
constexpr uint16_t ARROW_DURATION = ARROW + 4;
constexpr uint16_t ARROW_FRAMESET_OFFSET = ARROW + 5;
constexpr uint16_t ARROW_STATE = ARROW + 6; // its animation (direction + 1)
constexpr uint16_t ARROW_STEP = ARROW + 7;
constexpr uint16_t ARROW_COUNTER = ARROW + 8;
constexpr uint16_t ARROW_INDEX = w2d88b;
constexpr uint16_t LEVEL_PATHS = w2d889; // this level's paths (Func_82111)
constexpr uint16_t SAVED_COORDS = w2d88e; // Wario's, while he's arrows

// .Func_81615's steps
enum Step : uint8_t {
	START,
	FIND_PATH,
	START_PATH,
	MOVE,
	WAIT,
	DONE,
};

constexpr uint8_t OW_ANIMATION_BANK = 0x2a;

// Func_81714: the arrows' animation states, drawn in turn: the four
// slots, then the copies of them at wOWUIObj1 and w2d160 that trail behind
constexpr uint16_t ARROW_STATES[12] = {
	wDayNightTransistionSteps, wPalFade1Colour1BlueUnk3, wPalFade1Colour3RedUnk3, wPalFade1Colour4GreenUnk3,
	wOWUIObj1State, wOWUIObj2State, wd156, w2d15e,
	w2d166, w2d16e, w2d176, w2d17e,
};
static_assert(wDayNightTransistionSteps == SLOTS + 6 && wPalFade1Colour4GreenUnk3 == SLOTS + 3 * SLOT_SIZE + 6);
constexpr uint16_t ARROW_FRAMESETS = ADDR_Func_81714 + 0x6f; // Func_81714.framesets

} // namespace

// Func_81477
void PathPreview::update()
{
	if (!has_bit(wram_.joypad_down(), B_PAD_B)) {
		// let go: Wario again, where he was
		if (!wram_.path_preview_step())
			return;
		if (wram_.map_wario_pose() != OWWARIO_DOWN)
			set_wario_oam(OWWARIO_DOWN);
		uint8_t y = mem_[SAVED_COORDS + 0];
		wram_.owy_coord1() = y;
		wram_.map_wario_y() = y;
		uint8_t x = mem_[SAVED_COORDS + 1];
		wram_.owx_coord1() = x;
		wram_.map_wario_x() = x;
		wram_.path_preview_step() = 0;
		return;
	}
	++wram_.path_preview_frames();
	switch (wram_.path_preview_step()) {
	case 0: // Func_814b2
		mem_[SAVED_COORDS + 0] = wram_.map_wario_y();
		mem_[SAVED_COORDS + 1] = wram_.map_wario_x();
		break;
	case 1: // Func_814c4: after 10 frames, the arrows on the level
		if (wram_.path_preview_frames() < 10)
			return;
		play_sfx(mem_, SFX_113);
		wram_.owy_coord1() = wram_.wario_level_y();
		wram_.map_wario_y() = wram_.wario_level_y();
		wram_.owx_coord1() = wram_.wario_level_x();
		wram_.map_wario_x() = wram_.wario_level_x();
		set_wario_oam(OWWARIO_ARROWS);
		break;
	case 2:
		start_arrows();
		return;
	case 3:
		move_arrows();
		return;
	default:
		unrealistic();
		return;
	}
	next_step();
}

// Func_814bd
void PathPreview::next_step()
{
	wram_.path_preview_frames() = 0;
	++wram_.path_preview_step();
}

// Func_814ec: the arrows' slots and objects cleared, and the level's paths
void PathPreview::start_arrows()
{
	for (uint16_t i = 0; i < SLOTS_SIZE; i++)
		mem_[SLOTS + i] = 0;
	for (uint16_t i = 0; i < 0x40; i++)
		mem_[wOWUIObj1 + i] = 0;
	uint16_t paths = MapWalk(gb_).level_paths();
	mem_[LEVEL_PATHS + 0] = static_cast<uint8_t>(paths);
	mem_[LEVEL_PATHS + 1] = static_cast<uint8_t>(paths >> 8);
	next_step();
}

// Func_8150c
void PathPreview::move_arrows()
{
	for (uint8_t i = 0; i < 4; i++) {
		swap_arrow(i, true); // .Func_81576
		step_arrow(); // .Func_81615
		swap_arrow(mem_[ARROW_INDEX], false); // .Func_81595
	}
	// the trails: copies of the arrows' first 8 bytes, at 20 and 40
	// frames, each shown from 4 frames later
	uint8_t frames = wram_.path_preview_frames();
	if (frames == 0x14)
		copy_trail(wOWUIObj1); // .Func_815c1
	if (wram_.path_preview_frames() == 0x28)
		copy_trail(w2d160); // .Func_815e5
	if (wram_.path_preview_frames() == 0x2c)
		hide_trail(wOWUIObj1State); // .Func_81609
	if (wram_.path_preview_frames() == 0x40)
		hide_trail(w2d160 + 6);
	draw_arrows(); // Func_81714

	for (uint16_t slot = 0; slot < 4; slot++) {
		if (mem_[static_cast<uint16_t>(SLOTS + slot * SLOT_SIZE + 7)] != DONE)
			return;
	}
	--wram_.path_preview_step(); // all done: again from the level
}

// .Func_81576 (in) and .Func_81595 (out): an arrow's slot to the path
// walking's variables, or back
void PathPreview::swap_arrow(uint8_t index, bool in)
{
	if (in)
		mem_[ARROW_INDEX] = index;
	// rlca / swap a: index * 32 for the four slots
	uint8_t rotated = static_cast<uint8_t>(index << 1 | index >> 7);
	uint8_t offset = static_cast<uint8_t>(rotated << 4 | rotated >> 4);
	uint16_t slot = static_cast<uint16_t>(SLOTS + offset);
	static constexpr struct {
		uint16_t addr;
		uint8_t size;
	} PARTS[3] = {{ARROW, 9}, {w2d0a0, 7}, {wOWCoords1, 8}};
	for (auto part : PARTS) {
		for (uint8_t i = 0; i < part.size; i++) {
			if (in)
				mem_[static_cast<uint16_t>(part.addr + i)] = mem_[slot];
			else
				mem_[slot] = mem_[static_cast<uint16_t>(part.addr + i)];
			slot = static_cast<uint16_t>(slot + 1);
		}
	}
}

// .Func_81615: the arrow's step
void PathPreview::step_arrow()
{
	Byte step = mem_[ARROW_STEP];
	switch (step) {
	case START: { // .Func_81625: a tile off the level, if there's a path
		uint8_t index = mem_[ARROW_INDEX];
		uint8_t y = wram_.map_wario_y();
		uint8_t x = wram_.map_wario_x();
		uint8_t n = static_cast<uint8_t>(index + 1);
		uint8_t delta = (n & 0x02) ? 0xf8 : 0x08;
		if (n < 3)
			x = static_cast<uint8_t>(x + delta);
		else
			y = static_cast<uint8_t>(y + delta);
		mem_[ARROW_Y] = y;
		wram_.owy_coord1() = y;
		wram_.owy_coord2() = y;
		wram_.path_target_y() = y;
		mem_[ARROW_X] = x;
		wram_.owx_coord1() = x;
		wram_.owx_coord2() = x;
		wram_.path_target_x() = x;
		mem_[ARROW_DURATION] = 0;
		mem_[ARROW_FRAMESET_OFFSET] = 0;
		// rrca n times from the swapped d-pad bits: the direction's bit
		uint8_t allowed = wram_.ow_allowed_d_pad_input();
		allowed = static_cast<uint8_t>(allowed << 4 | allowed >> 4);
		bool carry = false;
		for (uint8_t b = n; b; --b) {
			carry = allowed & 1;
			allowed = static_cast<uint8_t>(allowed >> 1 | allowed << 7);
		}
		mem_[ARROW_STATE] = carry ? n : 0;
		++step;
		return;
	}
	case FIND_PATH: { // .Func_8167f: the level the path leads to
		if (!mem_[ARROW_STATE]) {
			step = DONE;
			return;
		}
		uint16_t entry = static_cast<uint16_t>(mem_.word(LEVEL_PATHS) + mem_[ARROW_INDEX]);
		uint8_t level = mem_[entry];
		wram_.ow_path_shape() = mem_[static_cast<uint16_t>(entry + 4)];
		if (level == 0x80) {
			step = DONE;
			return;
		}
		uint16_t coords = map_level_coords(gb_, level);
		wram_.path_target_y() = mem_[coords];
		wram_.path_target_x() = mem_[static_cast<uint16_t>(coords + 1)];
		++step;
		return;
	}
	case START_PATH: // .Func_816b3
		next_path_leg();
		MapWalk(gb_).path_distances();
		++step;
		return;
	case MOVE: // .Func_816be: along the path, as Wario walks
		MapWalk(gb_).path_step();
		mem_[ARROW_Y] = wram_.owy_coord1();
		mem_[ARROW_X] = wram_.owx_coord1();
		if (wram_.path_line_steps_left())
			return;
		if (next_path_leg() == 0xff) {
			mem_[ARROW_COUNTER] = 0;
			++step;
			return;
		}
		MapWalk(gb_).path_distances();
		face_path(); // .Func_816f6
		return;
	case WAIT: { // .Func_816ea: 8 frames at the next level
		Byte counter = mem_[ARROW_COUNTER];
		++counter;
		if (counter < 8)
			return;
		++step;
		return;
	}
	case DONE: // .Func_816f5
		return;
	default:
		unrealistic();
		return;
	}
}

// Func_810fc: the path's next leg; its new shape, or $ff at its end
uint8_t PathPreview::next_path_leg()
{
	return MapWalk(gb_).next_path_leg();
}

// .Func_816f6: the arrow pointing along the leg (1 right, 2 left, 3 up,
// 4 down), its animation from the start
void PathPreview::face_path()
{
	uint8_t &flags = wram_.path_line_flags();
	uint8_t state;
	if (has_bit(flags, 0))
		state = has_bit(flags, 2) ? 2 : 1;
	else
		state = has_bit(flags, 1) ? 3 : 4;
	mem_[ARROW_STATE] = state;
	mem_[ARROW_FRAMESET_OFFSET] = 0;
	mem_[ARROW_DURATION] = 0;
}

// .Func_815c1, .Func_815e5: the arrows' first 8 bytes (an OW object each)
void PathPreview::copy_trail(uint16_t dest)
{
	for (uint16_t slot = 0; slot < 4; slot++) {
		for (uint16_t i = 0; i < 8; i++)
			mem_[static_cast<uint16_t>(dest + slot * 8 + i)] = mem_[static_cast<uint16_t>(SLOTS + slot * SLOT_SIZE + i)];
	}
}

// .Func_81609: the four objects' states from hl, cleared
void PathPreview::hide_trail(uint16_t state)
{
	for (uint16_t i = 0; i < 4; i++)
		mem_[static_cast<uint16_t>(state + i * 8)] = 0;
}

// Func_81714
void PathPreview::draw_arrows()
{
	for (uint16_t state : ARROW_STATES) {
		// .Func_8175d
		uint8_t s = mem_[state];
		if (!s)
			continue;
		uint8_t offset = static_cast<uint8_t>((s - 1) * 2);
		uint16_t frameset = mem_.word(static_cast<uint16_t>(ARROW_FRAMESETS + offset));
		// ld a, [hld] / dec l: the duration, two bytes before the state
		uint16_t duration = static_cast<uint16_t>(state - 1);
		duration = static_cast<uint16_t>((duration & 0xff00) | static_cast<uint8_t>(duration - 1));
		int frame = home::update_ow_animation(gb_, OW_ANIMATION_BANK, duration, frameset);
		home::load_ow_sprite_with_scroll(gb_, BANK_OAM_aa0cf, ADDR_OAM_aa0cf, home::ow_anim_object(duration, frame));
	}
}

void PathPreview::set_wario_oam(uint8_t oam)
{
	MapWalk(gb_).set_wario_oam(oam);
}

} // namespace wl3::overworld

using wl3::overworld::PathPreview;

// Func_80ff7 (map_walk.cpp) calls it and reloads what it uses after.
PORT_EX(Func_81477, 0, ALL_REGISTERS) { PathPreview(gb).update(); }

// The unreferenced Func_8143d also runs these two, through a jumptable, and
// reloads every register after them.
PORT_EX(Func_814ec, 0, ALL_REGISTERS) { PathPreview(gb).start_arrows(); }
PORT_EX(Func_8150c, 0, ALL_REGISTERS) { PathPreview(gb).move_arrows(); }

PORT_COVERED(Func_814b2);
PORT_COVERED(Func_814bd);
PORT_COVERED(Func_814c4);
PORT_COVERED(Func_81714);
