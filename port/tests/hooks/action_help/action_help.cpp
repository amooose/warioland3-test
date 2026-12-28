// The tests' entry points into action_help/action_help.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/action_help/action_help.cpp"
#include "hook.hpp"

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(ActionHelpStateTable, 0, ALL_REGISTERS) { wl3::action_help::run_action_help(gb); }

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(_ActionHelpStateTable);
PORT_COVERED(InitActionHelp);
PORT_COVERED(UpdateActionHelp);
PORT_COVERED(ExecuteMainPowerUpActionHelp);
PORT_COVERED(ExecuteSpecialPowerUpActionHelp);
PORT_COVERED(VBlank_1fb6b7);
PORT_COVERED(Func_1fb6f7);
PORT_COVERED(LoadActionHelpCommonPals);
PORT_COVERED(LoadActionHelpPowerUpPals);
PORT_COVERED(LoadActionHelpGfx);
PORT_COVERED(LoadActionHelpBGMaps);
PORT_COVERED(LoadActionHelpSprite);
