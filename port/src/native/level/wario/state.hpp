// What Wario is doing: a class per family of states (walking on sand, on a
// ladder...), over the game's own state in RAM. A state is entered once
// (enter_*), then updated every frame (update_*) until it changes
// wWarioState.
//
// This is the base they share: how Wario looks, and moving from one state
// to another.
#pragma once

#include "moves.hpp"
#include "transitions.hpp"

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

class WarioState : protected WarioMoves {
protected:
	WarioState(GB *gb, uint8_t code_bank) : WarioMoves(gb, code_bank) {}

	bool pressed(uint8_t buttons) const { return mem_.joypad_pressed() & buttons; }
	bool held(uint8_t buttons) const { return mem_.joypad_down() & buttons; }
	bool all_held(uint8_t buttons) const { return (mem_.joypad_down() & buttons) == buttons; }

	// The d-pad, against the way he faces
	bool held_ahead() const { return held(facing_right() ? PAD_RIGHT : PAD_LEFT); }
	bool held_back() const { return held(facing_right() ? PAD_LEFT : PAD_RIGHT); }

	void go(const Transition &next) { wario::go(gb_, next); }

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
	void look_at_feet() { collision(BANK_Func_19b12, ADDR_Func_19b12, check_body<0>); }
	void look_at_ankles() { collision(BANK_Func_19b25, ADDR_Func_19b25, check_body<4>); } // 4 pixels up
	void look_at_middle() { collision(BANK_Func_19acd, ADDR_Func_19acd, check_body<12>); } // 12 up
	void look_at_head() { collision(BANK_Func_19afb, ADDR_Func_19afb, check_body<24>); } // 24 up
	void look_above_head() { collision(BANK_Func_19ae4, ADDR_Func_19ae4, check_body<26>); } // 26 up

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
		zero(mem_.grab_state(), mem_.attack_counter(), mem_.is_crouching(), mem_.is_rolling(), mem_.is_smash_attacking());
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
		from_bank(BANK_Func_2b17a, ADDR_Func_2b17a, [&] {
			if (held(PAD_RIGHT | PAD_LEFT))
				walk(held(PAD_RIGHT));
		});
	}
	void coast()
	{
		from_bank(BANK_HandleWalk, ADDR_HandleWalk, [&] { walk(facing_right()); });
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
	void animate_walking() { go(ANIMATE_WALKING); }

private:
	template <class F>
	void from_bank(uint8_t bank, uint16_t addr, F fn)
	{
		if (code_bank_ == bank)
			fn();
		else
			routines_.in_bank(bank, addr, fn);
	}
	void walk(bool right) { go(right ? AIR_WALK_RIGHT : AIR_WALK_LEFT); }
};

} // namespace wl3::level::wario
