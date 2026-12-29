// In water: diving in, on the surface, and under it, where water currents
// carry him along. Without the flippers he only floats up again.
#pragma once

#include "normal.hpp"

namespace wl3::level::wario {

class Swimming : Normal {
public:
	explicit Swimming(GB *gb) : Normal(gb) {}

	void fall_in();
	void dive_in(); // without the splash
	void sink();    // back under, off a ceiling
	void enter_submerged();
	void enter_knock_back();
	void enter_stung();
	void rise(uint16_t index); // by the thrust's speed there

	void update_diving();
	void update_on_surface();
	void update_moving_on_surface();
	void update_trying_to_submerge();
	void update_submerged();
	void update_thrusting();
	void update_knock_back();
	void update_stung();

private:
	void enter_diving();
	void steer_dive();

	void surface();
	void enter_on_surface();
	void enter_moving_on_surface();
	void enter_trying_to_submerge();
	void bob();
	void handle_surface_input();
	void move_on_surface();
	bool too_shallow();

	void handle_submerged_input();
	void swim_slowly();
	void swim_sideways(bool right);
	void swim_up();
	void swim_down();
	void float_up();
	void recover_from_sting(void (Swimming::*next)());

	void thrust(uint8_t ways);
	void handle_thrust();
	void thrust_sideways(bool right);
	void thrust_up();
	void thrust_down();
	void drift_vertically();
	uint8_t thrust_speed(uint8_t other_ways, uint16_t diagonal) const;

	// The surface above him: looks again
	bool out_of_water();
	// Against something that way: currents don't push him into it
	void set_blocked(uint8_t way) { wario_.swim_direction() = wario_.swim_direction() | way; }

	bool carried(uint8_t ways) const;
	void drift_with_currents();
	void drift_with_last_current();
	void linger();
	bool push(uint8_t way, int distance);
};

} // namespace wl3::level::wario
