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
inline constexpr Transition HOLD_IDLE = WARIO_TRANSITION(SetState_GrabIdling); // holding an object
inline constexpr Transition HOLD_JUMP = WARIO_TRANSITION(Func_1ede9);
inline constexpr Transition HOLD_FALL = WARIO_TRANSITION(Func_1edd3);
inline constexpr Transition GROUND_POUND = WARIO_TRANSITION(DoGroundPound);
inline constexpr Transition GROUND_SHAKE = WARIO_TRANSITION(DoWarioGroundShake);
#undef WARIO_TRANSITION

class WarioState : protected WarioStateBase {
protected:
	WarioState(GB *gb, uint8_t code_bank) : WarioStateBase(gb, code_bank) {}

	bool pressed(uint8_t buttons) const { return mem_.joypad_pressed() & buttons; }
	bool held(uint8_t buttons) const { return mem_.joypad_down() & buttons; }
	bool all_held(uint8_t buttons) const { return (mem_.joypad_down() & buttons) == buttons; }

	void go(Transition next) { routines_.farcall(next.bank, next.addr); }

	// Starts an animation, in the look Wario already has or a new one
	void animate(Animation animation, uint8_t frameset_bank = OAM1)
	{
		reset_anim();
		set_frameset(facing_right() ? animation.right : animation.left);
		anim(frameset_bank);
	}
	void animate(const Look &look, Animation animation)
	{
		load_gfx(look.gfx_bank, look.gfx);
		set_oam(look.oam_bank, look.oam);
		animate(animation, look.frameset_bank);
	}

	// What's at a point of his body: sets the flags for the blocks there
	// (ladders, fences, sand, room transitions)
	void look_at_feet() { collision(BANK_Func_19b12, ADDR_Func_19b12, check_func_19b12); }
	void look_at_ankles() { collision(BANK_Func_19b25, ADDR_Func_19b25, check_func_19b25); } // 4 pixels up
	void look_at_head() { collision(BANK_Func_19afb, ADDR_Func_19afb, check_func_19afb); } // 24 up
	void look_above_head() { collision(BANK_Func_19ae4, ADDR_Func_19ae4, check_func_19ae4); } // 26 up

	void reset_state_counters()
	{
		mem_.wario_state_counter() = 0;
		mem_.wario_state_cycles() = 0;
	}
	void reset_jump()
	{
		mem_.jump_vel_table() = 0;
		mem_.jump_vel_index() = 0;
	}

	void stand_collision_box() { collision_box(-1, -27, -9, 9); }

	// The walking animation (Func_1e6ea)
	void animate_walking() { routines_.farcall(BANK_Func_1e6ea, ADDR_Func_1e6ea); }
};

} // namespace wl3::level::wario
