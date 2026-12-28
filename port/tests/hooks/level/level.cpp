// The tests' entry points into level/level.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/level.cpp"
#include "hook.hpp"

using wl3::level::LevelState;

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(LevelStateTable, 0, ALL_REGISTERS) { wl3::level::run_level(gb); }
// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(CollectKeyDelay, 0, ALL_REGISTERS) { wl3::level::run_collect_key(gb); }

PORT_COVERED(_LevelStateTable);
PORT_COVERED(InitLevel);
PORT_COVERED(LoadLevelCommonGfxAndTreasures);
