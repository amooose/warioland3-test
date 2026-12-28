// The tests' entry points into level/objects/zombie.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/objects/zombie.cpp"
#include "hook.hpp"

using Zombie = wl3::level::Zombie;

PORT_LOCAL_EX(ZombieFunc, asm_45c83, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Zombie(gb).knocked(); }
PORT_LOCAL_EX(ZombieFunc, Func_45ce2, 0, ALL_REGISTERS) { Zombie(gb).walking(); }
PORT_LOCAL_EX(ZombieFunc, Func_45ddc, 0, ALL_REGISTERS) { Zombie(gb).turning(); }
PORT_LOCAL_EX(ZombieFunc, ThrowHead, 0, ALL_REGISTERS) { Zombie(gb).throwing(); }
PORT_EX(ZombieHeadFunc, 0, ALL_REGISTERS) { Zombie(gb).head_fly(REG_BC(gb)); }
