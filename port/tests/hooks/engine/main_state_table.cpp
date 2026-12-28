// The tests' entry points into engine/main_state_table.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/engine/main_state_table.cpp"
#include "hook.hpp"

// The game loop reads no register after it.
PORT_EX(MainStateTable, 0, ALL_REGISTERS) { wl3::engine::run_main_state(gb); }
PORT_EX(InvalidState, HOOK_MANUAL_RET, 0) { JUMP_TO(ADDR_Init); }
