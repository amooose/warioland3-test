// The level's camera (camera.asm, and its start in start_room.asm). See
// camera.hpp.
#include "camera.hpp"

namespace wl3::level {

// ---- Scrolling ----

void Camera::scroll_right(uint8_t by)
{
	mem_.scroll_right_edge() = NOT_AT_EDGE;
	const uint8_t last = static_cast<uint8_t>(mem_.room_right_x_limit() - 1);
	mem_.camera_scx() = static_cast<uint16_t>(mem_.camera_scx() + by);
	if (mem_.camera_scx().hi() >= last && mem_.camera_scx().lo() >= furthest_right()) {
		mem_.camera_scx().lo() = furthest_right();
		mem_.scroll_right_edge() = AT_EDGE;
		return;
	}
	// Wario's by the room's left: back to that edge
	if (mem_.wario_x().hi() != mem_.room_left_x_limit())
		return;
	if (mem_.wario_x().lo() >= static_cast<uint8_t>(spacing() - 8 + left_border()))
		return;
	mem_.camera_scx().lo() = left_border();
	mem_.scroll_right_edge() = TURNED_BACK;
}

void Camera::scroll_left(uint8_t by)
{
	mem_.scroll_left_edge() = NOT_AT_EDGE;
	const uint8_t first = mem_.room_left_x_limit();
	mem_.camera_scx() = static_cast<uint16_t>(mem_.camera_scx() - by);
	// (16 pixels on, as it may have gone past the edge)
	const uint16_t ahead = static_cast<uint16_t>(mem_.camera_scx() + 0x10);
	if (ahead >> 8 == first && static_cast<uint8_t>(ahead) < left_border() + 0x10) {
		mem_.camera_scx().hi() = first;
		mem_.camera_scx().lo() = left_border();
		mem_.scroll_left_edge() = AT_EDGE;
		return;
	}
	// Wario's by the room's right: back to that edge
	const uint8_t last = static_cast<uint8_t>(mem_.room_right_x_limit() - 1);
	if (mem_.wario_x().hi() != last)
		return;
	if (mem_.wario_x().lo() < static_cast<uint8_t>(-(SCREEN_WIDTH_PX + 8 - spacing()) - right_border()))
		return;
	mem_.scroll_left_edge() = TURNED_BACK;
	mem_.camera_scx().hi() = last;
	mem_.camera_scx().lo() = furthest_right();
}

void Camera::scroll_down(uint8_t by)
{
	const uint8_t last = static_cast<uint8_t>(mem_.room_lower_y_limit() - 1);
	mem_.camera_scy() = static_cast<uint16_t>(mem_.camera_scy() + by);
	if (mem_.camera_scy().hi() >= last && mem_.camera_scy().lo() >= furthest_down()) {
		mem_.camera_scy().lo() = furthest_down();
		mem_.scroll_down_edge() = AT_EDGE;
		return;
	}
	if (floor_by_floor())
		return;
	// Wario's by the room's top, or above it: back to that edge
	const uint8_t first = mem_.room_upper_y_limit();
	if (mem_.wario_y().hi() > first)
		return;
	if (mem_.wario_y().hi() == first
		&& mem_.wario_y().lo() >= static_cast<uint8_t>(mem_.prev_wario_screen_y_pos() - 0x10 + top_border()))
		return;
	mem_.camera_scy().lo() = top_border();
	mem_.camera_scy().hi() = first;
	mem_.scroll_down_edge() = TURNED_BACK;
}

void Camera::scroll_up(uint8_t by)
{
	const uint8_t first = mem_.room_upper_y_limit();
	mem_.camera_scy() = static_cast<uint16_t>(mem_.camera_scy() - by);
	const uint16_t ahead = static_cast<uint16_t>(mem_.camera_scy() + 0x10);
	if (ahead >> 8 < first || (ahead >> 8 == first && static_cast<uint8_t>(ahead) < top_border() + 0x10)) {
		mem_.camera_scy().hi() = first;
		mem_.camera_scy().lo() = top_border();
		mem_.scroll_up_edge() = AT_EDGE;
		return;
	}
	if (floor_by_floor())
		return;
	// Wario's by the room's bottom: back to that edge
	if (mem_.wario_y().hi() != static_cast<uint8_t>(mem_.room_lower_y_limit() - 1))
		return;
	if (mem_.wario_y().lo() < static_cast<uint8_t>(-(SCREEN_HEIGHT_PX + 0x10 - mem_.prev_wario_screen_y_pos()) - bottom_border()))
		return;
	mem_.scroll_up_edge() = TURNED_BACK;
	mem_.camera_scy().lo() = furthest_down();
}

// ---- Following Wario ----

// Scrolls; unless it reached the room's edge, there's a new row or column
// to draw
void Camera::scroll(void (Camera::*to)(uint8_t), uint8_t by, const uint8_t &edge, int new_edge, uint8_t &delta)
{
	(this->*to)(by);
	if (!edge)
		mem_.level_edge_update_flags() |= 1 << new_edge;
	delta = 0;
}

// Counts the frames he's been still
bool Camera::first_frame(uint8_t &counter)
{
	return !counter++;
}

void Camera::follow_vertically()
{
	auto down = [&](uint8_t by) { scroll(&Camera::scroll_down, by, mem_.scroll_down_edge(), LEVEL_EDGE_UPDATE_DOWN_F, mem_.camera_y_delta()); };
	auto up = [&](uint8_t by) { scroll(&Camera::scroll_up, by, mem_.scroll_up_edge(), LEVEL_EDGE_UPDATE_UP_F, mem_.camera_y_delta()); };
	const uint8_t before = mem_.prev_wario_screen_y_pos(), now = mem_.wario_screen_y_pos();

	if (const uint8_t moved = mem_.camera_y_delta()) {
		// A pixel faster while he's still getting away from it
		mem_.unk_c0d4() = 0;
		if (moved & 0x80)
			up(static_cast<uint8_t>(-moved + (before > now)));
		else
			down(static_cast<uint8_t>(moved + (before < now)));
		return;
	}

	if (mem_.water_interaction() || mem_.jump_vel_index())
		return;
	const uint8_t state = mem_.wario_state();
	if (state == WST_LADDER_SCRATCHING || (state >= WST_LADDER_CLIMBING && state <= WST_LADDER_SLIDING))
		return;
	if (first_frame(mem_.unk_c0d4()))
		return;

	// Off slopes only once he's 8 pixels off, and then by 7
	uint8_t off = static_cast<uint8_t>(before < now ? now - before : before - now);
	if (!mem_.wario_slope_interaction()) {
		if (off < 8)
			return;
		off = 7;
	}
	if (before < now)
		down(off);
	else if (before > now)
		up(off);
}

void Camera::follow_horizontally()
{
	auto right = [&](uint8_t by) { scroll(&Camera::scroll_right, by, mem_.scroll_right_edge(), LEVEL_EDGE_UPDATE_RIGHT_F, mem_.camera_x_delta()); };
	auto left = [&](uint8_t by) { scroll(&Camera::scroll_left, by, mem_.scroll_left_edge(), LEVEL_EDGE_UPDATE_LEFT_F, mem_.camera_x_delta()); };
	const uint8_t wanted = spacing(), now = mem_.wario_screen_x_pos();

	if (const uint8_t moved = mem_.camera_x_delta()) {
		// A pixel faster while it brings him to his spacing, else slower
		mem_.unk_c0d5() = 0;
		const bool leftwards = moved & 0x80;
		uint8_t by = leftwards ? static_cast<uint8_t>(-moved) : moved;
		if (now != wanted)
			by = static_cast<uint8_t>((now > wanted) != leftwards ? by + 1 : by - 1);
		if (leftwards)
			left(by);
		else
			right(by);
		return;
	}

	if (mem_.transformation() == TRANSFORMATION_FLAT_WARIO && mem_.jump_vel_table())
		return; // drifting down
	if (first_frame(mem_.unk_c0d5()))
		return;
	if (now > wanted)
		right(1);
	else if (now < wanted)
		left(1);
}

// (against the Hidden Figure the screen scrolls by itself, and shakes)
void Camera::update_wario_screen_pos()
{
	const bool hidden_figure = mem_.camera_config_flags() == HIDDEN_FIGURE_CAMCONFIG;
	const uint8_t scy = hidden_figure ? static_cast<uint8_t>(mem_.unk_c08a() + mem_.scy_shake()) : mem_.scy();
	const uint8_t scx = hidden_figure ? mem_.unk_c08c() : mem_.scx();
	mem_.wario_screen_y_pos() = static_cast<uint8_t>(mem_.wario_y().lo() + OAM_Y_OFS - scy);
	mem_.wario_screen_x_pos() = static_cast<uint8_t>(mem_.wario_x().lo() + OAM_X_OFS - scx);
}

// ---- A room's start ----

// If the scroll (view: less its border) is before the room, it stops there
bool Camera::stop_at_near(WordBE scroll, uint16_t view, uint8_t limit, Byte at_limit)
{
	const uint8_t hi = static_cast<uint8_t>(view >> 8);
	if (!(hi & 0x80) && hi >= limit && view != limit << 8)
		return false;
	scroll.hi() = limit;
	at_limit = AT_NEAR_LIMIT;
	return true;
}

// If what's in view reaches the room's end, it stops at the last screen
bool Camera::stop_at_far(WordBE scroll, uint8_t view, uint8_t limit, Byte at_limit)
{
	if (static_cast<uint8_t>((scroll + view) >> 8) < limit)
		return false;
	scroll.hi() = static_cast<uint8_t>(limit - 1);
	at_limit = AT_FAR_LIMIT;
	return true;
}

void Camera::place()
{
	const uint8_t how = scrolling();
	mem_.camera_room_x_scroll_limit() = 0;
	if (how == (CAM_XSCROLL2 | CAM_TRANSITIONS) || how == CAM_YSCROLL) { // it doesn't scroll sideways
		mem_.camera_scx().hi() = mem_.wario_x().hi();
		mem_.camera_scx().lo() = 0x30;
	} else {
		mem_.camera_scx() = static_cast<uint16_t>(mem_.wario_x() - static_cast<uint8_t>(spacing() - 8));
		const uint16_t view = static_cast<uint16_t>(mem_.camera_scx() - (has_border(CAM_BORDER_LEFT_F) ? 0x20 : 0));
		if (!stop_at_near(mem_.camera_scx(), view, mem_.room_left_x_limit(), mem_.camera_room_x_scroll_limit()))
			stop_at_far(mem_.camera_scx(), has_border(CAM_BORDER_RIGHT_F) ? 0xc0 : 0xa0, mem_.room_right_x_limit(),
				mem_.camera_room_x_scroll_limit());
	}

	if (resuming() && how >= CAM_TRANSITIONS)
		return; // it's on its floor

	mem_.camera_room_y_scroll_limit() = 0;
	mem_.camera_scy() = static_cast<uint16_t>(mem_.wario_y() - 0x60);
	const uint16_t view = static_cast<uint16_t>(mem_.camera_scy() - (has_border(CAM_BORDER_UP_F) ? 0x20 : 0));
	if (stop_at_near(mem_.camera_scy(), view, mem_.room_upper_y_limit(), mem_.camera_room_y_scroll_limit()))
		return;
	if (stop_at_far(mem_.camera_scy(), has_border(CAM_BORDER_DOWN_F) ? 0xb0 : 0x90, mem_.room_lower_y_limit(),
			mem_.camera_room_y_scroll_limit()))
		return;
	if (how >= CAM_TRANSITIONS)
		place_on_floor();
}

// Each screen's height has two floors
void Camera::place_on_floor()
{
	if (mem_.wario_y().lo() >= 0x80) {
		mem_.camera_scy().lo() = 0x68;
		return;
	}
	const uint8_t top = mem_.room_upper_y_limit();
	const uint8_t above = static_cast<uint8_t>(mem_.wario_y().hi() - 1);
	mem_.camera_scy().hi() = above;
	if (above < top) {
		mem_.camera_scy().hi() = top;
		mem_.camera_room_y_scroll_limit() = AT_NEAR_LIMIT;
	} else if (above & 0x80) {
		mem_.camera_scy().hi() = 0;
		mem_.camera_room_y_scroll_limit() = AT_NEAR_LIMIT;
	} else {
		mem_.camera_scy().lo() = 0xe8;
	}
}

void Camera::show_axis(Big16 &scroll, uint16_t reg, uint8_t &copy, uint8_t low)
{
	scroll.lo() = low;
	mem_[reg] = low;
	copy = low;
}

void Camera::show()
{
	const uint16_t scy = mem_.camera_scy();
	switch (mem_.camera_room_y_scroll_limit()) {
	case AT_NEAR_LIMIT:
		show_axis(mem_.camera_scy(), rSCY, mem_.scy(), top_border());
		mem_.block_y() = mem_.camera_scy();
		break;
	case AT_FAR_LIMIT:
		show_axis(mem_.camera_scy(), rSCY, mem_.scy(), furthest_down());
		mem_.block_y() = static_cast<uint16_t>(mem_.camera_scy() - 0x20);
		break;
	default:
		show_axis(mem_.camera_scy(), rSCY, mem_.scy(), static_cast<uint8_t>(scy));
		mem_.block_y() = static_cast<uint16_t>(scy - 0x18);
		break;
	}

	const uint16_t scx = mem_.camera_scx();
	switch (mem_.camera_room_x_scroll_limit()) {
	case AT_NEAR_LIMIT:
		show_axis(mem_.camera_scx(), rSCX, mem_.scx(), left_border());
		mem_.block_x() = mem_.camera_scx();
		break;
	case AT_FAR_LIMIT:
		show_axis(mem_.camera_scx(), rSCX, mem_.scx(), furthest_right());
		mem_.block_x() = static_cast<uint16_t>(mem_.camera_scx() - 0x28);
		break;
	default:
		show_axis(mem_.camera_scx(), rSCX, mem_.scx(), static_cast<uint8_t>(scx));
		mem_.block_x() = static_cast<uint16_t>(scx >= 0x10 && scx < 0x8010 ? scx - 0x10 : 0);
		break;
	}
}

void set_wario_screen_pos(GB *gb) { Camera(gb).update_wario_screen_pos(); }

} // namespace wl3::level

using wl3::level::Camera;

// No caller reads a register these leave
PORT_EX(ScrollCameraRight, 0, ALL_REGISTERS) { Camera(gb).scroll_right(gb->cpu.b); }
PORT_EX(ScrollCameraLeft, 0, ALL_REGISTERS) { Camera(gb).scroll_left(gb->cpu.b); }
PORT_EX(ScrollCameraDown, 0, ALL_REGISTERS) { Camera(gb).scroll_down(gb->cpu.b); }
PORT_EX(ScrollCameraUp, 0, ALL_REGISTERS) { Camera(gb).scroll_up(gb->cpu.b); }
PORT_EX(SetWarioScreenPos, 0, ALL_REGISTERS) { Camera(gb).update_wario_screen_pos(); }
PORT_EX(LevelScroll_Vertical, 0, ALL_REGISTERS) { Camera(gb).follow_vertically(); }
PORT_EX(LevelScroll_Horizontal, 0, ALL_REGISTERS) { Camera(gb).follow_horizontally(); }
PORT_EX(SetInitialCameraScroll, 0, ALL_REGISTERS) { Camera(gb).place(); }
PORT_EX(ApplyInitialCameraScroll, 0, ALL_REGISTERS) { Camera(gb).show(); }
