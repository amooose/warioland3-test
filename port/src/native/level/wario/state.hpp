// What Wario is doing: a class per family of states (walking on sand, on a
// ladder...), over the game's own state in RAM. A state is entered once
// (enter_*), then updated every frame (update_*) until it changes
// wWarioState.
//
// This is the base they share: how Wario looks, and moving from one state
// to another.
#pragma once

#include "../wario_state_base.hpp"

namespace wl3::level::wario {

// Which of Wario's graphics are loaded, and the sprites made from them
struct Look {
	uint8_t gfx_bank;
	uint16_t gfx;
	uint8_t oam_bank;
	uint16_t oam;
	uint8_t frameset_bank; // the framesets it's animated by
};

#define WARIO_LOOK(gfx, oam, framesets) {BANK_##gfx, ADDR_##gfx, BANK_##oam, ADDR_##oam, framesets}
inline constexpr Look IDLE_LOOK = WARIO_LOOK(WarioIdleGfx, OAM_14000, OAM1);
inline constexpr Look TURNING_LOOK = WARIO_LOOK(WarioIdleGfx, OAM_14a82, OAM1);
inline constexpr Look WALKING_LOOK = WARIO_LOOK(WarioWalkGfx, OAM_1426c, OAM1);
inline constexpr Look AIRBORNE_LOOK = WARIO_LOOK(WarioAirborneGfx, OAM_15955, OAM1);
inline constexpr Look DIZZY_LOOK = WARIO_LOOK(WarioDizzyGfx, OAM_17bbc, OAM1);
inline constexpr Look CLIMBING_LOOK = WARIO_LOOK(WarioLadderGfx, OAM_155cc, OAM1);
inline constexpr Look TREASURE_TURNING_LOOK = WARIO_LOOK(WarioIdleGfx, OAM_1fc31b, OAM2);
inline constexpr Look TREASURE_LOOK = WARIO_LOOK(WarioClearGfx, OAM_1fc000, OAM2);
#undef WARIO_LOOK

// An animation: its frameset facing each way
struct Animation {
	uint16_t left, right;
	constexpr Animation(uint16_t facing_left, uint16_t facing_right) : left(facing_left), right(facing_right) {}
	constexpr explicit Animation(uint16_t either) : left(either), right(either) {}
};

// The top of his collision box, 27 or 15 pixels up
inline constexpr uint8_t STANDING_TOP = static_cast<uint8_t>(-27);
inline constexpr uint8_t CROUCHING_TOP = static_cast<uint8_t>(-15);

// A routine of another part of the game that takes over from a state
struct Transition {
	uint8_t bank;
	uint16_t addr;
};

#define WARIO_TRANSITION(routine) {BANK_##routine, ADDR_##routine}
inline constexpr Transition STAND = WARIO_TRANSITION(SetState_Idling);
inline constexpr Transition CROUCH_OR_SLIDE = WARIO_TRANSITION(CrouchOrSlide);
inline constexpr Transition JUMP = WARIO_TRANSITION(StartJump_FromInput);
inline constexpr Transition JUMP_OUT_OF_SAND = WARIO_TRANSITION(StartJump_FromSand);
inline constexpr Transition CROUCH_JUMP = WARIO_TRANSITION(StartCrouchJump);
inline constexpr Transition FALL = WARIO_TRANSITION(StartFall);
inline constexpr Transition CROUCH_FALL = WARIO_TRANSITION(StartCrouchFall);
inline constexpr Transition FALL_ROLLING = WARIO_TRANSITION(Func_1e174);
inline constexpr Transition CATCH_FIRE = WARIO_TRANSITION(SetState_OnFire);
inline constexpr Transition DIVE = WARIO_TRANSITION(DiveFromSurface_SkipSplash);
inline constexpr Transition SUBMERGE = WARIO_TRANSITION(SetState_Submerged);
inline constexpr Transition SLIP_STANDING = WARIO_TRANSITION(SetState_Slipping);
inline constexpr Transition SLIP_CROUCHED = WARIO_TRANSITION(SetState_CrouchSlipping);
inline constexpr Transition SLIP_HOLDING = WARIO_TRANSITION(SetState_GrabSlipping);
inline constexpr Transition SINK_IN_SAND = WARIO_TRANSITION(SetState_SandFalling);
inline constexpr Transition CLIMB_LADDER = WARIO_TRANSITION(SetState_LadderClimbing);
inline constexpr Transition CLIMB_FENCE = WARIO_TRANSITION(SetState_FenceMovingVertical);
inline constexpr Transition FALL_ASLEEP = WARIO_TRANSITION(SetState_Sleeping);
inline constexpr Transition HOLD_IDLE = WARIO_TRANSITION(SetState_GrabIdling); // holding an object
inline constexpr Transition HOLD_JUMP = WARIO_TRANSITION(Func_1ede9);
inline constexpr Transition HOLD_FALL = WARIO_TRANSITION(Func_1edd3);
inline constexpr Transition GROUND_POUND = WARIO_TRANSITION(DoGroundPound);
inline constexpr Transition GROUND_SHAKE = WARIO_TRANSITION(DoWarioGroundShake);
// Back to normal from a transformation, hurt
inline constexpr Transition RECOVER_STUNG = WARIO_TRANSITION(Func_206eb);
inline constexpr Transition WALK_IF_POSSIBLE_RIGHT = WARIO_TRANSITION(WalkIfPossible_Right);
inline constexpr Transition WALK_IF_POSSIBLE_LEFT = WARIO_TRANSITION(WalkIfPossible_Left);
#undef WARIO_TRANSITION

class WarioState : protected WarioStateBase {
protected:
	WarioState(GB *gb, uint8_t code_bank) : WarioStateBase(gb, code_bank) {}

