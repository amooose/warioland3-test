// The tests' entry points into screens/credits.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/screens/credits.cpp"
#include "hook.hpp"

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(CreditsStateTable, 0, ALL_REGISTERS) { wl3::screens::run_credits(gb); }

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(_CreditsStateTable);
PORT_COVERED(InitCredits);
PORT_COVERED(ShowCredits);
PORT_COVERED(Func_160190);
PORT_COVERED(Func_16026c);
PORT_COVERED(Func_1602ee);
PORT_COVERED(Func_160318);
PORT_COVERED(Func_160365);
PORT_COVERED(LoadCreditsPals);
PORT_COVERED(Func_1603be);
PORT_COVERED(Func_1603cb);
PORT_COVERED(LoadCreditsGfx);
PORT_COVERED(Func_16041f);
PORT_COVERED(VBlank_160439);
PORT_COVERED(LoadCreditsSprite);
