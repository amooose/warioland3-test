// The tests' entry points into overworld/map_common.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/map_common.cpp"
#include "hook.hpp"

// Only the overworld modules (C++) call these.
PORT_COVERED(SwitchDayNight);
PORT_COVERED(DoDayNightSpell);
PORT_COVERED(GetCrayonFlags);
PORT_COVERED(Func_80bd9);
PORT_COVERED(Func_803e6);
PORT_COVERED(Func_80de0);
PORT_COVERED(DrawCoinCount);
PORT_COVERED(GetLevelThatContainsTreasure);
PORT_COVERED(CheckIfEventHasCutscene);
PORT_COVERED(InitCutscene);
PORT_COVERED(_InitCutscene);
PORT_COVERED(SetObjPositionToLevelCoords);
PORT_COVERED(GetMapLevelCoords);

// Unreferenced in the original, so unreachable: nothing to run. Marked for
// the progress report.
PORT_COVERED(Func_812b0);
PORT_COVERED(Func_8143d);
PORT_COVERED(Func_817b1);
PORT_COVERED(UnreferencedLCD_82729);
PORT_COVERED(UnreferencedLCD_82754);
PORT_COVERED(Func_b4895);
PORT_COVERED(UnreferencedOpenTreasureCollection);
PORT_COVERED(DebugSceneWario);
PORT_COVERED(Func_aca68);
PORT_COVERED(Func_af01f);
