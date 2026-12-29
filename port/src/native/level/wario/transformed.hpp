// The base of Wario's transformations: how they move, land and end.
#pragma once

#include "state.hpp"

namespace wl3::level::wario {

class Transformed : protected WarioState {
protected:
	Transformed(GB *gb, uint8_t code_bank) : WarioState(gb, code_bank) {}
	~Transformed() = default;

	// Whatever he was doing before
	void stop_everything()
	{
		zero(wario_.state_counter(), wario_.state_cycles(), wario_.grab_state(), wario_.attack_counter(),
			wario_.is_crouching(), wario_.is_rolling(), wario_.is_smash_attacking());
	}

	// -- Its end ------------------------------------------------------------

	// Back to normal, standing or falling
	void recover() { home::recover_from_transformation(gb_); }
	void recover_vulnerable() { home::recover_from_transformation(gb_, false); }
	void recover_after_animation(uint8_t frameset_bank)
	{
		if (anim_and_ended(frameset_bank))
			recover();
	}
	void recover_in_water();

	// A frame less of it: the frames left
	uint16_t tick_duration()
	{
		const uint16_t left = static_cast<uint16_t>(wario_.transformation_duration() - 1);
		wario_.transformation_duration() = left;
		return left;
	}

	// -- In the air ---------------------------------------------------------

	// Transformed in the air: false until he has fallen to the ground
	bool on_ground()
	{
		if (!wario_.jump_vel_table())
			return true;
		home::apply_jump_velocity(gb_);
		if (!landed())
			return false;
		reset_jump();
		return true;
	}

	// A heavy jump or fall: he smashes blocks on the way down
	void drop_heavily()
	{
		home::apply_jump_velocity(gb_);
		steer();
		cap_walk(0x08, 0x04);
		if (wario_.jump_vel_index() == FALLING_JUMP_VEL_INDEX)
			wario_.is_smash_attacking() = TRUE;
	}

	// -- Sideways -----------------------------------------------------------

	// Floating a pixel ahead by the d-pad: true if it points behind him
	bool drift()
	{
		if (held_back())
			return true;
		if (held_ahead() && !side_collision(facing_right()))
			move_by_dir(1);
		return false;
	}

	// Which way he sets off: left wins, and with neither the way he faces
	bool sets_off_right() const { return !held(PAD_LEFT) && (held(PAD_RIGHT) || facing_right()); }
};

} // namespace wl3::level::wario
