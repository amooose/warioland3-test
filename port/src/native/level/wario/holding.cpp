#include "holding.hpp"

#include "crouching.hpp"
#include "in_air.hpp"
#include "on_foot.hpp"
#include "swimming.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look THROWING_LOOK{BANK_WarioThrowGfx, ADDR_WarioThrowGfx, BANK_OAM_1606a, ADDR_OAM_1606a, OAM1};

constexpr Animation PICKING_UP{ADDR_Frameset_163ec, ADDR_Frameset_1640c};
constexpr Animation PICKING_UP_HEAVY{ADDR_Frameset_163f5, ADDR_Frameset_16415};
constexpr Animation STANDING{ADDR_Frameset_14a20, ADDR_Frameset_14a23};
constexpr Animation WALKING{ADDR_Frameset_149fe, ADDR_Frameset_14a0f};
constexpr Animation JUMPING{ADDR_Frameset_15fa8, ADDR_Frameset_15fab};
constexpr Animation SMASHING{ADDR_Frameset_15fec, ADDR_Frameset_15fef};
constexpr Animation SUPER_SMASHING{ADDR_Frameset_1605c, ADDR_Frameset_16063};
constexpr Animation POUNDING{ADDR_Frameset_16020, ADDR_Frameset_16037};
constexpr Animation SHAKING_GROUND{ADDR_Frameset_15fd2, ADDR_Frameset_15fdf};
constexpr Animation CHARGING{ADDR_Frameset_1642c, ADDR_Frameset_1642f};
constexpr Animation CHARGED{ADDR_Frameset_16432, ADDR_Frameset_16435};
constexpr Animation HOLDING_CHARGE{ADDR_Frameset_16438, ADDR_Frameset_16441};
constexpr Animation THROWING{ADDR_Frameset_163fe, ADDR_Frameset_1641e};
constexpr Animation THROWING_HARD{ADDR_Frameset_16403, ADDR_Frameset_16423};
constexpr Animation THROWING_IN_AIR{ADDR_Frameset_15fae, ADDR_Frameset_15fb3};

constexpr uint8_t SMASH_FRAMES = 0x1b;

} // namespace

bool Holding::lost_it()
{
	if (wario_.grab_state())
		return false;
	OnFoot(gb_).enter_standing();
	return true;
}

void Holding::let_go_and_jump()
{
	wario_.grab_state() = 0;
	InAir(gb_).jump();
}

void Holding::enter_picking_up()
{
	play_sfx(SFX_GRAB);
	wario_.state() = WST_PICKING_UP;
	reset_state_counters();
	reset_anim();
	stand_collision_box();
	load_gfx(THROWING_LOOK.gfx_bank, THROWING_LOOK.gfx);
	set_oam(THROWING_LOOK.oam_bank, THROWING_LOOK.oam);
	if (wario_.slope_interaction() & (facing_right() ? RIGHT_SLOPE : LEFT_SLOPE)) { // uphill
		enter_standing();
		return;
	}
	change_animation(is_heavy() ? PICKING_UP_HEAVY : PICKING_UP);
	anim(OAM1);
}

void Holding::update_picking_up()
{
	if (pressed(PAD_A)) {
		let_go_and_jump();
		return;
	}
	if (lost_it())
		return;
	if ((wario_.grab_state() & GRAB_STATE_MASK) == GRAB_UNK_02 || anim_and_ended(OAM1))
		enter_standing();
}

// -- Standing ---------------------------------------------------------------

void Holding::enter_standing()
{
	if (lost_it())
		return;
	wario_.state() = WST_GRAB_IDLING;
	zero(wario_.is_smash_attacking(), wario_.is_crouching());
	reset_jump();
	reset_state_counters();
	set_grab(GRAB_IDLE);
	stand_collision_box();
	animate(WALKING_LOOK, STANDING);
}

