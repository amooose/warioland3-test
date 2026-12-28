// The tests' entry points into home/level_vblank.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/level_vblank.cpp"
#include "hook.hpp"

using wl3::home::LevelVBlank;

// The original reaches these within its V-Blank function, whose caller keeps
// the registers
PORT_EX(LevelVBlankFunc, 0, ALL_REGISTERS) { LevelVBlank(gb).run(); }
PORT_EX(ProcessLevelTileQueue_VRAM1, 0, ALL_REGISTERS) { LevelVBlank(gb).draw_queued_attributes(); }
PORT_EX(ClearLevelTileQueue, 0, ALL_REGISTERS) { LevelVBlank(gb).clear_queue(); }
