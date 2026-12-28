// The tests' entry points into home/return_level.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/return_level.cpp"
#include "hook.hpp"

using namespace wl3::home;

// State handlers: they return to the game loop, which reads no register
PORT_EX(ReturnToPendingLevelState, 0, ALL_REGISTERS) { return_to_pending_level_state(gb); }
PORT_EX(ReturnToMap, 0, ALL_REGISTERS) { return_to_map(gb); }
PORT_EX(ReturnToMapFromLevel, 0, ALL_REGISTERS) { return_to_map_from_level(gb); }
PORT_EX(ReturnToLevelFromGolf, 0, ALL_REGISTERS) { return_to_level_from_golf(gb); }
