// Every screen's V-Blank function, for the screen's setup to install.
#pragma once

#include "vblank.hpp"

namespace wl3 {

using home::VBlankRoutine;

namespace home {
extern const VBlankRoutine VBLANK_NOTHING;
extern const VBlankRoutine VBLANK_SCREEN; // the scroll and the sprites
extern const VBlankRoutine VBLANK_STORE_PALS; // a fade's first frame
extern const VBlankRoutine VBLANK_APPLY_PALS; // and its others
extern const VBlankRoutine VBLANK_DOOR; // a door's transition
extern const VBlankRoutine VBLANK_LEVEL;
} // namespace home

namespace title { extern const VBlankRoutine VBLANK_TITLE; }
namespace action_help { extern const VBlankRoutine VBLANK_ACTION_HELP; }

namespace clear {
extern const VBlankRoutine VBLANK_CLEAR;
extern const VBlankRoutine VBLANK_COINS;
} // namespace clear

namespace screens {
extern const VBlankRoutine VBLANK_CREDITS;
extern const VBlankRoutine VBLANK_LANGUAGE_SELECTION;
} // namespace screens

namespace pause {
extern const VBlankRoutine VBLANK_SAVING; // the sprites only, while the save's written
extern const VBlankRoutine VBLANK_SAVE_SCREEN;
} // namespace pause

namespace overworld {
extern const VBlankRoutine VBLANK_OVERWORLD;
extern const VBlankRoutine VBLANK_SCENE;
extern const VBlankRoutine VBLANK_PAL_TRANSITION;
extern const VBlankRoutine VBLANK_CUTSCENE;
extern const VBlankRoutine VBLANK_STORY; // the prologue, the epilogue and the temple
extern const VBlankRoutine VBLANK_GOLF_BUILDING;
extern const VBlankRoutine VBLANK_COLLECTION;
extern const VBlankRoutine VBLANK_BEST_TIMES;
} // namespace overworld

namespace golf {
extern const VBlankRoutine VBLANK_GOLF_CLEAR;
extern const VBlankRoutine VBLANK_HOLE;
extern const VBlankRoutine VBLANK_LOBBY; // over the hole
extern const VBlankRoutine VBLANK_HOLE_WARIO;
extern const VBlankRoutine VBLANK_HOLE_WINDOW;
extern const VBlankRoutine VBLANK_LOBBY_COINS;
extern const VBlankRoutine VBLANK_LOBBY_WARIO;
extern const VBlankRoutine VBLANK_BUILDING;
extern const VBlankRoutine VBLANK_BUILDING_COURSE;
extern const VBlankRoutine VBLANK_BUILDING_PALS;
extern const VBlankRoutine VBLANK_BUILDING_FLAG;
} // namespace golf

} // namespace wl3
