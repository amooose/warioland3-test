// The tests' entry points into level/enemies/robo_mouse.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/robo_mouse.cpp"
#include "hook.hpp"

using RoboMouse = wl3::level::RoboMouse;

PORT_LOCAL_EX(RoboMouseFunc, Func_48cec, 0, ALL_REGISTERS) { RoboMouse(gb).break_blocks(RoboMouse::LEFT, 0x0e); }
PORT_LOCAL_EX(RoboMouseFunc, Func_489e8, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_ACTIVATE); }
PORT_LOCAL_EX(RoboMouseFunc, Func_489fe, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(RoboMouseFunc, Func_489ff, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_24); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a05, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_54); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a0b, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_25); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a11, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_55); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a17, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_22); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a1d, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_52); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a23, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_23); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a29, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_53); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a2f, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_26); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a35, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_56); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a3b, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_27); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a41, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_57); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48a47, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48ae9, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_3A); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48b13, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48b21, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48b2b, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48b30, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48c4d, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48c60, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48cc6, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(RoboMouseFunc, Func_48cd7, 0, ALL_REGISTERS) { RoboMouse(gb).run(OBJSTATE_SPECIAL_2); }
