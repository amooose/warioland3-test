// The tests' entry points into level/objects/haridama.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/haridama.cpp"
#include "hook.hpp"

using Haridama = wl3::level::Haridama;

PORT_LOCAL_EX(HaridamaFunc, Func_48f28, 0, ALL_REGISTERS) { Haridama(gb).crawl(); }
PORT_LOCAL_EX(HaridamaFunc, Func_49094, 0, ALL_REGISTERS) { Haridama(gb).floating(); }
PORT_LOCAL_EX(HaridamaFunc, Func_49184, 0, ALL_REGISTERS) { Haridama(gb).drift_right(); }
PORT_LOCAL_EX(HaridamaFunc, Func_49199, 0, ALL_REGISTERS) { Haridama(gb).wall(false); }
PORT_LOCAL_EX(HaridamaFunc, Func_491b6, 0, ALL_REGISTERS) { Haridama(gb).wall(true); }
