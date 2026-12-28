// The tests' entry points into level/bosses/wormwould.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/bosses/wormwould.cpp"
#include "hook.hpp"

using wl3::level::Wormwould;
using wl3::level::WormwouldHelper;


PORT_EX(RollingRockFunc, 0, ALL_REGISTERS) { wl3::level::through_h(gb); WormwouldHelper(gb).rock(); }
