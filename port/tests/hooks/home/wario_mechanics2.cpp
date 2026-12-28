// The tests' entry points into home/wario_mechanics2.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/wario_mechanics2.cpp"
#include "hook.hpp"

PORT_EX(IsOnSlipperyGround, 0, ALL_REGISTERS) { wl3::home::is_on_slippery_ground(gb); }
PORT_EX(ReleaseOwl, 0, ALL_REGISTERS) { wl3::home::release_owl(gb); }
