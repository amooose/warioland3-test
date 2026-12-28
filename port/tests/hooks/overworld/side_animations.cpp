// The tests' entry points into overworld/side_animations.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/side_animations.cpp"
#include "hook.hpp"

using wl3::overworld::SideAnimations;

// Farcalled by the map's walking and scenes (C++), which read no registers
// after.
PORT_EX(UpdateMapSideOWAnimations, 0, ALL_REGISTERS) { SideAnimations(gb).update(); }
PORT_EX(Func_b542e, 0, ALL_REGISTERS) { SideAnimations(gb).fall_leaves(); }

// Only UpdateMapSideOWAnimations runs these.
PORT_COVERED(Func_b7984);
PORT_COVERED(Func_b7a6d);
PORT_COVERED(Func_b7ab7);
PORT_COVERED(Func_b7ac0);
PORT_COVERED(Func_b7afb);
PORT_COVERED(Func_b7b26);
PORT_COVERED(Func_b7b4e);
PORT_COVERED(Func_b7b61);
PORT_COVERED(Func_b7ba9);
PORT_COVERED(Func_b7bc9);
PORT_COVERED(Func_b7be9);
PORT_COVERED(Func_b7c05);
PORT_COVERED(Func_b7c18);
PORT_COVERED(Func_b7c5c);
PORT_COVERED(Func_b7c84);
PORT_COVERED(Func_b7c97);
PORT_COVERED(Func_b7ca5);
PORT_COVERED(Func_b7cb3);
PORT_COVERED(Func_b791d);
PORT_COVERED(UpdateOWTornado);
