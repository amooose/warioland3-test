#include "normal.hpp"

#include "hurt.hpp"
#include "swimming.hpp"

namespace wl3::level::wario {

void Normal::bump_back(int distance)
{
	move_by_dir(-distance);
	Hurt(gb_).bump();
}

uint16_t Normal::jump_velocities() const
{
	switch (mem_.jump_vel_table()) {
	case JUMP_VEL_KNOCK_BACK: return ADDR_JumpVelTable_KnockBack;
	case JUMP_VEL_NORMAL: return ADDR_JumpVelTable_Normal;
	default: return ADDR_JumpVelTable_HighJump;
	}
}

void Normal::steer_jump()
{
	if (!held(PAD_A)) {
		mem_.jumping_upwards() = FALSE;
		if (rising() && !mem_.do_full_jump())
			mem_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	}
	const uint16_t velocities = jump_velocities();
	const bool going_up = jump_vel(velocities) & 0x80;
	if (!going_up)
		mem_.do_full_jump() = FALSE;
	jump_vel_move(velocities);

	if (!held(PAD_RIGHT | PAD_LEFT))
		return;
	walk_in_air(held(PAD_RIGHT));
	home::cap_walk_vel(gb_);
}

void Normal::walk_in_air(bool right)
{
	mem_.is_turning() = FALSE;
	if (facing_right() != right) {
		face(right);
		mem_.is_turning() = TRUE;
	}
	walk_if_possible(right);
}

void Normal::animate_in_air(const AirAnimations &animations)
{
	bool changed = mem_.is_turning();
	if (has(LEAD_OVERALLS)) {
		if (mem_.is_smash_attacking()) {
			if (!held(PAD_DOWN)) {
				mem_.is_smash_attacking() = FALSE;
				changed = true;
			}
		} else if (!rising() && held(PAD_DOWN)) {
			mem_.is_smash_attacking() = TRUE;
			changed = true;
		}
	}
	if (changed) {
		reset_anim();
		if (!mem_.is_smash_attacking())
			change_animation(animations.jump);
		else
			change_animation(has(SUPER_JUMP_SLAM_OVERALLS) ? animations.super_smash : animations.smash);
	}
	anim(OAM1);
}

bool Normal::left_the_air()
{
	if (room_transition_check())
		return true;
	if (mem_.water_interaction()) {
		Swimming(gb_).fall_in();
		return true;
	}
	if (mem_.is_in_sand()) {
		go(SINK_IN_SAND);
		return true;
	}
	return false;
}

} // namespace wl3::level::wario