	bool pressed(uint8_t buttons) const { return mem_.joypad_pressed() & buttons; }
	bool held(uint8_t buttons) const { return mem_.joypad_down() & buttons; }
	bool all_held(uint8_t buttons) const { return (mem_.joypad_down() & buttons) == buttons; }

	// The d-pad, against the way he faces
	bool held_ahead() const { return held(facing_right() ? PAD_RIGHT : PAD_LEFT); }
	bool held_back() const { return held(facing_right() ? PAD_LEFT : PAD_RIGHT); }

	void go(Transition next) { routines_.farcall(next.bank, next.addr); }

	// Starts an animation, in the look Wario already has or a new one
	void animate(Animation animation, uint8_t frameset_bank = OAM1)
	{
		reset_anim();
		change_animation(animation);
		anim(frameset_bank);
	}
	void animate(const Look &look, Animation animation)
	{
		load_gfx(look.gfx_bank, look.gfx);
		set_oam(look.oam_bank, look.oam);
		animate(animation, look.frameset_bank);
	}

	// Other graphics and sprites from the same bank
	void change_look(const Look &look)
	{
		load_gfx(look.gfx_bank, look.gfx);
		mem_.wario_oam_ptr() = look.oam;
	}
	// Another animation, on from the frame it's at
	void change_animation(Animation animation) { set_frameset(facing_right() ? animation.right : animation.left); }

	// What's at a point of his body: sets the flags for the blocks there
	// (ladders, fences, sand, room transitions)
	void look_at_feet() { collision(BANK_Func_19b12, ADDR_Func_19b12, check_func_19b12); }
	void look_at_ankles() { collision(BANK_Func_19b25, ADDR_Func_19b25, check_func_19b25); } // 4 pixels up
	void look_at_middle() { collision(BANK_Func_19acd, ADDR_Func_19acd, check_func_19acd); } // 12 up
	void look_at_head() { collision(BANK_Func_19afb, ADDR_Func_19afb, check_func_19afb); } // 24 up
	void look_above_head() { collision(BANK_Func_19ae4, ADDR_Func_19ae4, check_func_19ae4); } // 26 up

	// hPos, kept over a collision check
	void back_up_pos()
	{
		mem_.y_pos_hi_backup() = mem_.pos_y().hi();
		mem_.y_pos_lo_backup() = mem_.pos_y().lo();
		mem_.x_pos_hi_backup() = mem_.pos_x().hi();
		mem_.x_pos_lo_backup() = mem_.pos_x().lo();
	}
	void restore_pos()
	{
		mem_.pos_y().hi() = mem_.y_pos_hi_backup();
		mem_.pos_y().lo() = mem_.y_pos_lo_backup();
		mem_.pos_x().hi() = mem_.x_pos_hi_backup();
		mem_.pos_x().lo() = mem_.x_pos_lo_backup();
	}

	void reset_state_counters()
	{
		mem_.wario_state_counter() = 0;
		mem_.wario_state_cycles() = 0;
	}
	// The counters as one: how often the first has run over
	uint8_t inc_long_counter()
	{
		if (inc_counter() == 0)
			mem_.wario_state_cycles() = mem_.wario_state_cycles() + 1;
		return mem_.wario_state_cycles();
	}
	void reset_jump()
	{
		mem_.jump_vel_table() = 0;
		mem_.jump_vel_index() = 0;
	}

