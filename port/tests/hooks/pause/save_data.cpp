// The tests' entry points into pause/save_data.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/pause/save_data.cpp"
#include "hook.hpp"

// Its caller (Start) reads no register after it: ei, then hCGB, then
// InitGameState, FillWhiteBGPal and InitAudio, which set what they use.
PORT_EX(ValidateSaveData, 0, ALL_REGISTERS)
{
	wl3::pause::validate_save_data(gb);
}

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(CalculateChecksum);
PORT_COVERED(CalculateChecksumLong);
PORT_COVERED(IncrementSaveCounter);
PORT_COVERED(Func_1f0b5b);
PORT_COVERED(CalculateWRAMDataChecksum);
PORT_COVERED(CalculateBackupSRAMChecksum1);
PORT_COVERED(CalculateBackupSRAMChecksum2);
PORT_COVERED(CheckSaveVals1);
PORT_COVERED(CheckSaveVals2);
PORT_COVERED(CalculateGameDataChecksum);
PORT_COVERED(Func_1f14c6);
PORT_COVERED(Func_1f0d60);
PORT_COVERED(Func_1f1246);
