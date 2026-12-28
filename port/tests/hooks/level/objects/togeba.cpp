// The tests' entry points into level/objects/togeba.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/togeba.cpp"
#include "hook.hpp"

using Togeba = wl3::level::Togeba;

PORT_LOCAL_EX(TogebaFunc, Func_48d9b, 0, ALL_REGISTERS) { Togeba(gb).reset(); }
PORT_LOCAL_EX(TogebaFunc, Func_48e2b, 0, ALL_REGISTERS) { Togeba(gb).right_itself(); }
PORT_LOCAL_EX(TogebaFunc, Func_48e3e, 0, ALL_REGISTERS) { Togeba(gb).righting(); }
