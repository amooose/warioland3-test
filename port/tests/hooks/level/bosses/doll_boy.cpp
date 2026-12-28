// The tests' entry points into level/bosses/doll_boy.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/bosses/doll_boy.cpp"
#include "hook.hpp"

using wl3::level::DollBoy;
using wl3::level::DollBoyHelper;

PORT_EX(UpdateDollBoyRemainingParts, 0, ALL_REGISTERS) { DollBoy(gb).update_remaining_parts(); }
PORT_EX(DollBoyGroundShake, 0, ALL_REGISTERS) { DollBoy(gb).ground_shake(); }

PORT_EX(DollBoyBarrelFunc, 0, ALL_REGISTERS) { DollBoyHelper(gb).barrel(gb->cpu.a); }
