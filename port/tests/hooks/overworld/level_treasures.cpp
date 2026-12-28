// The tests' entry points into overworld/level_treasures.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/level_treasures.cpp"
#include "hook.hpp"

using wl3::overworld::LevelTreasures;

PORT_EX(ClearTreasureData, 0, ALL_REGISTERS) { LevelTreasures(gb).clear(); }
PORT_EX(LoadLevelTreasures, 0, ALL_REGISTERS) { LevelTreasures(gb).load_ids(); }
PORT_EX(LoadTreasurePals, 0, ALL_REGISTERS) { LevelTreasures(gb).load_pals(); }
PORT_EX(LoadTreasureTiles, 0, ALL_REGISTERS) { LevelTreasures(gb).load_tiles(); }
PORT_EX(FillBottomBarTreasureIDs, 0, ALL_REGISTERS) { LevelTreasures(gb).copy_ids_to_bottom_bar(); }
PORT_EX(Func_9aaf4, 0, ALL_REGISTERS) { LevelTreasures(gb).show_musical_coins(); }
PORT_EX(WriteUncollectedBottomBarTreasureIDs, 0, ALL_REGISTERS) { LevelTreasures(gb).hide_uncollected(); }
PORT_EX(LoadLevelTreasureData, 0, ALL_REGISTERS) { LevelTreasures(gb).load_for_level(); }
PORT_EX(Func_9ab1c, 0, ALL_REGISTERS) { LevelTreasures(gb).look_up_collected(); }
PORT_EX(GetLevelTimeAttackScore, 0, ALL_REGISTERS) { LevelTreasures(gb).load_time_attack_score(); }
PORT_EX(Func_9aab5, 0, ALL_REGISTERS) { LevelTreasures(gb).load_for_bottom_bar(); }
PORT_EX(GetOWLevelCollectedTreasures, 0, ALL_REGISTERS) { LevelTreasures(gb).load_flags(); }
