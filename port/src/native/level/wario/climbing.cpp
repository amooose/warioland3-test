#include "climbing.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation CLIMB{ADDR_Frameset_158d6};
constexpr Animation HOLD{ADDR_Frameset_15900, ADDR_Frameset_158fd};
constexpr Animation SLIDE{ADDR_Frameset_15945};
constexpr Animation SCRATCH{ADDR_Frameset_15903, ADDR_Frameset_15924};
constexpr Animation CROSS_FENCE{ADDR_Frameset_158f2, ADDR_Frameset_158e7};
constexpr Animation SHAKEN_OFF{ADDR_Frameset_14d0b, ADDR_Frameset_14d10};
constexpr Animation FALLING_OFF{ADDR_Frameset_14d15};

} // namespace

// ---------------------------------------------------------------------------
// Both

void Climbing::climb_animation()
{
	sfx_loop(STEP_SOUND_FRAMES, SFX_CLIMB);
	anim(OAM1);
	if (anim_ended())
		particle_at_wario(PARTICLE_DUST);
}

void Climbing::enter_sliding(uint8_t state)
{
	mem_.wario_state() = state;
	play_sfx(SFX_SLIDE);
	zero(mem_.sfx_loop_counter(), mem_.wario_state_counter(), mem_.wario_state_cycles(),
		mem_.is_getting_off_ladder());
	mem_.jump_vel_table() = 1;
	if (mem_.power_up_level() >= LEAD_OVERALLS)
		mem_.is_smash_attacking() = TRUE;
	animate(SLIDE);
}

void Climbing::update_sliding()
{
	if (room_transition_check())
		return;
	if (!within_reach()) {
		mem_.is_smash_attacking() = FALSE;
		go(FALL);
		return;
	}
	anim(OAM1);
	if (held(PAD_UP)) {
		enter_climbing();
		return;
	}
	move_y(2);
	down_floor_transition();
	if (airborne_collision())
		land();
}

void Climbing::land()
{
	update_pos_y();
	if (!mem_.is_smash_attacking())
		go(STAND);
	else if (mem_.power_up_level() < SUPER_JUMP_SLAM_OVERALLS)
		go(GROUND_POUND);
	else
		go(GROUND_SHAKE);
}

// ---------------------------------------------------------------------------
// Ladders

void OnLadder::enter_climbing()
{
	mem_.wario_state() = WST_LADDER_CLIMBING;
	center_on_ladder();
	zero(mem_.sfx_loop_counter(), mem_.wario_state_counter(), mem_.wario_state_cycles(), mem_.is_smash_attacking(),
		mem_.jump_vel_index(), mem_.jump_vel_table(), mem_.is_getting_off_ladder());
	stand_collision_box();
	animate(CLIMBING_LOOK, CLIMB);
}

void OnLadder::update_climbing()
{
	if (room_transition_check())
		return;
	climb_animation();
	if (all_held(PAD_B | PAD_DOWN))
		enter_sliding(WST_LADDER_SLIDING);
	else if (held(PAD_UP))
		climb_up();
	else if (held(PAD_DOWN))
		climb_down();
	else
		enter_holding();
}

void OnLadder::climb_up()
{
	up_collision();
	if (mem_.jump_collision())
		return;
	move_y(-1);
	if (up_floor_transition() || within_reach())
		return;
	look_at_feet();
	if (!within_reach())
		go(STAND); // at the top
}

void OnLadder::climb_down()
{
	move_y(1);
	if ((mem_.camera_config_flags() & CAM_SCROLLING_MASK) >= CAM_TRANSITIONS) {
		const uint8_t floor = floor_for_y_pos();
		if (mem_.floor() > floor) {
			home::start_floor_transition(gb_, floor, false);
			return;
		}
	}
	look_at_feet();
	const bool on_ladder = within_reach();
	const bool on_ground = centre_collision();
	if (on_ladder) {
		if (on_ground)
			center_on_ladder();
	} else {
		go(on_ground ? STAND : FALL);
	}
}

void OnLadder::enter_holding()
{
	mem_.wario_state() = WST_LADDER_IDLING;
	zero(mem_.jump_vel_index(), mem_.jump_vel_table(), mem_.wario_state_counter(), mem_.wario_state_cycles(),
		mem_.is_smash_attacking(), mem_.is_getting_off_ladder());
	stand_collision_box();
	animate(CLIMBING_LOOK, HOLD);
}

void OnLadder::update_holding()
{
	if (room_transition_check())
		return;
	if (!within_reach()) {
		go(FALL);
		return;
	}
	anim(OAM1);
	if (held(PAD_B) && held(PAD_RIGHT | PAD_LEFT)) {
		if (!blocked_beside(held(PAD_RIGHT)))
			enter_getting_off();
	} else if (held(PAD_UP | PAD_DOWN)) {
		enter_climbing();
	} else if (bored()) {
		enter_scratching();
	}
}

// Whether there's something in the way a block to the side
bool OnLadder::blocked_beside(bool right)
{
	if (right)
		mem_.collision_box_right() = 16;
	else
		mem_.collision_box_left() = static_cast<uint8_t>(-16);
	const bool blocked = side_collision(right);
	mem_.collision_box_left() = static_cast<uint8_t>(-9);
	mem_.collision_box_right() = 9;
	return blocked;
}

// After 512 frames (wWarioStateCounter and wWarioStateCycles count them)
bool OnLadder::bored()
{
	if (!inc_counter())
		++mem_.wario_state_cycles();
	return mem_.wario_state_cycles() >= 2;
}

