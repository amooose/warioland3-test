// The tests' entry points into level/bosses/muddee.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/bosses/muddee.cpp"
#include "hook.hpp"

using wl3::level::Muddee;
using wl3::level::Turtle;

PORT_LOCAL_EX(MuddeeFunc, Func_55861, 0, ALL_REGISTERS) { Muddee(gb).swim_up(); }
PORT_LOCAL_EX(MuddeeFunc, Func_558d0, 0, ALL_REGISTERS) { Muddee(gb).swim_down(); }
PORT_LOCAL_EX(MuddeeFunc, Func_55942, 0, ALL_REGISTERS) { Muddee(gb).swim_side(false); }
PORT_LOCAL_EX(MuddeeFunc, Func_5599c, 0, ALL_REGISTERS) { Muddee(gb).swim_side(true); }
PORT_LOCAL_EX(MuddeeFunc, Func_559f6, 0, ALL_REGISTERS) { Muddee(gb).stop(); }
PORT_LOCAL_EX(MuddeeFunc, Func_55a0b, 0, ALL_REGISTERS) { Muddee(gb).sink(); }
PORT_LOCAL_EX(MuddeeFunc, Func_55a2b, 0, ALL_REGISTERS) { Muddee(gb).follow(); }
PORT_LOCAL_EX(MuddeeFunc, Func_55a82, 0, ALL_REGISTERS) { Muddee(gb).charge_start(); }
PORT_LOCAL_EX(MuddeeFunc, Func_55ad9, 0, ALL_REGISTERS) { Muddee(gb).charging(); }
PORT_LOCAL_EX(MuddeeFunc, Func_55bd8, 0, ALL_REGISTERS) { Muddee(gb).sfx_0c1(); }
PORT_LOCAL_EX(MuddeeFunc, Func_55be7, 0, ALL_REGISTERS) { Muddee(gb).swim_sfx(); }
PORT_LOCAL_EX(MuddeeFunc, Func_55c11, 0, ALL_REGISTERS) { Muddee(gb).set_frameset_raw(REG_DE(gb), gb->cpu.c, gb->cpu.b); }
PORT_LOCAL_EX(MuddeeFunc, Func_55c2b, 0, ALL_REGISTERS) { Muddee(gb).level_with_wario(); }
PORT_LOCAL_EX(MuddeeFunc, Func_55c3a, 0, ALL_REGISTERS) { Muddee(gb).flicker(); }

PORT_EX(Func_55e33, 0, ALL_REGISTERS) { Turtle(gb).paddle_sfx(); }