void Holding::update_standing()
{
	if (room_transition_check() || !still_in(WST_GRAB_IDLING) || lost_it())
		return;
	handle_standing_input();
	if (!still_in(WST_GRAB_IDLING))
		return;
	const bool on_ground = centre_collision();
	if (!still_in(WST_GRAB_IDLING))
		return;
	if (on_ground)
		update_pos_y();
	else
		fall();
}

void Holding::handle_standing_input()
{
	if (pressed(PAD_A))
		jump();
	else if (held(PAD_B))
		enter_charging();
	else if (held(PAD_DOWN))
		Crouching(gb_).enter();
	else if (held(PAD_RIGHT | PAD_LEFT))
		enter_walking();
}

// -- Walking ----------------------------------------------------------------

void Holding::enter_walking()
{
	wario_.state() = WST_GRAB_WALKING;
	sound_.sfx_loop_counter() = 0;
	stand_collision_box();
	face(held(PAD_RIGHT));
	animate(WALKING);
}

void Holding::update_walking()
{
	if (room_transition_check() || !still_in(WST_GRAB_WALKING))
		return;
	if (!wario_.grab_state()) {
		OnFoot(gb_).start_walking();
		return;
	}
	sfx_loop(36, SFX_WALK);
	anim(OAM1);
	handle_walking_input();
	if (!still_in(WST_GRAB_WALKING))
		return;
	if (centre_collision())
		update_pos_y();
	else
		fall();
}

void Holding::handle_walking_input()
{
	if (pressed(PAD_B)) {
		enter_charging();
		return;
	}
	if (pressed(PAD_A)) {
		jump();
		return;
	}
	if (pressed(PAD_DOWN)) {
		if (on_slippery_ground())
			go(SLIP_CROUCHED);
		else
			Crouching(gb_).enter();
		return;
	}
	if (!held(PAD_RIGHT | PAD_LEFT)) {
		if (on_slippery_ground())
			go(SLIP_HOLDING);
		else
			enter_standing();
		return;
	}
	const bool right = held(PAD_RIGHT);
	if (facing_right() != right) {
		enter_standing();
		return;
	}
	if (against_wall())
		return;
	walk_with_velocity(right);

	const uint8_t slope = wario_.slope_interaction();
	const bool uphill = slope && (slope & RIGHT_SLOPE ? right : !right);
	if (uphill && is_heavy())
		cap_walk(0x04, 0x00);
	else if (uphill || is_heavy())
		cap_walk(0x08, 0x04);
	else
		cap_walk(0x10, 0x0c);
}

// -- In the air -------------------------------------------------------------

void Holding::jump()
{
	play_sfx(SFX_JUMP);
	wario_.jump_vel_index() = 0;
	wario_.is_smash_attacking() = FALSE;
	wario_.jump_vel_table() = jumps_higher() ? JUMP_VEL_HIGH_JUMP : JUMP_VEL_NORMAL;
	enter_airborne();
}

void Holding::fall()
{
	set_grab(GRAB_IDLE);
	start_falling(JUMP_VEL_HIGH_JUMP);
	enter_airborne();
}

void Holding::enter_airborne()
{
	wario_.state() = WST_GRAB_AIRBORNE;
	reset_state_counters();
	stand_collision_box();
	animate(AIRBORNE_LOOK, JUMPING);
	if (wario_.is_on_steppable_object())
		update_airborne();
}

void Holding::update_airborne()
{
	if (room_transition_check() || !still_in(WST_GRAB_AIRBORNE))
		return;
	if (blocks_state_.water_interaction()) {
		Swimming(gb_).fall_in();
		return;
	}
	if (!wario_.grab_state()) {
		InAir(gb_).fall();
		return;
	}
	if (wario_.is_in_sand()) {
		go(SINK_IN_SAND);
		return;
	}
	if (pressed(PAD_B)) {
		throw_in_air();
		return;
	}
	steer_jump();
	if (!still_in(WST_GRAB_AIRBORNE))
		return;
	animate_in_air({JUMPING, SMASHING, SUPER_SMASHING});
	if (is_heavy())
		cap_walk(0x08, 0x04);
	if (rising()) {
		if (up_collision())
			wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
		return;
	}
	const bool on_ground = airborne_collision();
	if (!still_in(WST_GRAB_AIRBORNE))
		return;
	if (on_ground)
		land();
	else
		down_floor_transition();
}

