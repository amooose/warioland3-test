// Starting a room: from the level's start, or on the way from another one.
#pragma once

#include "level_part.hpp"

namespace wl3::level {

class RoomStart : public LevelPart {
public:
	explicit RoomStart(GB *gb) : LevelPart(gb, BANK_StartRoom_FromTransition) {}

	void from_transition();
	void from_level_start(); // or the level saved part way
	void place_wario(); // where he comes in
	// A room's ID in the level, from a position's screen
	void set_room_id(uint8_t y_screen, uint8_t x_screen)
	{
		mem_.level_room_id() = static_cast<uint8_t>(x_screen + ROOMS_ACROSS * y_screen);
	}

private:
	enum { ROOMS_ACROSS = 10 };

	uint8_t way_in() const { return mem_.room_transition_param() & ROOMTRANSITION_MASK; }
	void clear(std::initializer_list<uint16_t> vars)
	{
		for (uint16_t var : vars)
			mem_[var] = 0;
	}
	void start_golf();
	void reset_level();
	void load_room();
	void load_palettes();
	void place_camera();
	void draw_room();
	void spawn_objects();
	void start_hidden_figure_screen();
};

} // namespace wl3::level
