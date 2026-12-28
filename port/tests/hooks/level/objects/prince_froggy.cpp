// The tests' entry points into level/objects/prince_froggy.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/objects/prince_froggy.cpp"
#include "hook.hpp"

using PrinceFroggy = wl3::level::PrinceFroggy;

PORT_EX(PrinceFroggyFunc, 0, ALL_REGISTERS) { wl3::level::through_h(gb); PrinceFroggy(gb).hit(wl3::level::KNOCKED_LEFT); }
PORT_LOCAL_EX(PrinceFroggyFunc, Func_440ca, 0, ALL_REGISTERS) { wl3::level::through_h(gb); PrinceFroggy(gb).hit(wl3::level::KNOCKED_RIGHT); }
PORT_LOCAL_EX(PrinceFroggyFunc, Func_440d0, 0, ALL_REGISTERS) { wl3::level::through_h(gb); PrinceFroggy(gb).hit(wl3::level::ATTACKED_RIGHT); }
PORT_LOCAL_EX(PrinceFroggyFunc, Func_440d6, 0, ALL_REGISTERS) { wl3::level::through_h(gb); PrinceFroggy(gb).hit(wl3::level::ATTACKED_LEFT); }
PORT_LOCAL_EX(PrinceFroggyFunc, Func_441dc, 0, ALL_REGISTERS) { wl3::level::through_h(gb, wCurObjState); PrinceFroggy(gb).sit(); }
