// The tests' entry points into pause/save.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/pause/save.cpp"
#include "hook.hpp"

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(HandleSaveCompleteBox);
PORT_COVERED(FillSaveScreenBar);
PORT_COVERED(TransitionAfterSave);
PORT_COVERED(InitSaveScreen);
PORT_COVERED(InitSaveScreenAndBackupVRAM);
PORT_COVERED(Save);
PORT_COVERED(SaveLevel);
PORT_COVERED(ResetAfterPauseMenuSave);
PORT_COVERED(ResetAfterSave);
PORT_COVERED(LoadSaveScreenPals);
PORT_COVERED(LoadSaveScreenGfx);
PORT_COVERED(DrawSaveInProgressBox);
PORT_COVERED(DrawSaveCompleteBox);
PORT_COVERED(VBlank_Saving);
PORT_COVERED(VBlank_SaveScreen);