	void set_collision_top(uint8_t top) { mem_.collision_box_top() = top; }
	// Drops whatever he was doing
	void stop_moves()
	{
		clear({wGrabState, wAttackCounter, wIsCrouching, wIsRolling, wIsSmashAttacking});
		reset_state_counters();
	}
	void stand_collision_box() { collision_box(-1, -27, -9, 9); }
	void crouch_collision_box() { collision_box(-1, -15, -9, 9); }

	// -- In the air ---------------------------------------------------------

	bool rising() const { return mem_.jump_vel_index() < FALLING_JUMP_VEL_INDEX; }
	void start_falling(uint8_t velocities)
	{
		mem_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
		mem_.jump_vel_table() = velocities;
	}
	bool hit_ceiling(uint8_t state) { return up_collision() && still_in(state); }

	// Falling: true when he reaches the ground (still in this state)
	bool landed()
	{
		if (!airborne_collision()) {
			down_floor_transition();
			return false;
		}
		home::trigger_floor_transition(gb_);
		return true;
	}
	bool landed(uint8_t state)
	{
		if (!airborne_collision()) {
			if (still_in(state))
				down_floor_transition();
			return false;
		}
		home::trigger_floor_transition(gb_);
		return still_in(state);
	}

	// By his landing; silent if it's a floor transition's
	void shake_ground(uint16_t sfx)
	{
		if (!mem_.ground_shake_counter()) {
			mem_.ground_shake_counter() = 32;
			mem_.is_wario_ground_shaking() = TRUE;
		}
		if (!mem_.floor_transition_dir())
			play_sfx(sfx);
	}

	// -- Sideways -----------------------------------------------------------

	// On by his speed, the way the d-pad says or the way he faces. (Called
	// from another bank, the original's farcall leaves hCallFuncBank.)
	void steer()
	{
		if (code_bank_ != BANK_Func_2b17a)
			routines_.farcall(BANK_Func_2b17a, ADDR_Func_2b17a);
		else if (held(PAD_RIGHT | PAD_LEFT))
			walk(held(PAD_RIGHT));
	}
	void coast()
	{
		if (code_bank_ != BANK_HandleWalk)
			routines_.farcall(BANK_HandleWalk, ADDR_HandleWalk);
		else
			walk(facing_right());
	}

	// Towards a way of the d-pad
	bool blocked(uint8_t way)
	{
		switch (way) {
		case PAD_UP: return up_collision();
		case PAD_DOWN: return centre_collision();
		default: return side_collision(way == PAD_RIGHT);
		}
	}
	void move(uint8_t way, int distance)
	{
		switch (way) {
		case PAD_RIGHT: move_x(distance); break;
		case PAD_LEFT: move_x(-distance); break;
		case PAD_UP: move_y(-distance); break;
		case PAD_DOWN: move_y(distance); break;
		}
	}

	bool against_wall() { return front_collision() & 0x0f; }
	// On a slope down the other way
	bool facing_uphill() const
	{
		const uint8_t slope = mem_.wario_slope_interaction();
		return slope && static_cast<uint8_t>((slope & 0x0f) - 1) != mem_.direction();
	}

	// ------------------------------------------------------------------------

	// The first animation of a state with a second one to follow it
	bool first_animation_ended() const { return !mem_.wario_state_counter() && anim_ended(); }

	void particle_near(uint8_t id, int dx, int dy)
	{
		mem_.pos_x() = static_cast<uint16_t>(mem_.wario_x() + dx);
		mem_.pos_y() = static_cast<uint16_t>(mem_.wario_y() + dy);
		particle(id);
	}
	// At the top of the block he's in: the water's surface
	void particle_on_surface(uint8_t id)
	{
		get_pos();
		mem_.pos_y().lo() = mem_.pos_y().lo() & 0xf0;
		particle(id);
	}

	// The walking animation (Func_1e6ea)
	void animate_walking() { routines_.farcall(BANK_Func_1e6ea, ADDR_Func_1e6ea); }

private:
	void walk(bool right)
	{
		if (right)
			routines_.farcall(BANK_WalkRight, ADDR_WalkRight);
		else
			routines_.farcall(BANK_WalkLeft, ADDR_WalkLeft);
	}
};

} // namespace wl3::level::wario
