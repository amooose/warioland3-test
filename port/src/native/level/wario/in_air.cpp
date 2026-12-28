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
	mem_.wario_state() = WST_AIRBORNE;
	zero(mem_.wario_slope_interaction(), mem_.is_crouching(), mem_.attack_counter());
	reset_state_counters();
	stand_collision_box();
	animate(AIRBORNE_LOOK, JUMPING);
	rise_off_object();
}

void InAir::stand_up()
{
	mem_.jump_vel_table() = jumps_higher() ? JUMP_VEL_HIGH_JUMP : JUMP_VEL_NORMAL;
	enter();
}

void InAir::jump()
{
	play_sfx(SFX_JUMP);
	mem_.jump_vel_index() = 0;
	mem_.is_smash_attacking() = FALSE;
	mem_.jumping_upwards() = TRUE;
	stand_up();
}

void InAir::jump_out_of_water()
{
	play_sfx(SFX_SPLASH);
	mem_.jump_vel_index() = 1;
	mem_.jumping_upwards() = TRUE;
	mem_.do_full_jump() = TRUE;
	stand_up();
}

void InAir::jump_out_of_sand()
{
	mem_.jump_vel_index() = 0;
	mem_.jumping_upwards() = TRUE;
	mem_.do_full_jump() = TRUE;
	mem_.jump_vel_table() = jumps_higher() ? JUMP_VEL_NORMAL : JUMP_VEL_KNOCK_BACK;
	enter();
}

void InAir::fall()
{
	mem_.jumping_upwards() = FALSE;
	fall_on();
}

void InAir::fall_on()
{
	mem_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	stand_up();
}

void InAir::update()
{
	if (room_transition_check())
		return;
	if (!rising()) {
		if (mem_.water_interaction()) {
			Swimming(gb_).fall_in();
			return;
		}
		if (mem_.is_in_sand()) {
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
		if (mem_.jump_collision())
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
	if (mem_.jump_vel_index() >= MAX_JUMP_VEL_INDEX && !held(PAD_RIGHT | PAD_LEFT))
		land_hard();
	else
		land_softly();
}

bool InAir::climbs_on()
{
	if (mem_.ladder_interaction() && held(PAD_UP)) {
		go(CLIMB_LADDER);
		return true;
	}
	if (!still_in(WST_AIRBORNE))
		return true;
	look_at_head();
	if (mem_.is_near_fence() && held(PAD_UP)) {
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
	mem_.walk_vel_index() = 0;
	if (smashes_ground())
		return;
	if (held(PAD_DOWN)) {
		Crouching(gb_).enter();
		return;
	}
	play_sfx(SFX_LAND);
	mem_.wario_state() = WST_LANDING;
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
	if (pressed(PAD_A) || (held(PAD_A) && !mem_.jumping_upwards())) {
		jump();
		if (has(HIGH_JUMP_BOOTS)) // high without up held
			mem_.jump_vel_table() = JUMP_VEL_HIGH_JUMP;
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
	if (!mem_.is_smash_attacking())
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
	mem_.is_smash_attacking() = 0x81;
	mem_.wario_state() = WST_SMASH_ATTACKING;
	reset_state_counters();
	reset_jump();
	stand_collision_box();
}

void InAir::update_smashing()
{
	anim(OAM1);
	if (inc_counter() < SMASH_FRAMES)
		return;
	mem_.is_smash_attacking() = FALSE;
	OnFoot(gb_).enter_standing();
}

} // namespace wl3::level::wario
