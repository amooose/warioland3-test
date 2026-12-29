#include "rolling.hpp"

#include "in_air.hpp"
#include "on_foot.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation SLIDING{ADDR_Frameset_16708, ADDR_Frameset_1671d};
constexpr Animation ROLLING{ADDR_Frameset_166e6, ADDR_Frameset_166f7};

// wIsRolling
constexpr uint8_t CURLING_UP = 1;
constexpr uint8_t CURLED_UP = 2;

} // namespace

// -- Sliding ----------------------------------------------------------------

void Rolling::enter_sliding()
{
	wario_.state() = WST_SLIDING;
	zero(sound_.sfx_loop_counter(), wario_.is_crouching(), wario_.walk_vel_index(), wario_.grab_state());
	reset_state_counters();
	wario_.is_rolling() = CURLING_UP;
	stand_collision_box();
	const bool right = wario_.slope_interaction() & LEFT_SLOPE;
	if (right)
		particle_near(PARTICLE_SLIDE_DUST_RIGHT, -12, -12);
	else
		particle_near(PARTICLE_SLIDE_DUST_LEFT, 12, -12);
	face(right);
	animate(ROLLING_LOOK, SLIDING);
}

void Rolling::update_sliding()
{
	sfx_loop(12, SFX_ZIP_LINE_SLIDE);
	anim(OAM1);
	handle_sliding_input();
	if (!still_in(WST_SLIDING))
		return;
	if (!check_ground(gb_)) { // the ground below
		fall();
		return;
	}
	wario_.y() = blocks_state_.pos_y();
	wario_.x() = blocks_state_.pos_x();
	if (against_wall())
		bump_back(2);
	else if (anim_ended())
		enter();
}

void Rolling::handle_sliding_input()
{
	if (pressed(PAD_A)) {
		wario_.is_rolling() = 0;
		InAir(gb_).jump();
		return;
	}
	if (pressed(facing_right() ? PAD_LEFT : PAD_RIGHT)) {
		wario_.is_rolling() = 0;
		OnFoot(gb_).enter_standing();
		return;
	}
	walk_if_possible(facing_right());
	cap_walk(0x08, 0x04);
}

// -- Rolling ----------------------------------------------------------------

void Rolling::enter()
{
	wario_.state() = WST_ROLLING;
	sound_.sfx_loop_counter() = 0;
	reset_jump();
	collision_box(-1, -14, -9, 9);
	wario_.is_rolling() = CURLED_UP;
	animate(ROLLING);
}

void Rolling::roll()
{
	walk_with_velocity(facing_right());
	cap_walk(0x18, 0x14);
}

void Rolling::update()
{
	if (room_transition_check())
		return;
	sfx_loop(12, SFX_ROLL);
	anim(OAM1);
	if (pressed(PAD_A)) {
		centre_collision();
		update_pos_y();
		if (facing_uphill())
			bump_back(2);
		else
			jump();
		return;
	}
	roll();
	if (against_wall()) {
		bump_back(3);
		return;
	}
	if (!centre_collision()) {
		fall();
		return;
	}
	update_pos_y();
	if (facing_uphill())
		bump_back(2);
}

// -- In the air -------------------------------------------------------------

void Rolling::jump()
{
	wario_.jump_vel_index() = 0;
	enter_airborne();
}

void Rolling::fall()
{
	wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	enter_airborne();
}

void Rolling::enter_airborne()
{
	wario_.state() = WST_ROLLING_AIRBORNE;
	zero(wario_.slope_interaction(), wario_.grab_state());
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	wario_.is_rolling() = CURLED_UP;
	animate(ROLLING_LOOK, ROLLING);
}

void Rolling::update_airborne()
{
	if (left_the_air())
		return;
	anim(OAM1);
	roll();
	if (against_wall()) {
		bump_back(3);
		return;
	}
	jump_vel_move(rom::JUMP_VEL_TABLE_HIGH_JUMP);
	if (rising()) {
		if (up_collision())
			wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
		return;
	}
	if (landed())
		enter();
}

} // namespace wl3::level::wario
