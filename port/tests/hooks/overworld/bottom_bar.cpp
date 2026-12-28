// The tests' entry points into overworld/bottom_bar.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/bottom_bar.cpp"
#include "hook.hpp"

using wl3::overworld::BottomBar;

// Func_80e89 calls both, and the top bar; what runs after them loads every
// register it uses (Func_852e5 and the w2d013 states read wram first).
PORT_EX(HandleBottomBar, 0, ALL_REGISTERS) { BottomBar(gb).handle(); }
PORT_EX(DrawBottomBar, 0, ALL_REGISTERS) { BottomBar(gb).draw(); }

PORT_COVERED(LoadSpriteInsideWindow_High);
PORT_COVERED(LoadSpriteInsideWindow_Low);
PORT_COVERED(LoadSpriteInsideWindow);
PORT_COVERED(DrawBottomBar8Coin);
PORT_COVERED(DrawBottomBarButtonPrompt);
PORT_COVERED(Func_82997);
PORT_COVERED(Func_829a1);
