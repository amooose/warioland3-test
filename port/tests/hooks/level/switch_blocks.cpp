// The tests' entry points into level/switch_blocks.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/switch_blocks.cpp"
#include "hook.hpp"

// No caller reads a register it leaves
PORT_EX(UpdateSwitchableBlocks, 0, ALL_REGISTERS) { wl3::level::SwitchBlocks(gb).update(); }
