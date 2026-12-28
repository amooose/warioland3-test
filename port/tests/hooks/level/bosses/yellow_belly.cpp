// The tests' entry points into level/bosses/yellow_belly.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/bosses/yellow_belly.cpp"
#include "hook.hpp"

using wl3::level::YellowBelly;
using wl3::level::YellowBellyHelper;

PORT_LOCAL_EX(YellowBellyBodyFunc, asm_51442, 0, ALL_REGISTERS) { wl3::level::through_h(gb); YellowBelly(gb).aim(); }
PORT_LOCAL_EX(YellowBellyBodyFunc, asm_514eb, 0, ALL_REGISTERS) { YellowBelly(gb).swim_on(); }
PORT_LOCAL_EX(YellowBellyBodyFunc, asm_5179a, 0, ALL_REGISTERS) { YellowBelly(gb).hit(); }
PORT_LOCAL_EX(YellowBellyBodyFunc, asm_5154e, 0, ALL_REGISTERS) { wl3::level::through_h(gb); YellowBelly(gb).stranded_start(); }
PORT_LOCAL_EX(YellowBellyBodyFunc, asm_5168e, 0, ALL_REGISTERS) { YellowBelly(gb).swim(); }

PORT_LOCAL_EX(YellowBellyArrowFunc, Func_51b4b, 0, ALL_REGISTERS) { YellowBellyHelper(gb).arrow_actions(); }
PORT_EX(Func_51c62, 0, ALL_REGISTERS) { YellowBellyHelper(gb).platform_done(); }
