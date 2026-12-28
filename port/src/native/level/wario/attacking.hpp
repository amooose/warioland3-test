// The shoulder charge, on the ground and in the air. Garlic makes it
// stronger.
#pragma once

#include "normal.hpp"

namespace wl3::level::wario {

class Attacking : Normal {
public:
	explicit Attacking(GB *gb) : Normal(gb) {}

	void enter();
	void update();
	void update_airborne();

private:
	void handle_input();
	void jump();
	void fall();
	void enter_airborne();
};

} // namespace wl3::level::wario
