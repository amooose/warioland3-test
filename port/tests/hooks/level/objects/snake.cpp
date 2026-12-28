// The tests' entry points into level/objects/snake.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/objects/snake.cpp"
#include "hook.hpp"

using Snake = wl3::level::Snake;

PORT_LOCAL_EX(SnakeFunc, Func_49943, 0, ALL_REGISTERS) { Snake(gb).waiting(); }
PORT_LOCAL_EX(SnakeFunc, Func_49957, 0, ALL_REGISTERS) { Snake(gb).rising(); }
PORT_LOCAL_EX(SnakeFunc, Func_49984, 0, ALL_REGISTERS) { Snake(gb).looking(); }
PORT_LOCAL_EX(SnakeFunc, Func_499b8, 0, ALL_REGISTERS) { Snake(gb).opening(); }
PORT_LOCAL_EX(SnakeFunc, Func_499f8, 0, ALL_REGISTERS) { Snake(gb).breathing(); }
PORT_LOCAL_EX(SnakeFunc, Func_49a57, 0, ALL_REGISTERS) { Snake(gb).closing(); }
PORT_LOCAL_EX(SnakeFunc, Func_49a7c, 0, ALL_REGISTERS) { Snake(gb).closed(); }
PORT_LOCAL_EX(SnakeFunc, Func_49a85, 0, ALL_REGISTERS) { wl3::level::through_h(gb, wCurObjVar1); Snake(gb).set_sinking(); }
PORT_LOCAL_EX(SnakeFunc, Func_49aa1, 0, ALL_REGISTERS) { Snake(gb).sinking(); }
PORT_LOCAL_EX(SnakeFunc, Func_49af0, 0, ALL_REGISTERS) { Snake(gb).face_wario(); }
PORT_LOCAL_EX(SnakeFunc, Func_49b76, 0, ALL_REGISTERS) { Snake(gb).check_on_screen(); }
