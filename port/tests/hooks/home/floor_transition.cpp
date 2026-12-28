// The tests' entry points into home/floor_transition.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/floor_transition.cpp"
#include "hook.hpp"

using namespace wl3::home;

// c = the floor
PORT_EX(GetFloorForYPos, 0, ALL_REGISTERS & ~R_C) { gb->cpu.c = floor_for_y_pos(gb); }
PORT_EX(UpdateFloor, 0, ALL_REGISTERS) { update_floor(gb); }
// c = the new floor
PORT_EX(StartDownwardsFloorTransition, 0, ALL_REGISTERS) { start_floor_transition(gb, gb->cpu.c, false); }
PORT_EX(StartUpwardsFloorTransition, 0, ALL_REGISTERS) { start_floor_transition(gb, gb->cpu.c, true); }
PORT_EX(HandleDownwardsFloorTransition, 0, ALL_REGISTERS) { handle_downwards_floor_transition(gb); }
// unreferenced?
PORT_EX(Func_1180, 0, ALL_REGISTERS) { handle_floor_transition(gb); }
PORT_EX(HandleUpwardsFloorTransition, 0, ALL_REGISTERS) { handle_upwards_floor_transition(gb); }
