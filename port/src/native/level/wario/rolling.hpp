// Down a slope: he slides, then curls up and rolls on until he hits
// something.
#pragma once

#include "normal.hpp"

namespace wl3::level::wario {

class Rolling : Normal {
public:
	explicit Rolling(GB *gb) : Normal(gb) {}

	void enter_sliding();
	void fall();

	void update_sliding();
	void update();
	void update_airborne();

private:
	void enter();
	void enter_airborne();
	void jump();
	void handle_sliding_input();
	void roll();
};

} // namespace wl3::level::wario
