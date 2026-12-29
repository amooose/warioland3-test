#include "ball.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioBallGfx, ADDR_WarioBallGfx, BANK_OAM_1dcff1, ADDR_OAM_1dcff1, OAM3};
constexpr Animation START{ADDR_Frameset_1dd313};
constexpr Animation FIRST_BOUNCE{ADDR_Frameset_1dd316, ADDR_Frameset_1dd323};
constexpr Animation BOUNCE{ADDR_Frameset_1dd230, ADDR_Frameset_1dd295};
constexpr Animation AIRBORNE{ADDR_Frameset_1dd2f3, ADDR_Frameset_1dd2f6};
constexpr Animation TURN{ADDR_Frameset_1dd28e, ADDR_Frameset_1dd287};
constexpr Animation HOLD_BALL{ADDR_Frameset_1dd26c};
constexpr Animation SQUEEZE{ADDR_Frameset_1dd2d1};
constexpr Animation CHARGE{ADDR_Frameset_1dd27a};
constexpr Animation FLYING{ADDR_Frameset_1dd2ee};

constexpr uint8_t GOALS_TO_WIN = 3;

} // namespace

void Ball::enter_start()
{
	home::update_level_music(gb_);
	collision_box(-1, -20, -9, 9);
	zero(wario_.grab_state(), wario_.attack_counter(), wario_.is_crouching(), wario_.is_rolling(), wario_.is_smash_attacking());
	set_pal(rom::WARIO_BALL_PAL);
	load_gfx(LOOK.gfx_bank, LOOK.gfx);
	set_oam(LOOK.oam_bank, LOOK.oam);
	if (!wario_.jump_vel_table()) {
		bounce(FIRST_BOUNCE);
		return;
	}
	// hit in the air
	wario_.state() = WST_BALL_START;
	sound_.sfx_loop_counter() = 0;
	reset_state_counters();
	wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	animate(START, OAM3);
}

void Ball::update_start()
{
	home::apply_jump_velocity(gb_);
	if (!airborne_collision())
		return;
	update_pos_y();
	bounce(FIRST_BOUNCE);
}

// On the ground, turning if the d-pad says so
void Ball::bounce(Animation animation)
{
	if (held_back()) {
		enter_turning();
		return;
	}
	reset_jump();
	wario_.state() = WST_BALL_BOUNCING;
	animate(animation, OAM3);
}

void Ball::update_bouncing()
{
	if (anim_and_ended(OAM3))
		enter_airborne();
}

void Ball::enter_airborne()
{
	play_sfx(SFX_066);
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	wario_.state() = WST_BALL_AIRBORNE;
	animate(AIRBORNE, OAM3);
}

void Ball::update_airborne()
{
	anim(OAM3);
	home::apply_jump_velocity(gb_);
	coast();
	cap_walk(0x08, 0x04);
	if (rising() || !airborne_collision())
		return;
	update_pos_y();
	bounce(BOUNCE);
}

void Ball::enter_turning()
{
	reset_jump();
	wario_.state() = WST_BALL_TURNING;
	flip_dir();
	animate(TURN, OAM3);
}

void Ball::update_turning()
{
	if (anim_and_ended(OAM3))
		enter_airborne();
}

// ---------------------------------------------------------------------------
// Shoot's throw

void Ball::enter_shot()
{
	wario_.state() = WST_BALL_SHOT;
	sound_.sfx_loop_counter() = 0;
	reset_state_counters();
	reset_jump();
	wario_.auto_move_state() = HELD;
	wario_.is_intangible() = TRUE;
	animate(HOLD_BALL, OAM3);
}

void Ball::update_shot()
{
	const uint8_t phase = wario_.auto_move_state();
	if (phase == THROW) {
		enter_thrown();
		return;
	}
	if (!(phase & PHASE_STARTS))
		anim(OAM3);
	else if (!start_phase(phase & ~PHASE_STARTS))
		return;
	if (wario_.auto_move_state() == SQUEEZED && anim_ended())
		wario_.auto_move_state() = CHARGED | PHASE_STARTS;
}

// False if there's no such phase
bool Ball::start_phase(uint8_t phase)
{
	wario_.auto_move_state() = phase;
	switch (phase) {
	case HELD:
		set_pal(rom::WARIO_BALL_PAL);
		animate(HOLD_BALL, OAM3);
		return true;
	case SQUEEZED:
		animate(SQUEEZE, OAM3);
		return true;
	case CHARGED:
		set_pal(rom::WARIO_BALL_SHOT_PAL);
		animate(CHARGE, OAM3);
		return true;
	}
	return false;
}

void Ball::enter_thrown()
{
	wario_.direction() = DIRECTION_LEFT;
	wario_.state() = WST_BALL_THROWN;
	sound_.sfx_loop_counter() = 0;
	reset_state_counters();
	wario_.jump_vel_index() = 0x06;
	wario_.jump_vel_table() = JUMP_VEL_HIGH_JUMP;
	animate(FLYING, OAM3);
}

void Ball::update_thrown()
{
	anim(OAM3);
	home::apply_jump_velocity(gb_);
	if (rising()) {
		move_x(-3);
		return;
	}
	move_x(-2);
	if (!airborne_collision())
		return;
	stop_flying();
	if (won())
		enter_sent_up();
	else
		go(RECOVER_STUNG);
}

void Ball::stop_flying()
{
	update_pos_y();
	wario_.is_intangible() = FALSE;
	reset_jump();
}

bool Ball::won()
{
	const bool won = bosses_.shoot_goals() == GOALS_TO_WIN;
	return won;
}

void Ball::enter_sent_up()
{
	wario_.state() = WST_BALL_SENT_UPWARDS;
	play_sfx(SFX_066);
	sound_.sfx_loop_counter() = 0;
	reset_state_counters();
	wario_.jump_vel_index() = 0;
	wario_.is_intangible() = TRUE;
	animate(FLYING, OAM3);
}

// Straight up to the ceiling, then down
void Ball::update_sent_up()
{
	anim(OAM3);
	if (rising()) {
		move_y(-3);
		if (up_collision())
			start_falling(JUMP_VEL_NORMAL);
		else
			up_floor_transition();
		return;
	}
	home::apply_jump_velocity(gb_);
	if (!airborne_collision())
		return;
	stop_flying();
	go(RECOVER_STUNG);
}

} // namespace wl3::level::wario
