// The tests' entry points into overworld/golf_building.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/golf_building.cpp"
#include "hook.hpp"

using wl3::overworld::GolfBuilding;

// Farcalled by the map's sub-state table (C++).
PORT_EX(_GolfBuilding, 0, ALL_REGISTERS) { GolfBuilding(gb).init(); }
PORT_EX(Func_adbfe, 0, ALL_REGISTERS) { GolfBuilding(gb).update(); }
