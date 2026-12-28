// Through a door or a pipe into another room.
#pragma once

#include "normal.hpp"

namespace wl3::level::wario {

class Entering : Normal {
public:
	explicit Entering(GB *gb) : Normal(gb) {}

	void update_door();
	void update_pipe_down() { go_through_pipe(true); }
	void update_pipe_up() { go_through_pipe(false); }

private:
	void go_through_pipe(bool down);
	void change_room();
};

} // namespace wl3::level::wario
