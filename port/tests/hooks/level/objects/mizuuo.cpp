// The tests' entry points into level/objects/mizuuo.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/objects/mizuuo.cpp"
#include "hook.hpp"

using Mizuuo = wl3::level::Mizuuo;

PORT_EX(MizzouProjectileFunc, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Mizuuo(gb).spit(); }
