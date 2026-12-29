// The level's camera: it follows Wario within his room.
//
// wCameraSCX and wCameraSCY are its place in the level. How it follows him
// is up to the room (wCameraConfigFlags): freely, sideways only, or from
// floor to floor (CAM_TRANSITIONS), with a border kept out of view on any
// side.
#pragma once

#include "level_part.hpp"
#include "../data/named.hpp"

namespace wl3::level {

class Camera : public LevelPart {
public:
	explicit Camera(GB *gb) : LevelPart(gb, rom::SCROLL_CAMERA_RIGHT_BANK) {}

	// -- A frame --
	// Scrolls with his moves, or back towards him, a little at a time
	void follow_vertically();
	void follow_horizontally();
	void update_wario_screen_pos();

	void scroll_right(uint8_t by);
	void scroll_left(uint8_t by);
	void scroll_down(uint8_t by);
	void scroll_up(uint8_t by);

	// -- A room's start --
	void place(); // around Wario
	void show(); // scrolls there, and finds the first block to draw

private:
	enum : uint8_t { NOT_AT_EDGE = 0, AT_EDGE = 1, TURNED_BACK = 2 }; // wScroll*Edge
	enum : uint8_t { AT_NEAR_LIMIT = 1, AT_FAR_LIMIT = 0xff }; // wCameraRoom*ScrollLimit

	// A side of the screen: where it's an edge of the room, and the border
	// kept out of view there
	bool has_border(int side) const { return camera_.config_flags() & (1 << side); }
	uint8_t left_border() const { return has_border(CAM_BORDER_LEFT_F) ? CAMERA_BORDER_LEFT_W : 0; }
	uint8_t top_border() const { return has_border(CAM_BORDER_UP_F) ? CAMERA_BORDER_UPPER_H : 0; }
	uint8_t right_border() const { return has_border(CAM_BORDER_RIGHT_F) ? CAMERA_BORDER_RIGHT_W : 0; }
	uint8_t bottom_border() const { return has_border(CAM_BORDER_DOWN_F) ? CAMERA_BORDER_LOWER_H : 0; }
	// The furthest it scrolls within the last screen of the room
	uint8_t furthest_right() const { return static_cast<uint8_t>(TILEMAP_WIDTH_PX - SCREEN_WIDTH_PX - right_border()); }
	uint8_t furthest_down() const { return static_cast<uint8_t>(TILEMAP_HEIGHT_PX - (SCREEN_HEIGHT_PX + 8) - bottom_border()); }

	uint8_t scrolling() const { return camera_.config_flags() & CAM_SCROLLING_MASK; }
	bool floor_by_floor() const { return scrolling() >= CAM_TRANSITIONS; }
	uint8_t spacing() const { return wario_.direction() ? camera_.cam_right_spacing() : camera_.cam_left_spacing(); } // on his side

	void scroll(void (Camera::*to)(uint8_t), uint8_t by, const uint8_t &edge, int new_edge, uint8_t &delta);
	bool first_frame(uint8_t &counter);

	bool stop_at_near(WordBE scroll, uint16_t view, uint8_t limit, Byte at_limit);
	bool stop_at_far(WordBE scroll, uint8_t view, uint8_t limit, Byte at_limit);
	void place_on_floor();
	void show_axis(Big16 &scroll, uint8_t &copy, uint8_t low);
};

} // namespace wl3::level
