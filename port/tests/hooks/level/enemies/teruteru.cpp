// The tests' entry points into level/enemies/teruteru.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/teruteru.cpp"
#include "hook.hpp"

using Teruteru = wl3::level::Teruteru;

PORT_LOCAL_EX(TeruteruFunc, Func_449d1, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_0E); }
PORT_LOCAL_EX(TeruteruFunc, Func_449d7, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_5B); }
PORT_LOCAL_EX(TeruteruFunc, Func_44a09, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(TeruteruFunc, Func_44a25, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(TeruteruFunc, Func_44a5d, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_SPECIAL_3); }
PORT_LOCAL_EX(TeruteruFunc, Func_44a72, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(TeruteruFunc, Func_44a97, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(TeruteruFunc, Func_44ac1, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(TeruteruFunc, Func_44b2d, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(TeruteruFunc, Func_44b61, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44b7f, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(TeruteruFunc, Func_44b8d, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44bab, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(TeruteruFunc, Func_44bb9, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(TeruteruFunc, Func_44bc0, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(TeruteruFunc, Func_44be1, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(TeruteruFunc, Func_44bf8, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c12, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c32, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c3f, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c49, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c70, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c7a, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c84, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c8e, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44caa, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44cbd, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44cd0, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(TeruteruFunc, Func_44cef, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(TeruteruFunc, Func_44cff, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(TeruteruFunc, Func_44d16, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(TeruteruFunc, Func_44d27, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_12); }
