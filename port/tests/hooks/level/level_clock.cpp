// The tests' entry points into level/level_clock.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/level_clock.cpp"
#include "hook.hpp"

// No caller reads a register it leaves
PORT_EX(TickLevelTime, 0, ALL_REGISTERS) { wl3::level::tick_level_time(gb); }
