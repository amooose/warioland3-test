// The tests' entry points into clear/clear.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/clear/clear.cpp"
#include "hook.hpp"

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(ClearScreenStateTable, 0, ALL_REGISTERS) { wl3::clear::run_clear_screen(gb); }

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(_ClearScreenStateTable);
PORT_COVERED(InitClearScreen);
PORT_COVERED(UpdateClearScreen);
PORT_COVERED(OpenMusicalCoinsScreen);
PORT_COVERED(LoadClearScreenSprite);
PORT_COVERED(LoadClearScreenWarioSprite);
PORT_COVERED(UpdateNumCollectedTreasures);
PORT_COVERED(SetTreasureTransitionParam);
PORT_COVERED(InitTimeAttackClearScreen);
PORT_COVERED(Func_d434c);
PORT_COVERED(InitMusicalCoinScreen);
PORT_COVERED(Func_d4472);
PORT_COVERED(Func_d45e1);
PORT_COVERED(Func_d4507);
PORT_COVERED(Func_d454c);
PORT_COVERED(ExitClearScreen);
PORT_COVERED(Func_d464e);
PORT_COVERED(Func_d465b);
PORT_COVERED(Func_d4668);
PORT_COVERED(LoadPencilSprite);
PORT_COVERED(DoPencilMovement);
PORT_COVERED(DoPencilScribbling);
PORT_COVERED(Func_d47f1);
PORT_COVERED(SetMusicalCoinFlag);
PORT_COVERED(LoadClearScreenPals);
PORT_COVERED(Func_1e000d);
PORT_COVERED(LoadClearScreenGfx);
PORT_COVERED(Func_1e0045);
PORT_COVERED(Func_1e005f);
PORT_COVERED(Func_1e015b);
PORT_COVERED(Func_1e028a);
PORT_COVERED(VBlank_ClearScreen);
PORT_COVERED(VBlank_MusicalCoinsScreen);
