// The tests' entry points into level/objects/webber.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/webber.cpp"
#include "hook.hpp"

using Webber = wl3::level::Webber;

PORT_LOCAL_EX(WebberFunc, MoveBackToStartPosition, 0, ALL_REGISTERS) { Webber(gb).returning(); }
PORT_LOCAL_EX(WebberFunc, Shake, 0, ALL_REGISTERS) { Webber(gb).shaking(); }
PORT_LOCAL_EX(WebberFunc, Idle, 0, ALL_REGISTERS) { Webber(gb).idle(); }
PORT_LOCAL_EX(WebberFunc, SteppedOn, 0, ALL_REGISTERS) { Webber(gb).stepped_on(); }
PORT_LOCAL_EX(WebberFunc, SmashAttacked, 0, ALL_REGISTERS) { Webber(gb).smashed(); }
PORT_LOCAL_EX(WebberFunc, FireProjectile, 0, ALL_REGISTERS) { Webber(gb).firing(); }
PORT_LOCAL_EX(WebberFunc, Climb, 0, ALL_REGISTERS) { Webber(gb).climbing(); }
PORT_LOCAL_EX(WebberFunc, SpecialIdle, 0, ALL_REGISTERS) { Webber(gb).resting(); }
