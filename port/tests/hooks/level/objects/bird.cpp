// The tests' entry points into level/objects/bird.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/objects/bird.cpp"
#include "hook.hpp"

using Bird = wl3::level::Bird;

PORT_LOCAL_EX(BirdFunc, Func_432c2, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Bird(gb).perched(); }
PORT_LOCAL_EX(BirdFunc, Func_43342, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Bird(gb).swoop(); }
