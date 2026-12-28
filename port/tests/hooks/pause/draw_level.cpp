// The tests' entry points into pause/draw_level.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/pause/draw_level.cpp"
#include "hook.hpp"

// ends on DrawObjects, which leaves b to l as it pleases; ExitPauseMenu and
// ReturnToLevelFromGolf read none after it (live.py)
PORT_EX(DrawLevelObjectsAfterLevelReturn, 0, ALL_REGISTERS) { wl3::pause::draw_level(gb); }
