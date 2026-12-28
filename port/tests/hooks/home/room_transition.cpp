// The tests' entry points into home/room_transition.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/room_transition.cpp"
#include "hook.hpp"

PORT_EX(TriggerRoomTransition, 0, ALL_REGISTERS) { wl3::home::trigger_room_transition(gb); }
