// The tests' entry points into level/update_level.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/update_level.cpp"
#include "hook.hpp"

using wl3::level::LevelFrame;

// No caller reads a register these leave
PORT_EX(UpdateLevel, 0, ALL_REGISTERS) { LevelFrame(gb).update(); }
PORT_EX(ProcessMultiBlock, 0, ALL_REGISTERS) { LevelFrame(gb).change_blocks(gb->cpu.b); }
