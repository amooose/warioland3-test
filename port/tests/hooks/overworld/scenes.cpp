// The tests' entry points into overworld/scenes.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/scenes.cpp"
#include "hook.hpp"

using wl3::overworld::Scenes;

// The entry points init.asm calls (overworld.cpp, C++ too); what runs after
// each loads its own registers.
PORT_EX(Func_81dce, 0, ALL_REGISTERS) { Scenes(gb).init(); }
PORT_EX(Func_818ad, 0, ALL_REGISTERS) { Scenes(gb).update(); }
PORT_EX(Func_82bb8, 0, ALL_REGISTERS) { Scenes(gb).draw_unlock_marker(); }
PORT_EX(Func_82bda, 0, ALL_REGISTERS) { Scenes(gb).draw_highlight_marker(); }

PORT_COVERED(Func_81e44);
PORT_COVERED(InitOWObjects);
PORT_COVERED(DrawUnlockedLevels);
PORT_COVERED(InitHighlightLevelScene);
PORT_COVERED(GetOWSceneParams);
PORT_COVERED(GetOWSceneParams_GotPtr);
PORT_COVERED(GetUnlockedOWLevelData);
PORT_COVERED(GetUnlockedLevelArrows);
PORT_COVERED(GetConnectedLevel1ArrowCoord);
PORT_COVERED(GetConnectedLevel1CoordsInTilemap);
PORT_COVERED(IsLeftExitOrJunction);
PORT_COVERED(ShowLevelPointInOW);
PORT_COVERED(ShowLevelArrowInOW);
PORT_COVERED(Func_81feb);
PORT_COVERED(Func_81f21);
PORT_COVERED(Func_818e7);
PORT_COVERED(Func_818ed);
PORT_COVERED(Func_818f6);
PORT_COVERED(Func_81900);
PORT_COVERED(Func_81931);
PORT_COVERED(Func_8195d);
PORT_COVERED(DoOWFunction);
PORT_COVERED(UnlockLevel);
PORT_COVERED(Func_82a0a);
PORT_COVERED(Func_82a26);
PORT_COVERED(Func_82a2f);
PORT_COVERED(Func_82a4e);
PORT_COVERED(Func_82a62);
PORT_COVERED(Func_82a79);
PORT_COVERED(Func_82a8d);
PORT_COVERED(Func_82a96);
PORT_COVERED(Func_82a9b);
PORT_COVERED(Func_82aae);
PORT_COVERED(Func_82ad2);
PORT_COVERED(Func_82aea);
PORT_COVERED(Func_82b22);
PORT_COVERED(Func_82b67);
PORT_COVERED(Func_82b7b);
PORT_COVERED(Func_82baa);
PORT_COVERED(Func_82c1d);
PORT_COVERED(Func_82c22);
PORT_COVERED(Func_82c29);
PORT_COVERED(Func_82c33);
