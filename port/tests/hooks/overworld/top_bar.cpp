// The tests' entry points into overworld/top_bar.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/top_bar.cpp"
#include "hook.hpp"

using wl3::overworld::TopBar;

// Func_80e89 calls it, and reloads every register it uses after it (a from
// wOWBarsState, and the bottom bar and scene objects theirs).
PORT_EX(UpdateTopBar, 0, ALL_REGISTERS) { TopBar(gb).update(); }

PORT_COVERED(HandleTopBarDPad);
PORT_COVERED(ShowTopBarSelectedButton);
PORT_COVERED(DrawTopBar);
PORT_COVERED(Func_824f1);
PORT_COVERED(Func_8250a);
PORT_COVERED(Func_82521);
PORT_COVERED(HandleTopBarSelection);
PORT_COVERED(LoadTopBarButtonAttributes);
PORT_COVERED(Func_8269f);
PORT_COVERED(ApplyTopBarButtonAttributes);
