// The tests' entry points into level/objects/bubble.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/bubble.cpp"
#include "hook.hpp"

using Bubble = wl3::level::Bubble;

PORT_LOCAL_EX(BubbleFunc, Func_47c88, 0, ALL_REGISTERS) { Bubble(gb).rise(); }
