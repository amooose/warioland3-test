// The tests' entry points into overworld/animations.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/animations.cpp"
#include "hook.hpp"

using wl3::overworld::CommonAnimations;

// Both are only farcalled, and their callers use no register after them
// (farcall's hCallFunc restores a and f; the map's code reloads the rest).
PORT_EX(UpdateCommonOWAnimations, 0, ALL_REGISTERS) { CommonAnimations(gb).update(); }
PORT_EX(_LoadCloudAndSeaGfx, 0, ALL_REGISTERS) { CommonAnimations(gb).load_gfx(); }
