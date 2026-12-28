// The tests' entry points into golf/golf.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/golf/golf.cpp"
#include "hook.hpp"

using wl3::golf::Golf;

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(GolfStateTable, 0, ALL_REGISTERS) { wl3::golf::run_golf(gb); }

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(GolfBuildingStateTable, 0, ALL_REGISTERS) { wl3::golf::run_golf_building(gb); }

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(_GolfBuildingStateTable);
PORT_COVERED(_GolfStateTable);
PORT_COVERED(InitGolfLobby);
PORT_COVERED(HandleGolfLobby);
PORT_COVERED(HandleGolfLobbyStates);
PORT_COVERED(UpdateGolfLobbyAnimations);
PORT_COVERED(HandleGolfLobbyWarioSprite);
PORT_COVERED(InitGolfClearCutscene);
PORT_COVERED(UpdateGolfClearCutscene);
PORT_COVERED(UpdateGolfClearCutsceneAnimation);
PORT_COVERED(VBlank_1c84e0);
PORT_COVERED(Func_1c8586);
PORT_COVERED(Func_1c8604);
PORT_COVERED(Func_1c87db);
PORT_COVERED(GetGolfCourseTargetSCX);
PORT_COVERED(Func_1c86dd);
PORT_COVERED(Func_1c882b);
PORT_COVERED(Func_1c8837);
PORT_COVERED(Func_1c88dc);
PORT_COVERED(Func_1c8907);
PORT_COVERED(Func_1c8911);
PORT_COVERED(Func_1c86f8);
