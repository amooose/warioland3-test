// The tests' entry points into screens/screens.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/screens/screens.cpp"
#include "hook.hpp"

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(GBIncompatibleStateTable, 0, ALL_REGISTERS) { wl3::screens::run_gb_incompatible(gb); }

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(LanguageSelectionStateTable, 0, ALL_REGISTERS) { wl3::screens::run_language_selection(gb); }

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(PerfectStateTable, 0, ALL_REGISTERS) { wl3::screens::run_perfect(gb); }

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(_PerfectStateTable);
PORT_COVERED(GBIncompatible);
PORT_COVERED(ExitGBIncompatible);
PORT_COVERED(InitLanguageSelection);
PORT_COVERED(LanguageSelection);
PORT_COVERED(LoadLanguageSelectionSprite);
PORT_COVERED(VBlank_LanguageSelection);
PORT_COVERED(InitPerfectScreen);
PORT_COVERED(UpdatePerfectScreen);
PORT_COVERED(LoadPerfectPals);
PORT_COVERED(LoadPerfectGfx);
PORT_COVERED(Func_dc101);
PORT_COVERED(Func_dc10d);
PORT_COVERED(Func_dc119);
PORT_COVERED(Func_dc125);
PORT_COVERED(Func_dc13e);
PORT_COVERED(Func_dc158);
