// The tests' entry points into overworld/path_preview.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/path_preview.cpp"
#include "hook.hpp"

using wl3::overworld::PathPreview;

// Func_80ff7 (map_walk.cpp) calls it and reloads what it uses after.
PORT_EX(Func_81477, 0, ALL_REGISTERS) { PathPreview(gb).update(); }

// The unreferenced Func_8143d also runs these two, through a jumptable, and
// reloads every register after them.
PORT_EX(Func_814ec, 0, ALL_REGISTERS) { PathPreview(gb).start_arrows(); }
PORT_EX(Func_8150c, 0, ALL_REGISTERS) { PathPreview(gb).move_arrows(); }

PORT_COVERED(Func_814b2);
PORT_COVERED(Func_814bd);
PORT_COVERED(Func_814c4);
PORT_COVERED(Func_81714);
