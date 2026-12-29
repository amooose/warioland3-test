// What the states of Wario as himself share, untransformed: his power-ups,
// jumping, and how moves lead into one another.
#pragma once

#include "state.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

#define WARIO_LOOK(gfx, oam, framesets) {BANK_##gfx, ADDR_##gfx, BANK_##oam, ADDR_##oam, framesets}
inline constexpr Look ROLLING_LOOK = WARIO_LOOK(WarioSlideGfx, OAM_1644a, OAM1);
inline constexpr Look SWIMMING_LOOK = WARIO_LOOK(WarioSwimGfx, OAM_15254, OAM1);
#undef WARIO_LOOK

class Normal : protected WarioState {
protected:
	explicit Normal(GB *gb) : WarioState(gb, rom::UPDATE_WARIO_STATES_GROUP1_BANK) {}

	bool has(uint8_t power_up) const { return progress_.power_up_level() >= power_up; }
	void face(bool right) { wario_.direction() = right ? DIRECTION_RIGHT : DIRECTION_LEFT; }

	// -- On the ground ------------------------------------------------------

	// Ahead by his speed, if nothing's in the way
	void walk_if_possible(bool right)
	{
		if (!against_wall())
			walk_with_velocity(right);
	}
	// Whether there's room above to stand up in
	bool low_ceiling()
	{
		set_collision_top(STANDING_TOP);
		return up_collision();
	}
	// Into the wall ahead, back by `distance`
	void bump_back(int distance);

	// -- In the air ---------------------------------------------------------

	// The high jump boots, with up held
	bool jumps_higher() const { return has(HIGH_JUMP_BOOTS) && held(PAD_UP); }
	void rise_off_object()
	{
		if (wario_.is_on_steppable_object())
			move_y(-2);
	}
	// A jump or a fall by the d-pad, cut short once A is let go
	void steer_jump();
	void walk_in_air(bool right);

	// Falling with down held, he smashes what's below him
	struct AirAnimations {
		Animation jump, smash, super_smash;
	};
	void animate_in_air(const AirAnimations &animations);

	// What ends a fall or a knock back: another room, water or sand
	bool left_the_air();

private:
	uint16_t jump_velocities() const;
};

} // namespace wl3::level::wario
