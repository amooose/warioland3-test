// The tests' entry points into level/objects/small.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/small.cpp"
#include "hook.hpp"

using Small = wl3::level::Small;

PORT_EX(WallCrackFunc, 0, ALL_REGISTERS) { Small(gb).wall_crack(REG_DE(gb)); }
PORT_EX(ClearGateFunc, 0, ALL_REGISTERS) { Small(gb).clear_gate(REG_DE(gb)); }
