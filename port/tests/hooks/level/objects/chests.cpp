// The tests' entry points into level/objects/chests.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/chests.cpp"
#include "hook.hpp"

using Chest = wl3::level::Chest;

PORT_EX(DeinitChest, 0, ALL_REGISTERS) { wl3::Memory mem(gb); mem.cur_obj_flags() = 0; }
PORT_EX(ChestFunc, 0, ALL_REGISTERS) { Chest(gb).init(); }
PORT_EX(TreasureFunc, 0, ALL_REGISTERS) { Chest(gb).treasure(REG_DE(gb)); }
