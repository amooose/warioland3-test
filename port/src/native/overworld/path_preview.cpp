// Holding B on a level (bank20.asm, Func_81477): Wario turns into arrows,
// and an arrow runs along each path out of the level, up to the next one.
// path_preview_step is the step, path_preview_frames counts its frames. Each of the four arrows
// (right, left, up, down) keeps its state in a $20-byte slot from preview_arrows,
// swapped in and out of the path walking's variables (preview_arrow, path_line_flags,
// wOWCoords1) to move along its path as Wario does. See overworld.hpp.
#include "path_preview.hpp"

#include <algorithm>

#include "map_walk.hpp"
#include "overworld.hpp"

namespace wl3::overworld {

namespace {

constexpr uint32_t SLOTS_SIZE = 0x8e;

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

constexpr uint16_t ARROW_FRAMESETS = ADDR_Func_81714__framesets;

} // namespace

// Func_81477
void PathPreview::update()
{
	if (!has_bit(input_.down(), B_PAD_B)) {
		// let go: Wario again, where he was
		if (!map_path_.preview_step())
			return;
		if (map_wario_.pose() != OWWARIO_DOWN)
			set_wario_oam(OWWARIO_DOWN);
		uint8_t y = map_path_.preview_wario_y();
		map_path_.owy_coord1() = y;
		map_wario_.y() = y;
		uint8_t x = map_path_.preview_wario_x();
		map_path_.owx_coord1() = x;
		map_wario_.x() = x;
		map_path_.preview_step() = 0;
		return;
	}
	++map_path_.preview_frames();
	switch (map_path_.preview_step()) {
	case 0: // Func_814b2
		map_path_.preview_wario_y() = map_wario_.y();
		map_path_.preview_wario_x() = map_wario_.x();
		break;
	case 1: // Func_814c4: after 10 frames, the arrows on the level
		if (map_path_.preview_frames() < 10)
			return;
		play_sfx(gb_, SFX_113);
		map_path_.owy_coord1() = map_wario_.level_y();
		map_wario_.y() = map_wario_.level_y();
		map_path_.owx_coord1() = map_wario_.level_x();
		map_wario_.x() = map_wario_.level_x();
		set_wario_oam(OWWARIO_ARROWS);
		break;
	case 2:
		start_arrows();
		return;
	case 3:
		move_arrows();
		return;
	default:
		impossible(gb_);
		return;
	}
	next_step();
}

// Func_814bd
void PathPreview::next_step()
{
	map_path_.preview_frames() = 0;
	++map_path_.preview_step();
}

// Func_814ec: the arrows' slots and objects cleared, and the level's paths
void PathPreview::start_arrows()
{
	home::fill(gb_, map_path_.preview_arrow_slot(0), 0, SLOTS_SIZE);
	for (int n = 1; n <= 8; n++)
		scene_objects_.ui(n).clear();
	uint16_t paths = MapWalk(gb_).level_paths();
	level_paths() = paths;
	next_step();
}

// Func_8150c
void PathPreview::move_arrows()
{
	for (uint8_t i = 0; i < 4; i++) {
		swap_arrow(i, true); // .Func_81576
		step_arrow(); // .Func_81615
		swap_arrow(map_path_.preview_arrow_index(), false); // .Func_81595
	}
	// the trails: copies of the arrows' first 8 bytes, at 20 and 40
	// frames, each shown from 4 frames later
	uint8_t frames = map_path_.preview_frames();
	if (frames == 0x14)
		copy_trail(1); // .Func_815c1
	if (map_path_.preview_frames() == 0x28)
		copy_trail(5); // .Func_815e5
	if (map_path_.preview_frames() == 0x2c)
		hide_trail(1); // .Func_81609
	if (map_path_.preview_frames() == 0x40)
		hide_trail(5);
	draw_arrows(); // Func_81714

	for (int n = 0; n < 4; n++) {
		if (arrow(n).script_var() != DONE)
			return;
	}
	--map_path_.preview_step(); // all done: again from the level
}

// .Func_81576 (in) and .Func_81595 (out): an arrow's slot to the path
// walking's variables, or back
void PathPreview::swap_arrow(uint8_t index, bool in)
{
	if (in)
		map_path_.preview_arrow_index() = index;
	uint8_t *slot = map_path_.preview_arrow_slot(index & 0x07); // garbage: the asm's rotates
	const struct {
		uint8_t *vars;
		int size;
	} parts[3] = {{&map_path_.moved_preview_arrow(), 9}, {&map_path_.line_flags(), 7}, {&map_path_.owy_coord1(), 8}};
	if (index > 7)
		impossible(gb_);
	for (auto part : parts) {
		if (in)
			std::copy_n(slot, part.size, part.vars);
		else
			std::copy_n(part.vars, part.size, slot);
		slot += part.size;
	}
}

// .Func_81615: the arrow's step
void PathPreview::step_arrow()
{
	uint8_t &step = arrow().script_var();
	switch (step) {
	case START: { // .Func_81625: a tile off the level, if there's a path
		uint8_t index = map_path_.preview_arrow_index();
		uint8_t y = map_wario_.y();
		uint8_t x = map_wario_.x();
		uint8_t n = static_cast<uint8_t>(index + 1);
		uint8_t delta = (n & 0x02) ? 0xf8 : 0x08;
		if (n < 3)
			x = static_cast<uint8_t>(x + delta);
		else
			y = static_cast<uint8_t>(y + delta);
		arrow().y() = y;
		map_path_.owy_coord1() = y;
		map_path_.owy_coord2() = y;
		map_path_.target_y() = y;
		arrow().x() = x;
		map_path_.owx_coord1() = x;
		map_path_.owx_coord2() = x;
		map_path_.target_x() = x;
		arrow().duration() = 0;
		arrow().frameset_offset() = 0;
		// rrca n times from the swapped d-pad bits: the direction's bit
		uint8_t allowed = map_path_.ow_allowed_d_pad_input();
		allowed = static_cast<uint8_t>(allowed << 4 | allowed >> 4);
		bool carry = false;
		for (uint8_t b = n; b; --b) {
			carry = allowed & 1;
			allowed = static_cast<uint8_t>(allowed >> 1 | allowed << 7);
		}
		arrow().state() = carry ? n : 0;
		++step;
		return;
	}
	case FIND_PATH: { // .Func_8167f: the level the path leads to
		if (!arrow().state()) {
			step = DONE;
			return;
		}
		uint16_t entry = static_cast<uint16_t>(level_paths() + map_path_.preview_arrow_index());
		uint8_t level = mem_[entry];
		map_path_.ow_path_shape() = mem_[static_cast<uint16_t>(entry + 4)];
		if (level == 0x80) {
			step = DONE;
			return;
		}
		uint16_t coords = map_level_coords(gb_, level);
		map_path_.target_y() = mem_[coords];
		map_path_.target_x() = mem_[static_cast<uint16_t>(coords + 1)];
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
		arrow().y() = map_path_.owy_coord1();
		arrow().x() = map_path_.owx_coord1();
		if (map_path_.line_steps_left())
			return;
		if (next_path_leg() == 0xff) {
			map_path_.preview_arrow_wait() = 0;
			++step;
			return;
		}
		MapWalk(gb_).path_distances();
		face_path(); // .Func_816f6
		return;
	case WAIT: { // .Func_816ea: 8 frames at the next level
		uint8_t &counter = map_path_.preview_arrow_wait();
		++counter;
		if (counter < 8)
			return;
		++step;
		return;
	}
	case DONE: // .Func_816f5
		return;
	default:
		impossible(gb_);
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
	uint8_t &flags = map_path_.line_flags();
	uint8_t state;
	if (has_bit(flags, 0))
		state = has_bit(flags, 2) ? 2 : 1;
	else
		state = has_bit(flags, 1) ? 3 : 4;
	arrow().start(state);
}

// .Func_815c1, .Func_815e5: the arrows' objects, copied to the UI objects
// from first
void PathPreview::copy_trail(int first)
{
	for (int n = 0; n < 4; n++)
		scene_objects_.ui(first + n).copy_from(arrow(n));
}

// .Func_81609
void PathPreview::hide_trail(int first)
{
	for (int n = 0; n < 4; n++)
		scene_objects_.ui(first + n).state() = 0;
}

// Func_81714: the arrows, then the copies of them that trail behind
void PathPreview::draw_arrows()
{
	for (int n = 0; n < 4; n++)
		draw_arrow(arrow(n));
	for (int n = 1; n <= 8; n++)
		draw_arrow(scene_objects_.ui(n));
}

// Func_81714.Func_8175d
void PathPreview::draw_arrow(SceneObject obj)
{
	if (!obj.state())
		return;
	uint8_t offset = static_cast<uint8_t>((obj.state() - 1) * 2);
	uint16_t frameset = mem_.word(static_cast<uint16_t>(ARROW_FRAMESETS + offset));
	home::update_ow_animation(gb_, OW_ANIMATION_BANK, obj, frameset);
	home::load_ow_sprite_with_scroll(gb_, BANK_OAM_aa0cf, ADDR_OAM_aa0cf, obj.oam());
}

SceneObject PathPreview::arrow() const { return map_path_.preview_arrow(); }
SceneObject PathPreview::arrow(int n) const { return map_path_.preview_arrow(n); }

void PathPreview::set_wario_oam(uint8_t oam)
{
	MapWalk(gb_).set_wario_oam(oam);
}

} // namespace wl3::overworld
