// The states Wario goes to from another family of states, or that another
// part of the game puts him in.
#pragma once

#include "../../native.hpp"

namespace wl3::level::wario {

struct Transition {
	void (*enter)(GB *gb);
	uint8_t bank; // where the original's routine is, left in hCallFunc
	uint16_t addr;
};
// To a state's enter function, which was the original's routine
#define TRANSITION(enter, routine) {[](GB *gb) { enter; }, BANK_##routine, ADDR_##routine}

extern const Transition STAND;
extern const Transition CROUCH_OR_SLIDE;
extern const Transition JUMP;
extern const Transition JUMP_OUT_OF_SAND;
extern const Transition CROUCH_JUMP;
extern const Transition FALL;
extern const Transition CROUCH_FALL;
extern const Transition FALL_ROLLING;
extern const Transition CATCH_FIRE;
extern const Transition DIVE;
extern const Transition SUBMERGE;
extern const Transition SLIP_STANDING;
extern const Transition SLIP_CROUCHED;
extern const Transition SLIP_HOLDING;
extern const Transition SINK_IN_SAND;
extern const Transition CLIMB_LADDER;
extern const Transition CLIMB_FENCE;
extern const Transition FALL_ASLEEP;
extern const Transition HOLD_IDLE; // holding an object
extern const Transition HOLD_JUMP;
extern const Transition HOLD_FALL;
extern const Transition GROUND_POUND;
extern const Transition GROUND_SHAKE;
extern const Transition RECOVER_STUNG; // back to normal from a transformation, hurt
extern const Transition WALK_IF_POSSIBLE_RIGHT;
extern const Transition WALK_IF_POSSIBLE_LEFT;
extern const Transition GET_STUNG;
extern const Transition GET_STUNG_IN_WATER;
extern const Transition CATCH_FIRE_AFRESH;
extern const Transition RIDE_FAN;
extern const Transition ZOMBIE_RECOVERS;
extern const Transition SHAKEN_OFF_FENCE;
extern const Transition ANIMATE_WALKING;
extern const Transition AIR_WALK_RIGHT;
extern const Transition AIR_WALK_LEFT;

void go(GB *gb, const Transition &next);

} // namespace wl3::level::wario
