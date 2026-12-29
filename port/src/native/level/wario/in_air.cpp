#include "in_air.hpp"

#include "crouching.hpp"
#include "on_foot.hpp"
#include "swimming.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation JUMPING{ADDR_Frameset_15f94, ADDR_Frameset_15f97};
constexpr Animation SMASHING{ADDR_Frameset_15f8e, ADDR_Frameset_15f91};
constexpr Animation SUPER_SMASHING{ADDR_Frameset_1604e, ADDR_Frameset_16055};
constexpr Animation LANDING{ADDR_Frameset_15f9a, ADDR_Frameset_15fa1};
constexpr Animation POUNDING{ADDR_Frameset_15ff2, ADDR_Frameset_16009};
constexpr Animation SHAKING_GROUND{ADDR_Frameset_15fb8, ADDR_Frameset_15fc5};

constexpr int SMASH_FRAMES = 0x1b;

} // namespace

// -- Jumping and falling ----------------------------------------------------

void InAir::enter()
{
	wario_.state() = WST_AIRBORNE;
	zero(wario_.slope_interaction(), wario_.is_crouching(), wario_.attack_counter());
	reset_state_counters();
	stand_collision_box();
	animate(AIRBORNE_LOOK, JUMPING);
	rise_off_object();
}

void InAir::stand_up()
{
	wario_.jump_vel_table() = jumps_higher() ? JUMP_VEL_HIGH_JUMP : JUMP_VEL_NORMAL;
	enter();
}

void InAir::jump()
{
	play_sfx(SFX_JUMP);
	wario_.jump_vel_index() = 0;
	wario_.is_smash_attacking() = FALSE;
	wario_.jumping_upwards() = TRUE;
	stand_up();
}

void InAir::jump_out_of_water()
{
	play_sfx(SFX_SPLASH);
	wario_.jump_vel_index() = 1;
	wario_.jumping_upwards() = TRUE;
	wario_.do_full_jump() = TRUE;
	stand_up();
}

void InAir::jump_out_of_sand()
{
	wario_.jump_vel_index() = 0;
	wario_.jumping_upwards() = TRUE;
	wario_.do_full_jump() = TRUE;
	wario_.jump_vel_table() = jumps_higher() ? JUMP_VEL_NORMAL : JUMP_VEL_KNOCK_BACK;
	enter();
}

void InAir::fall()
{
	wario_.jumping_upwards() = FALSE;
	fall_on();
}

void InAir::fall_on()
{
	wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	stand_up();
}

void InAir::update()
{
	if (room_transition_check())
		return;
	if (!rising()) {
		if (blocks_state_.water_interaction()) {
			Swimming(gb_).fall_in();
			return;
		}
		if (wario_.is_in_sand()) {
			go(SINK_IN_SAND);
			return;
		}
		if (climbs_on())
			return;
	}
	if (!still_in(WST_AIRBORNE))
		return;
	steer_jump();
	if (!still_in(WST_AIRBORNE))
		return;
	animate_in_air({JUMPING, SMASHING, SUPER_SMASHING});

	if (rising()) {
		if (!hit_ceiling(WST_AIRBORNE))
			return;
		if (blocks_state_.jump_collision())
			fall_on();
		else
			center_on_ladder(); // through a gap over a ladder
		return;
	}
	const bool on_ground = airborne_collision();
	if (!still_in(WST_AIRBORNE))
		return;
	if (!on_ground) {
		down_floor_transition();
		return;
	}
	update_pos_y();
	particle_at_wario(PARTICLE_DUST);
	if (wario_.jump_vel_index() >= MAX_JUMP_VEL_INDEX && !held(PAD_RIGHT | PAD_LEFT))
		land_hard();
	else
		land_softly();
}

bool InAir::climbs_on()
{
	if (wario_.ladder_interaction() && held(PAD_UP)) {
		go(CLIMB_LADDER);
		return true;
	}
	if (!still_in(WST_AIRBORNE))
		return true;
	look_at_head();
	if (wario_.is_near_fence() && held(PAD_UP)) {
		go(CLIMB_FENCE);
		return true;
	}
	return false;
}

// -- Landing ----------------------------------------------------------------

void InAir::land_softly()
{
	home::trigger_floor_transition(gb_, false);
	reset_jump();
	if (smashes_ground())
		return;
	if (held(PAD_DOWN) || low_ceiling())
		Crouching(gb_).enter();
	else if (held(PAD_RIGHT | PAD_LEFT))
		OnFoot(gb_).enter_walking();
	else
		OnFoot(gb_).enter_standing();
}

void InAir::land_hard()
{
	home::trigger_floor_transition(gb_, false);
	reset_jump();
	reset_anim();
	wario_.walk_vel_index() = 0;
	if (smashes_ground())
		return;
	if (held(PAD_DOWN)) {
		Crouching(gb_).enter();
		return;
	}
	play_sfx(SFX_LAND);
	wario_.state() = WST_LANDING;
	set_oam(AIRBORNE_LOOK.oam_bank, AIRBORNE_LOOK.oam);
	change_animation(LANDING);
	anim(OAM1);
}

void InAir::update_landing()
{
	if (pressed(PAD_RIGHT | PAD_LEFT)) {
		OnFoot(gb_).start_walking();
		return;
	}
	if (!anim_and_ended(OAM1))
		return;
	if (pressed(PAD_A) || (held(PAD_A) && !wario_.jumping_upwards())) {
		jump();
		if (has(HIGH_JUMP_BOOTS)) // high without up held
			wario_.jump_vel_table() = JUMP_VEL_HIGH_JUMP;
		return;
	}
	if (held(PAD_DOWN))
		Crouching(gb_).enter();
	else
		OnFoot(gb_).enter_standing();
}

// -- Smashing the ground ----------------------------------------------------

bool InAir::smashes_ground()
{
	if (!wario_.is_smash_attacking())
		return false;
	if (has(SUPER_JUMP_SLAM_OVERALLS))
		shake_the_ground();
	else
		pound_ground();
	return true;
}

void InAir::pound_ground()
{
	play_sfx(SFX_GROUND_POUND);
	enter_smashing(POUNDING);
}

void InAir::shake_the_ground()
{
	shake_ground(SFX_GROUND_SHAKE);
	enter_smashing(SHAKING_GROUND);
}

void InAir::enter_smashing(Animation animation)
{
	change_look(AIRBORNE_LOOK);
	animate(animation);
	wario_.is_smash_attacking() = 0x81;
	wario_.state() = WST_SMASH_ATTACKING;
	reset_state_counters();
	reset_jump();
	stand_collision_box();
}

void InAir::update_smashing()
{
	anim(OAM1);
	if (inc_counter() < SMASH_FRAMES)
		return;
	wario_.is_smash_attacking() = FALSE;
	OnFoot(gb_).enter_standing();
}

} // namespace wl3::level::wario
