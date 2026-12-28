// Crouched: still, walking, in the air, and sliding out of an attack.
#pragma once

#include "normal.hpp"

namespace wl3::level::wario {

class Crouching : Normal {
public:
	explicit Crouching(GB *gb) : Normal(gb) {}

	void enter(); // or down the slope he's on
	void enter_sliding();
	void jump();
	void fall();

	void update();
	void update_walking();
	void update_airborne();
	void update_sliding();

private:
	void enter_walking();
	void animate_crouched(Animation animation);
	void enter_airborne();
	void handle_input();
	void handle_walking_input();
	bool leaves_crouch();
	void jump_if_room();
	void attack_if_room();
	bool stands_up(uint8_t state);
	void end_slide();
};

} // namespace wl3::level::wario