void Holding::land()
{
	home::trigger_floor_transition(gb_);
	if (!room_.floor_transition_dir())
		play_sfx(SFX_LAND);
	reset_jump();
	wario_.walk_vel_index() = 0;
	if (wario_.is_smash_attacking())
		smash_ground();
	else
		enter_standing();
}

void Holding::smash_ground()
{
	if (has(SUPER_JUMP_SLAM_OVERALLS)) {
		shake_ground(SFX_GROUND_SHAKE);
		animate(SHAKING_GROUND);
	} else {
		play_sfx(SFX_GROUND_POUND);
		animate(POUNDING);
	}
	wario_.is_smash_attacking() = 0x81;
	wario_.state() = WST_GRAB_SMASH_ATTACKING;
	reset_state_counters();
	stand_collision_box();
}

void Holding::update_smashing()
{
	if (lost_it())
		return;
	anim(OAM1);
	if (inc_counter() < SMASH_FRAMES)
		return;
	wario_.is_smash_attacking() = FALSE;
	enter_standing();
}

// -- Throwing ---------------------------------------------------------------

void Holding::enter_charging()
{
	play_sfx(SFX_02C);
	wario_.state() = WST_THROW_CHARGING;
	reset_state_counters();
	set_grab(GRAB_CHARGE_THROW);
	animate(THROWING_LOOK, CHARGING);
}

void Holding::update_charging()
{
	if (lost_it())
		return;
	if (!held(PAD_B))
		throw_it(THROWING, GRAB_THROW);
	else if (held(PAD_A))
		let_go_and_jump();
	else if (held(PAD_DOWN))
		Crouching(gb_).enter();
	else if (inc_counter() >= (is_heavy() ? THROW_CHARGE_FRAMES_HEAVY : THROW_CHARGE_FRAMES_LIGHT))
		enter_charged();
}

void Holding::enter_charged()
{
	wario_.state() = WST_THROW_FULLY_CHARGED;
	sound_.sfx_loop_counter() = 0;
	reset_state_counters();
	set_grab(GRAB_THROW_FULLY_CHARGED);
	animate(CHARGED);
}

void Holding::update_charged()
{
	sfx_loop(30, SFX_FULLY_CHARGED_THROW);
	if (lost_it())
		return;
	if ((wario_.grab_state() & GRAB_STATE_MASK) != GRAB_HOLD_FULL_CHARGE && first_animation_ended()) {
		wario_.state_counter() = 1;
		set_grab(GRAB_HOLD_FULL_CHARGE);
		reset_anim();
		change_animation(HOLDING_CHARGE);
	}
	anim(OAM1);
	if (!held(PAD_B))
		throw_it(THROWING_HARD, GRAB_THROW | (1 << GRAB_FULL_CHARGE_F));
	else if (held(PAD_A))
		let_go_and_jump();
	else if (held(PAD_DOWN))
		Crouching(gb_).enter();
}

void Holding::throw_it(Animation animation, uint8_t strength)
{
	animate(animation);
	set_grab(strength);
	wario_.state() = WST_THROWING;
	reset_state_counters();
}

void Holding::throw_in_air()
{
	wario_.state() = WST_THROWING_AIRBORNE;
	set_grab(GRAB_THROW);
	reset_state_counters();
	animate(THROWING_IN_AIR);
}

bool Holding::throw_finished()
{
	if (wario_.grab_state()) {
		if (!anim_and_ended(OAM1))
			return false;
		wario_.grab_state() = 0;
	}
	return true;
}

void Holding::update_throwing()
{
	if (throw_finished())
		OnFoot(gb_).enter_standing();
}

void Holding::update_throwing_airborne()
{
	if (throw_finished())
		InAir(gb_).fall();
}

} // namespace wl3::level::wario
