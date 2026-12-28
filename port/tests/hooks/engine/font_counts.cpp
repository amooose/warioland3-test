// The tests' entry points into engine/font_counts.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/engine/font_counts.cpp"
#include "hook.hpp"

// Only C++ modules call these now (through in_bank).
PORT_COVERED(LoadFontTiles);
PORT_COVERED(LoadFontPals);
PORT_COVERED(LoadLanguageSelectionText);
PORT_COVERED(LoadGBIncompatibleScreenGfx);
PORT_COVERED(LoadGBIncompatibleScreenMap);
PORT_COVERED(PrintNumberCoins);
PORT_COVERED(PrintNumCollectedTreasures);
