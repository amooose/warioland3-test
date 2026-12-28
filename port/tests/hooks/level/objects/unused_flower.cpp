// The tests' entry points into level/objects/unused_flower.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/objects/unused_flower.cpp"
#include "hook.hpp"

using UnusedFlower = wl3::level::UnusedFlower;

PORT_EX(UnusedFlowerProjectileCommonFunc, 0, ALL_REGISTERS) { wl3::level::through_h(gb); UnusedFlower(gb).projectile(); }