void OnLadder::update_shaken()
{
	if (room_transition_check())
		return;
	if (!within_reach()) {
		go(FALL);
		return;
	}
	anim(OAM1);
	move_y(2);
	down_floor_transition();
	if (airborne_collision()) {
		update_pos_y();
		go(STAND);
		return;
	}
	if (inc_counter() < 64)
		return;
	enter_holding();
}

void OnLadder::enter_getting_off()
{
	mem_.wario_state() = WST_GETTING_OFF_LADDER;
	zero(mem_.sfx_loop_counter(), mem_.wario_state_counter(), mem_.wario_state_cycles());
	mem_.is_getting_off_ladder() = TRUE;
	mem_.is_intangible() = TRUE;
	mem_.direction() = held(PAD_RIGHT) ? DIRECTION_RIGHT : DIRECTION_LEFT;
}

void OnLadder::update_getting_off()
{
	sfx_loop(STEP_SOUND_FRAMES, SFX_CLIMB);
	move_by_dir(1);
	look_at_ankles();
	if (within_reach())
		return;
	mem_.is_getting_off_ladder() = FALSE;
	mem_.is_intangible() = FALSE;
	go(FALL);
}

void OnLadder::enter_scratching()
{
	mem_.wario_state() = WST_LADDER_SCRATCHING;
	stand_collision_box();
	zero(mem_.jump_vel_index(), mem_.jump_vel_table(), mem_.wario_state_counter(), mem_.wario_state_cycles(),
		mem_.is_getting_off_ladder());
	animate(SCRATCH);
}

void OnLadder::update_scratching()
{
	anim(OAM1);
	if (mem_.joypad_down() || anim_ended())
		enter_holding();
}

// ---------------------------------------------------------------------------
// Fences

void OnFence::enter_climbing()
{
	mem_.wario_state() = WST_FENCE_MOVING_VERTICAL;
	zero(mem_.sfx_loop_counter(), mem_.wario_state_counter(), mem_.wario_state_cycles(), mem_.is_smash_attacking());
	stand_collision_box();
	animate(CLIMBING_LOOK, CLIMB);
}

void OnFence::update_climbing()
{
	climb_animation();
	if (all_held(PAD_B | PAD_DOWN)) {
		enter_sliding(WST_FENCE_SLIDING);
		return;
	}
	if (jumped())
		return;
	if (held(PAD_UP)) {
		look_above_head();
		if (within_reach())
			move_y(-1);
	} else if (held(PAD_DOWN)) {
		climb_down();
	} else if (held(PAD_RIGHT | PAD_LEFT)) {
		enter_crossing();
	} else {
		enter_holding();
	}
}

void OnFence::climb_down()
{
	move_y(1);
	if (centre_collision()) {
		update_pos_y();
		go(STAND);
		return;
	}
	look_at_head();
	if (!within_reach())
		go(FALL);
}

// A jumps off, held or (having jumped on with it) pressed again
bool OnFence::jumped()
{
	if (!pressed(PAD_A) && (mem_.jumping_upwards() || !held(PAD_A)))
		return false;
	go(JUMP);
	return true;
}

void OnFence::enter_holding()
{
	mem_.wario_state() = WST_FENCE_IDLING;
	zero(mem_.wario_state_counter(), mem_.wario_state_cycles(), mem_.is_smash_attacking());
	stand_collision_box();
	animate(CLIMBING_LOOK, HOLD);
}

void OnFence::update_holding()
{
	anim(OAM1);
	if (jumped())
		return;
	if (held(PAD_UP | PAD_DOWN))
		enter_climbing();
	else if (held(PAD_RIGHT | PAD_LEFT))
		enter_crossing();
}

void OnFence::enter_crossing()
{
	mem_.wario_state() = WST_FENCE_MOVING_HORIZONTAL;
	zero(mem_.sfx_loop_counter(), mem_.wario_state_counter(), mem_.wario_state_cycles(), mem_.is_smash_attacking());
	stand_collision_box();
	const bool right = held(PAD_RIGHT) || (!held(PAD_LEFT) && facing_right());
	animate(Animation(right ? CROSS_FENCE.right : CROSS_FENCE.left));
}

void OnFence::update_crossing()
{
	look_at_head();
	if (!within_reach()) {
		go(FALL);
		return;
	}
	sfx_loop(STEP_SOUND_FRAMES, SFX_CLIMB);
	anim(OAM1);
	if (jumped())
		return;
	if (held(PAD_RIGHT | PAD_LEFT)) {
		const bool right = held(PAD_RIGHT);
		mem_.direction() = right ? DIRECTION_RIGHT : DIRECTION_LEFT;
		if (!front_collision())
			move_x(right ? 1 : -1);
	} else if (held(PAD_UP | PAD_DOWN)) {
		enter_climbing();
	} else {
		enter_holding();
	}
}

void OnFence::enter_shaken_off()
{
	mem_.wario_state() = WST_FENCE_SHAKE_SLIDING;
	mem_.wario_state_counter() = 0;
	mem_.auto_move_state() = 0x03;
	animate(TURNING_LOOK, SHAKEN_OFF);
}

void OnFence::update_shaken_off()
{
	anim(OAM1);
	if (!mem_.wario_state_counter() && anim_ended()) {
		animate(FALLING_OFF);
		inc_counter();
	}
	if (!mem_.jump_vel_table())
		return;
	home::apply_jump_velocity(gb_);
	if (!airborne_collision())
		return;
	update_pos_y();
	reset_jump();
}

} // namespace wl3::level::wario
