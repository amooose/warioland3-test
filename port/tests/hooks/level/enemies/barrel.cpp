// The tests' entry points into level/enemies/barrel.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/barrel.cpp"
#include "hook.hpp"

using FloatingBarrel = wl3::level::FloatingBarrel;
using Barrel = wl3::level::Barrel;

PORT_LOCAL_EX(Barrel2Func, Func_435a6, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(Barrel2Func, Func_435c2, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_SPECIAL_3); }
PORT_LOCAL_EX(Barrel2Func, Func_435de, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(Barrel2Func, Func_435df, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_435e7, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_435f8, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(Barrel2Func, Func_435fc, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(Barrel2Func, Func_4360b, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_43624, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_4363d, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(Barrel2Func, Func_4364c, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(Barrel2Func, Func_4365c, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(Barrel2Func, Func_4366b, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(Barrel2Func, Func_4367c, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_12); }
PORT_LOCAL_EX(Barrel2Func, Func_43689, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_FULL_THROW_LEFT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_43697, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_FULL_THROW_RIGHT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_436a5, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(Barrel2Func, Func_436b3, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(Barrel2Func, Func_436c1, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(Barrel2Func, Func_436cf, 0, ALL_REGISTERS) { Barrel(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
