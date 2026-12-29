// Holding an object: standing, walking and jumping with it, and throwing
// it. The low nibble of wGrabState says what he does with it; the object
// follows it, and clears it if it's lost.
#pragma once

#include "normal.hpp"

namespace wl3::level::wario {

class Holding : Normal {
public:
	explicit Holding(GB *gb) : Normal(gb) {}

	void enter_picking_up();
	void enter_standing();
	void jump();
	void fall();

	void update_picking_up();
	void update_standing();
	void update_walking();
	void update_airborne();
	void update_smashing();
	void update_charging();
	void update_charged();
	void update_throwing();
	void update_throwing_airborne();

private:
	void enter_walking();
	void enter_airborne();
	void land();
	void smash_ground();
	void enter_charging();
	void enter_charged();
	void throw_it(Animation animation, uint8_t strength);
	void throw_in_air();
	void let_go_and_jump();
	bool throw_finished();

	void handle_standing_input();
	void handle_walking_input();

	bool is_heavy() const { return wario_.grab_state() & (1 << GRAB_HEAVY_F); }
	void set_grab(uint8_t state) { wario_.grab_state() = static_cast<uint8_t>((wario_.grab_state() & GRAB_FLAGS_MASK) + state); }
	// Without the object any more, he just stands there
	bool lost_it();
};

} // namespace wl3::level::wario
