// The tests' entry points into level/objects/pneumo.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/pneumo.cpp"
#include "hook.hpp"

using Pneumo = wl3::level::Pneumo;

PORT_LOCAL_EX(PneumoFunc, Func_456fe, 0, ALL_REGISTERS) { Pneumo(gb).reset(); }
PORT_LOCAL_EX(PneumoFunc, Func_4589d, 0, ALL_REGISTERS) { Pneumo(gb).inflate(); }
PORT_LOCAL_EX(PneumoFunc, Func_4570f, 0, ALL_REGISTERS) { Pneumo(gb).hopping(); }
PORT_LOCAL_EX(PneumoFunc, Func_457bd, 0, ALL_REGISTERS) { Pneumo(gb).walking(); }
PORT_LOCAL_EX(PneumoFunc, Func_4585c, 0, ALL_REGISTERS) { Pneumo(gb).floating(); }
PORT_LOCAL_EX(PneumoFunc, Func_45893, 0, ALL_REGISTERS) { Pneumo(gb).drifting(); }
PORT_LOCAL_EX(PneumoFunc, Func_458c7, 0, ALL_REGISTERS) { Pneumo(gb).inflated(); }
PORT_LOCAL_EX(PneumoFunc, Func_45934, 0, ALL_REGISTERS) { Pneumo(gb).rising(); }
