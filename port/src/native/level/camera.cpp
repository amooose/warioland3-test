// The level's camera (camera.asm, and its start in start_room.asm). See
// camera.hpp.
#include "camera.hpp"

namespace wl3::level {

// ---- Scrolling ----

void Camera::scroll_right(uint8_t by)
{
	camera_.scroll_right_edge() = NOT_AT_EDGE;
	const uint8_t last = static_cast<uint8_t>(room_.right_x_limit() - 1);
	camera_.scx() = static_cast<uint16_t>(camera_.scx() + by);
	if (camera_.scx().hi() >= last && camera_.scx().lo() >= furthest_right()) {
		camera_.scx().lo() = furthest_right();
		camera_.scroll_right_edge() = AT_EDGE;
		return;
	}
	// Wario's by the room's left: back to that edge
	if (wario_.x().hi() != room_.left_x_limit())
		return;
	if (wario_.x().lo() >= static_cast<uint8_t>(spacing() - 8 + left_border()))
		return;
	camera_.scx().lo() = left_border();
	camera_.scroll_right_edge() = TURNED_BACK;
}

void Camera::scroll_left(uint8_t by)
{
	camera_.scroll_left_edge() = NOT_AT_EDGE;
	const uint8_t first = room_.left_x_limit();
	camera_.scx() = static_cast<uint16_t>(camera_.scx() - by);
	// (16 pixels on, as it may have gone past the edge)
	const uint16_t ahead = static_cast<uint16_t>(camera_.scx() + 0x10);
	if (ahead >> 8 == first && static_cast<uint8_t>(ahead) < left_border() + 0x10) {
		camera_.scx().hi() = first;
		camera_.scx().lo() = left_border();
		camera_.scroll_left_edge() = AT_EDGE;
		return;
	}
	// Wario's by the room's right: back to that edge
	const uint8_t last = static_cast<uint8_t>(room_.right_x_limit() - 1);
	if (wario_.x().hi() != last)
		return;
	if (wario_.x().lo() < static_cast<uint8_t>(-(SCREEN_WIDTH_PX + 8 - spacing()) - right_border()))
		return;
	camera_.scroll_left_edge() = TURNED_BACK;
	camera_.scx().hi() = last;
	camera_.scx().lo() = furthest_right();
}

void Camera::scroll_down(uint8_t by)
{
	const uint8_t last = static_cast<uint8_t>(room_.lower_y_limit() - 1);
	camera_.scy() = static_cast<uint16_t>(camera_.scy() + by);
	if (camera_.scy().hi() >= last && camera_.scy().lo() >= furthest_down()) {
		camera_.scy().lo() = furthest_down();
		camera_.scroll_down_edge() = AT_EDGE;
		return;
	}
	if (floor_by_floor())
		return;
	// Wario's by the room's top, or above it: back to that edge
	const uint8_t first = room_.upper_y_limit();
	if (wario_.y().hi() > first)
		return;
	if (wario_.y().hi() == first
		&& wario_.y().lo() >= static_cast<uint8_t>(wario_.prev_wario_screen_y_pos() - 0x10 + top_border()))
		return;
	camera_.scy().lo() = top_border();
	camera_.scy().hi() = first;
	camera_.scroll_down_edge() = TURNED_BACK;
}

void Camera::scroll_up(uint8_t by)
{
	const uint8_t first = room_.upper_y_limit();
	camera_.scy() = static_cast<uint16_t>(camera_.scy() - by);
	const uint16_t ahead = static_cast<uint16_t>(camera_.scy() + 0x10);
	if (ahead >> 8 < first || (ahead >> 8 == first && static_cast<uint8_t>(ahead) < top_border() + 0x10)) {
		camera_.scy().hi() = first;
		camera_.scy().lo() = top_border();
		camera_.scroll_up_edge() = AT_EDGE;
		return;
	}
	if (floor_by_floor())
		return;
	// Wario's by the room's bottom: back to that edge
	if (wario_.y().hi() != static_cast<uint8_t>(room_.lower_y_limit() - 1))
		return;
	if (wario_.y().lo() < static_cast<uint8_t>(-(SCREEN_HEIGHT_PX + 0x10 - wario_.prev_wario_screen_y_pos()) - bottom_border()))
		return;
	camera_.scroll_up_edge() = TURNED_BACK;
	camera_.scy().lo() = furthest_down();
}

// ---- Following Wario ----

// Scrolls; unless it reached the room's edge, there's a new row or column
// to draw
void Camera::scroll(void (Camera::*to)(uint8_t), uint8_t by, const uint8_t &edge, int new_edge, uint8_t &delta)
{
	(this->*to)(by);
	if (!edge)
		camera_.level_edge_update_flags() |= 1 << new_edge;
	delta = 0;
}

// Counts the frames he's been still
bool Camera::first_frame(uint8_t &counter)
{
	return !counter++;
}

void Camera::follow_vertically()
{
	auto down = [&](uint8_t by) { scroll(&Camera::scroll_down, by, camera_.scroll_down_edge(), LEVEL_EDGE_UPDATE_DOWN_F, camera_.y_delta()); };
	auto up = [&](uint8_t by) { scroll(&Camera::scroll_up, by, camera_.scroll_up_edge(), LEVEL_EDGE_UPDATE_UP_F, camera_.y_delta()); };
	const uint8_t before = wario_.prev_wario_screen_y_pos(), now = wario_.screen_y_pos();

	if (const uint8_t moved = camera_.y_delta()) {
		// A pixel faster while he's still getting away from it
		camera_.y_wait() = 0;
		if (moved & 0x80)
			up(static_cast<uint8_t>(-moved + (before > now)));
		else
			down(static_cast<uint8_t>(moved + (before < now)));
		return;
	}

	if (blocks_state_.water_interaction() || wario_.jump_vel_index())
		return;
	const uint8_t state = wario_.state();
	if (state == WST_LADDER_SCRATCHING || (state >= WST_LADDER_CLIMBING && state <= WST_LADDER_SLIDING))
		return;
	if (first_frame(camera_.y_wait()))
		return;

	// Off slopes only once he's 8 pixels off, and then by 7
	uint8_t off = static_cast<uint8_t>(before < now ? now - before : before - now);
	if (!wario_.slope_interaction()) {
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
	auto right = [&](uint8_t by) { scroll(&Camera::scroll_right, by, camera_.scroll_right_edge(), LEVEL_EDGE_UPDATE_RIGHT_F, camera_.x_delta()); };
	auto left = [&](uint8_t by) { scroll(&Camera::scroll_left, by, camera_.scroll_left_edge(), LEVEL_EDGE_UPDATE_LEFT_F, camera_.x_delta()); };
	const uint8_t wanted = spacing(), now = wario_.screen_x_pos();

	if (const uint8_t moved = camera_.x_delta()) {
		// A pixel faster while it brings him to his spacing, else slower
		camera_.x_wait() = 0;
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

	if (wario_.transformation() == TRANSFORMATION_FLAT_WARIO && wario_.jump_vel_table())
		return; // drifting down
	if (first_frame(camera_.x_wait()))
		return;
	if (now > wanted)
		right(1);
	else if (now < wanted)
		left(1);
}

// (against the Hidden Figure the screen scrolls by itself, and shakes)
void Camera::update_wario_screen_pos()
{
	const bool hidden_figure = camera_.config_flags() == HIDDEN_FIGURE_CAMCONFIG;
	const uint8_t scy = hidden_figure ? static_cast<uint8_t>(battle_.scy() + camera_.scy_shake()) : screen_.scy();
	const uint8_t scx = hidden_figure ? battle_.scx() : screen_.scx();
	wario_.screen_y_pos() = static_cast<uint8_t>(wario_.y().lo() + OAM_Y_OFS - scy);
	wario_.screen_x_pos() = static_cast<uint8_t>(wario_.x().lo() + OAM_X_OFS - scx);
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
	camera_.room_x_scroll_limit() = 0;
	if (how == (CAM_XSCROLL2 | CAM_TRANSITIONS) || how == CAM_YSCROLL) { // it doesn't scroll sideways
		camera_.scx().hi() = wario_.x().hi();
		camera_.scx().lo() = 0x30;
	} else {
		camera_.scx() = static_cast<uint16_t>(wario_.x() - static_cast<uint8_t>(spacing() - 8));
		const uint16_t view = static_cast<uint16_t>(camera_.scx() - (has_border(CAM_BORDER_LEFT_F) ? 0x20 : 0));
		if (!stop_at_near(camera_.scx(), view, room_.left_x_limit(), camera_.room_x_scroll_limit()))
			stop_at_far(camera_.scx(), has_border(CAM_BORDER_RIGHT_F) ? 0xc0 : 0xa0, room_.right_x_limit(),
				camera_.room_x_scroll_limit());
	}

	if (resuming() && how >= CAM_TRANSITIONS)
		return; // it's on its floor

	camera_.room_y_scroll_limit() = 0;
	camera_.scy() = static_cast<uint16_t>(wario_.y() - 0x60);
	const uint16_t view = static_cast<uint16_t>(camera_.scy() - (has_border(CAM_BORDER_UP_F) ? 0x20 : 0));
	if (stop_at_near(camera_.scy(), view, room_.upper_y_limit(), camera_.room_y_scroll_limit()))
		return;
	if (stop_at_far(camera_.scy(), has_border(CAM_BORDER_DOWN_F) ? 0xb0 : 0x90, room_.lower_y_limit(),
			camera_.room_y_scroll_limit()))
		return;
	if (how >= CAM_TRANSITIONS)
		place_on_floor();
}

// Each screen's height has two floors
void Camera::place_on_floor()
{
	if (wario_.y().lo() >= 0x80) {
		camera_.scy().lo() = 0x68;
		return;
	}
	const uint8_t top = room_.upper_y_limit();
	const uint8_t above = static_cast<uint8_t>(wario_.y().hi() - 1);
	camera_.scy().hi() = above;
	if (above < top) {
		camera_.scy().hi() = top;
		camera_.room_y_scroll_limit() = AT_NEAR_LIMIT;
	} else if (above & 0x80) {
		camera_.scy().hi() = 0;
		camera_.room_y_scroll_limit() = AT_NEAR_LIMIT;
	} else {
		camera_.scy().lo() = 0xe8;
	}
}

void Camera::show_axis(Big16 &scroll, uint8_t &copy, uint8_t low)
{
	scroll.lo() = low;
	copy = low;
}

void Camera::show()
{
	const uint16_t scy = camera_.scy();
	switch (camera_.room_y_scroll_limit()) {
	case AT_NEAR_LIMIT:
		show_axis(camera_.scy(), screen_.scy(), top_border());
		blocks_state_.block_y() = camera_.scy();
		break;
	case AT_FAR_LIMIT:
		show_axis(camera_.scy(), screen_.scy(), furthest_down());
		blocks_state_.block_y() = static_cast<uint16_t>(camera_.scy() - 0x20);
		break;
	default:
		show_axis(camera_.scy(), screen_.scy(), static_cast<uint8_t>(scy));
		blocks_state_.block_y() = static_cast<uint16_t>(scy - 0x18);
		break;
	}

	const uint16_t scx = camera_.scx();
	switch (camera_.room_x_scroll_limit()) {
	case AT_NEAR_LIMIT:
		show_axis(camera_.scx(), screen_.scx(), left_border());
		blocks_state_.block_x() = camera_.scx();
		break;
	case AT_FAR_LIMIT:
		show_axis(camera_.scx(), screen_.scx(), furthest_right());
		blocks_state_.block_x() = static_cast<uint16_t>(camera_.scx() - 0x28);
		break;
	default:
		show_axis(camera_.scx(), screen_.scx(), static_cast<uint8_t>(scx));
		blocks_state_.block_x() = static_cast<uint16_t>(scx >= 0x10 && scx < 0x8010 ? scx - 0x10 : 0);
		break;
	}
	display_.set_scroll(screen_.scx(), screen_.scy());
}

void set_wario_screen_pos(GB *gb) { Camera(gb).update_wario_screen_pos(); }

} // namespace wl3::level
