// The tests' entry points into level/object_map.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/object_map.cpp"
#include "hook.hpp"

using wl3::level::ObjectMap;

// No caller reads a register these leave. (SpawnRowEdgeObjects goes down a
// column of blocks, for a scroll along a row, and SpawnColEdgeObjects
// across.)
PORT_EX(SpawnRowEdgeObjects, 0, ALL_REGISTERS) { ObjectMap(gb).spawn_column(); }
PORT_EX(SpawnColEdgeObjects, 0, ALL_REGISTERS) { ObjectMap(gb).spawn_row(); }
PORT_EX(Func_896f, 0, ALL_REGISTERS) { ObjectMap(gb).spawn_in_view(); }
PORT_EX(DespawnObject, 0, ALL_REGISTERS) { ObjectMap(gb).despawn(static_cast<uint16_t>(REG_HL(gb) - OBJ_UNK_02)); }
PORT_EX(Func_ba42, 0, ALL_REGISTERS) { ObjectMap(gb).set(static_cast<uint16_t>(REG_HL(gb) - OBJ_UNK_02), gb->cpu.e); }
PORT_EX(Func_bb2d, 0, ALL_REGISTERS) { ObjectMap(gb).clear(static_cast<uint16_t>(REG_HL(gb) - OBJ_UNK_02)); }
