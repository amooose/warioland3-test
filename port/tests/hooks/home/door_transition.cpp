// The tests' entry points into home/door_transition.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/door_transition.cpp"
#include "hook.hpp"

using wl3::home::DoorTransition;

PORT_EX(VBlank_DoorTransition, 0, ALL_REGISTERS) { DoorTransition(gb).set_vblank(); }
PORT_EX(DoorTransition, 0, ALL_REGISTERS) { wl3::home::update_door_transition(gb); }
PORT_LOCAL_EX(VBlank_DoorTransition, DoTransitionEffect, 0, ALL_REGISTERS) { DoorTransition(gb).effect(); }
