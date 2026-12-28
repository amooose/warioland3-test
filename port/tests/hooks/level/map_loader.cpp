// The tests' entry points into level/map_loader.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/map_loader.cpp"
#include "hook.hpp"

using wl3::level::MapLoader;

PORT_EX(InvalidLevelData, HOOK_MANUAL_RET, ALL_REGISTERS) { gb->cpu.pc = ADDR_Init; }
// No caller reads a register these leave
PORT_EX(LoadLevelBlockMapAndObjects, 0, ALL_REGISTERS) { MapLoader(gb).load(); }
PORT_EX(DecompressLevelBlockMap, 0, ALL_REGISTERS) { MapLoader(gb).load_block_map(); }
PORT_EX(DecompressLevelObjectMap, 0, ALL_REGISTERS) { MapLoader(gb).load_object_map(); }
PORT_EX(ReloadLevelObjects, 0, ALL_REGISTERS) { MapLoader(gb).restore_objects(); }
