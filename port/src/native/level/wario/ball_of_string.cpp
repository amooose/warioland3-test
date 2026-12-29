#include "ball_of_string.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioStringGfx, ADDR_WarioStringGfx, BANK_OAM_171c0, ADDR_OAM_171c0, OAM1};
constexpr Animation WRAP{ADDR_Frameset_17414};
constexpr Animation ROLL{ADDR_Frameset_1741f, ADDR_Frameset_173fe};
constexpr Animation KNOCKED_BACK{ADDR_Frameset_1742a};
constexpr Animation UNWRAP{ADDR_Frameset_17409};
constexpr Animation DIZZY{ADDR_Frameset_17ce2};
constexpr uint8_t BOUNCES = 5; // before the string comes off

} // namespace

void BallOfString::enter_wrapping()
{
	play_sfx(SFX_039);
	home::update_level_music(gb_);
	wario_.state() = WST_GETTING_WRAPPED_IN_STRING;
	stop_moves();
	reset_jump();
	stand_collision_box();
	set_pal(rom::WARIO_STRING_PAL);
	animate(LOOK, WRAP);
}

void BallOfString::update_wrapping()
{
	if (!anim_and_ended(OAM1))
		return;
	if (centre_collision())
		enter_rolling();
	else
		fall();
}

void BallOfString::enter_rolling()
{
	wario_.state() = WST_BALL_O_STRING;
	wario_.transformation_progress() = 1;
	zero(sound_.sfx_loop_counter(), wario_.walk_vel_index(), wario_.state_cycles(), wario_.jump_vel_table(),
		wario_.jump_vel_index());
	collision_box(-1, -24, -9, 9);
	animate(ROLL);
}

void BallOfString::update_rolling()
{
	if (room_transition_check())
		return;
	sfx_loop(12, SFX_ROLL);
	anim(OAM1);
	walk_with_velocity(facing_right());
	limit_roll();
	if (against_wall()) {
		bounce_off();
		return;
	}
	if (!centre_collision()) {
		fall();
		return;
	}
	update_pos_y();
	if (facing_uphill())
		bounce_off();
}

void BallOfString::bounce_off()
{
	flip_dir();
	if (inc_counter() >= BOUNCES) {
		enter_knocked_back();
		return;
	}
	change_animation(ROLL);
	anim(OAM1);
}

void BallOfString::fall()
{
	start_falling(JUMP_VEL_HIGH_JUMP);
	wario_.state() = WST_BALL_O_STRING_AIRBORNE;
}

void BallOfString::update_airborne()
{
	if (transition_or_water())
		return;
	anim(OAM1);
	if (against_wall()) {
		bounce_off();
		return;
	}
	home::apply_jump_velocity(gb_);
	coast();
	limit_roll();
	if (landed())
		enter_rolling();
}

void BallOfString::enter_knocked_back()
{
	wario_.transformation_progress() = 0;
	play_sfx(SFX_BUMP);
	wario_.state() = WST_BALL_O_STRING_KNOCK_BACK;
	wario_.jump_vel_index() = 0x0a;
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	stand_collision_box();
	reset_state_counters();
	animate(KNOCKED_BACK);
}

void BallOfString::update_knocked_back()
{
	if (transition_or_water())
		return;
	anim(OAM1);
	move_by_dir(2);
	if (side_collision(facing_right()))
		move_by_dir(-2);
	jump_vel_move();
	if (rising())
		return;
	if (!airborne_collision()) {
		down_floor_transition();
		return;
	}
	flip_dir();
	home::trigger_floor_transition(gb_);
	enter_unwrapping();
}

void BallOfString::enter_unwrapping()
{
	play_sfx(SFX_03C);
	wario_.state() = WST_GETTING_UNWRAPPED_IN_STRING;
	stand_collision_box();
	reset_state_counters();
	reset_jump();
	animate(UNWRAP);
}

void BallOfString::update_unwrapping()
{
	if (anim_and_ended(OAM1))
		enter_dizzy();
}

void BallOfString::enter_dizzy()
{
	play_sfx(SFX_03D);
	wario_.state() = WST_BALL_O_STRING_DIZZY;
	stand_collision_box();
	reset_state_counters();
	reset_jump();
	wario_.is_intangible() = TRUE;
	animate(DIZZY_LOOK, DIZZY);
}

} // namespace wl3::level::wario
