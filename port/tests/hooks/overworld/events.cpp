// The tests' entry points into overworld/events.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/events.cpp"
#include "hook.hpp"

using wl3::overworld::Events;

// Called by the map's C++, which reads only what these return.
PORT_EX(CheckIfTreasureUnlocksEvent, 0, ALL_REGISTERS) { Events(gb).treasure_unlocks_event(); }
PORT_EX(GetNextTreasureToCollect, 0, ALL_REGISTERS) { Events(gb).next_treasure_to_collect(); }
PORT_EX(ShowMissingTreasureIndicators, 0, ALL_REGISTERS) { Events(gb).show_missing_treasure_indicators(); }

// Only the routines above and the map's C++ run these.
PORT_COVERED(CheckIfEventIsUnlocked);
PORT_COVERED(Func_819c6);
PORT_COVERED(CheckEventTreasure);
PORT_COVERED(LoadEventTreasures);
PORT_COVERED(GetEventWithTreasure);
PORT_COVERED(GetMapLevelID);
PORT_COVERED(GetMapSideAndLevelForNextTreasure);
PORT_COVERED(SetDayNightSpellSelectable);
PORT_COVERED(SetCutsceneButtonSelectable);
PORT_COVERED(SetCutsceneButtonSelectable_GotTransitionParam);
PORT_COVERED(SetNextPrevMapButtonsSelectable);
PORT_COVERED(UpdateNextPrevMapButtonsSelectable);
PORT_COVERED(GetAccessibleMapFlags);
PORT_COVERED(LoadLevelNameIfValid);
