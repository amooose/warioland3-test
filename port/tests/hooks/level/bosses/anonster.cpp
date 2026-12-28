// The tests' entry points into level/bosses/anonster.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/bosses/anonster.cpp"
#include "hook.hpp"

using wl3::level::Anonster;
using wl3::level::AnonsterHelper;

PORT_EX(UpdateAnonsterPal, 0, ALL_REGISTERS) { Anonster(gb).update_pal(); }

PORT_EX(AnonsteWaveFunc, 0, ALL_REGISTERS) { AnonsterHelper(gb).wave(); }

PORT_LOCAL_EX(AnonsterSilkFunc, Func_50898, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(AnonsterSilkFunc, destroy, 0, ALL_REGISTERS) { AnonsterHelper(gb).destroy(); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50995, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_5099d, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_509ab, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_509bb, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_509dd, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_509ef, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a01, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a0b, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a1e, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a31, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a44, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a4e, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a5e, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a68, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a79, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_12); }
