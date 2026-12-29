// Floor transitions; see floor_transition.hpp.
#include "floor_transition.hpp"

#include "../routines.hpp"
#include "memory.hpp"

namespace wl3::home {

// returns:
// 6 if   $0 <= ypos <  $80
// 5 if  $80 <= ypos < $100
// 4 if $100 <= ypos < $180
// 3 if $180 <= ypos < $200
// 2 if $200 <= ypos < $280
// 1 if $280 <= ypos < $300
uint8_t floor_for_y_pos(GB *gb)
{
	const state::Wario wario(gb);
	uint8_t hi = wario.y().hi();
	uint8_t floor = hi == 1 ? 3 : hi == 2 ? 1 : 5;
	if (wario.y().lo() < 0x80)
		floor++;
	return floor;
}

void update_floor(GB *gb)
{
	const state::Blocks blocks(gb);
	blocks.floor() = floor_for_y_pos(gb);
}

void start_floor_transition(GB *gb, uint8_t floor, bool up)
{
	const state::Blocks blocks(gb);
	const state::Room room(gb);
	const state::Camera camera(gb);
	blocks.floor() = floor;
	uint8_t timer = (!up && floor == 5) ? 0x68 : 0x80;
	if (!up)
		room.floor_transition_timer() = timer;
	play_sfx(gb, SFX_PIPE_EXIT);
	room.floor_transition_dir() = up ? FLOOR_TRANSITION_DOWN : FLOOR_TRANSITION_UP;
	room.is_floor_transition() = TRUE;
	if (up)
		room.floor_transition_timer() = timer;
	camera.room_y_scroll_limit() = 0;
}

namespace {

// wFloor less Wario's floor, if the camera does transitions
bool floor_delta(GB *gb, int &delta, uint8_t &floor)
{
	const state::Camera camera(gb);
	const state::Blocks blocks(gb);
	if ((camera.config_flags() & CAM_SCROLLING_MASK) < CAM_TRANSITIONS)
		return false;
	floor = floor_for_y_pos(gb);
	delta = blocks.floor() - floor;
	return true;
}

} // namespace

bool handle_upwards_floor_transition(GB *gb)
{
	int delta;
	uint8_t floor;
	if (!floor_delta(gb, delta, floor) || delta >= 0)
		return false;
	start_floor_transition(gb, floor, true);
	return true;
}

void handle_downwards_floor_transition(GB *gb)
{
	int delta;
	uint8_t floor;
	if (floor_delta(gb, delta, floor) && delta > 0)
		start_floor_transition(gb, floor, false);
}

void handle_floor_transition(GB *gb)
{
	int delta;
	uint8_t floor;
	if (floor_delta(gb, delta, floor) && delta)
		start_floor_transition(gb, floor, delta < 0);
}

} // namespace wl3::home
