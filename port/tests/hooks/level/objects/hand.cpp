// The tests' entry points into level/objects/hand.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/objects/hand.cpp"
#include "hook.hpp"

using Hand = wl3::level::Hand;

PORT_LOCAL_EX(HandFunc, ApplyOffsetToWario, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Hand(gb).apply_offset(gb->cpu.b); }
PORT_LOCAL_EX(HandFunc, Func_477b2, 0, ALL_REGISTERS) { Hand(gb).step(0); }
PORT_LOCAL_EX(HandFunc, Func_477de, 0, ALL_REGISTERS) { Hand(gb).step(1); }
PORT_LOCAL_EX(HandFunc, Func_477f3, 0, ALL_REGISTERS) { Hand(gb).step(2); }
PORT_LOCAL_EX(HandFunc, Func_4780e, 0, ALL_REGISTERS) { Hand(gb).step(3); }
PORT_LOCAL_EX(HandFunc, Func_47825, 0, ALL_REGISTERS) { Hand(gb).step(4); }
PORT_LOCAL_EX(HandFunc, Func_4783c, 0, ALL_REGISTERS) { Hand(gb).step(5); }
PORT_LOCAL_EX(HandFunc, Func_47853, 0, ALL_REGISTERS) { Hand(gb).step(6); }
PORT_LOCAL_EX(HandFunc, Func_4786a, 0, ALL_REGISTERS) { Hand(gb).step(7); }
PORT_LOCAL_EX(HandFunc, Func_47881, 0, ALL_REGISTERS) { Hand(gb).step(8); }
PORT_LOCAL_EX(HandFunc, Func_47896, 0, ALL_REGISTERS) { Hand(gb).step(9); }
PORT_LOCAL_EX(HandFunc, Func_478e1, 0, ALL_REGISTERS) { Hand(gb).step(10); }
PORT_LOCAL_EX(HandFunc, Func_47903, 0, ALL_REGISTERS) { Hand(gb).step(11); }
PORT_LOCAL_EX(HandFunc, Func_47925, 0, ALL_REGISTERS) { Hand(gb).step(12); }
PORT_LOCAL_EX(HandFunc, Func_47947, 0, ALL_REGISTERS) { Hand(gb).step(13); }
PORT_LOCAL_EX(HandFunc, Func_47966, 0, ALL_REGISTERS) { Hand(gb).step(14); }
PORT_LOCAL_EX(HandFunc, Invisible, 0, ALL_REGISTERS) { Hand(gb).step(15); }
