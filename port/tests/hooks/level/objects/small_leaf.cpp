// The tests' entry points into level/objects/small_leaf.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/objects/small_leaf.cpp"
#include "hook.hpp"

using SmallLeaf = wl3::level::SmallLeaf;

PORT_LOCAL_EX(SmallLeafFunc, Init, 0, ALL_REGISTERS) { wl3::level::through_h(gb); SmallLeaf(gb).reset(); }
