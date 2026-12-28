// The tests' entry points into golf/hole.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/golf/hole.cpp"
#include "hook.hpp"

// unreferenced
PORT_EX(Func_1c8957, 0, ALL_REGISTERS)
{
	wl3::golf::GolfHole(gb).run_unreferenced_state();
}

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(InitGolfHole);
PORT_COVERED(HandleGolfHole);
PORT_COVERED(PickAndLoadGolfHole);
PORT_COVERED(ShowGolfHoleFlagAndPar);
PORT_COVERED(SetUpGolfHoleObjects);
PORT_COVERED(PrintGolfStrokeNumber);
PORT_COVERED(GolfHoleStateTable);
PORT_COVERED(GolfHoleState_WaitInput);
PORT_COVERED(GolfHoleState_Scroll);
PORT_COVERED(GolfHoleState_SelectShotPower);
PORT_COVERED(GolfHoleState_SelectShotSpin);
PORT_COVERED(GolfHoleState_StartShot);
PORT_COVERED(GolfHoleState_Shot);
PORT_COVERED(GolfHoleState_Bounce);
PORT_COVERED(GolfHoleState_SpecialTerrain);
PORT_COVERED(GolfHoleState_Walk);
PORT_COVERED(GolfHoleState_BetweenShots);
PORT_COVERED(GolfHoleState_Cleared);
PORT_COVERED(GolfHoleState_GameOver);
PORT_COVERED(GolfHoleState_Pause);
PORT_COVERED(GolfHoleState_Result);
PORT_COVERED(UpdateGolfParaGoomXPos);
PORT_COVERED(UpdateGolfParaGoomYPos);
PORT_COVERED(HandleGolfParaGoomRespawn);
PORT_COVERED(SetGolfParaGoomRespawnYPosIfEnoughStrokes);
PORT_COVERED(UpdateGolfHoleDirection);
PORT_COVERED(AlignGolfXScrollWithParaGoom);
PORT_COVERED(UpdateGolfDisplayMode);
PORT_COVERED(Func_1c8f56);
PORT_COVERED(Sub16Bit);
PORT_COVERED(Compare16Bit);
PORT_COVERED(UpdateGolfHoleUI);
PORT_COVERED(UpdateGolfParaGoom);
PORT_COVERED(UpdateGolfWario);
PORT_COVERED(ShowGolfResultOverlayText);
PORT_COVERED(ShowGolfScore);
PORT_COVERED(LoadGolfWarioStateGfx);
PORT_COVERED(Func_1c8fb7);
PORT_COVERED(Func_1c9cf9);
PORT_COVERED(Func_1c9fae);
PORT_COVERED(Func_1c9fbd);
PORT_COVERED(GolfLobbyVBlank);
PORT_COVERED(VBlank_1c9d1d);
PORT_COVERED(VBlank_1c9e8d);
PORT_COVERED(VBlank_1c9eb3);
PORT_COVERED(VBlank_1c9ef1);
PORT_COVERED(VBlank_1c9f36);
PORT_COVERED(VBlank_1c9f7a);
PORT_COVERED(VBlank_1c9fe1);
PORT_COVERED(VBlank_1c9ffa);
PORT_COVERED(VBlank_1ca033);
PORT_COVERED(VBlank_1ca056);
