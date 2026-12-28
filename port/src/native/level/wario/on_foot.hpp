// Standing, walking and turning round.
#pragma once

#include "normal.hpp"

namespace wl3::level::wario {

class OnFoot : Normal {
public:
	explicit OnFoot(GB *gb) : Normal(gb) {}

	void enter_standing();
	void enter_walking(); // at the speed he has
	void start_walking(); // from rest
	void enter_turning();
	void animate_walking();

	// Standing, or walking if the d-pad is held
	void stand_or_walk();

	void walk_right_if_possible() { walk_if_possible(true); }
	void walk_left_if_possible() { walk_if_possible(false); }

	void update_standing();
	void update_walking();
	void update_turning();

private:
	void handle_standing_input();
	void handle_walking_input();
};

} // namespace wl3::level::wario
