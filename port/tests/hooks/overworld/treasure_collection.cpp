// The tests' entry points into overworld/treasure_collection.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/treasure_collection.cpp"
#include "hook.hpp"

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(InitTreasureCollection);
PORT_COVERED(TreasureCollection);
PORT_COVERED(_InitTreasureCollection);
PORT_COVERED(_TreasureCollection);
PORT_COVERED(LoadCollectionPageTreasureGfx);
PORT_COVERED(Func_9a54e);
PORT_COVERED(Func_9a559);
PORT_COVERED(VBlank_TreasureCollection);
PORT_COVERED(ApplyPageTreasuresPals);
PORT_COVERED(HandleTreasureCollectionInput);
PORT_COVERED(GetCollectionCellCoords);
PORT_COVERED(Func_9a78e);
PORT_COVERED(GetCurrentCollectionCellRowAndColumn);
PORT_COVERED(GetCollectionCellRowAndColumn);
PORT_COVERED(ProcessCollectionLinkState);
PORT_COVERED(AnimateTreasureCollection);
PORT_COVERED(Func_9a9ec);
PORT_COVERED(Func_9a9f7);
PORT_COVERED(Func_9a9fd);
PORT_COVERED(Func_9aa56);
PORT_COVERED(Func_9aa59);
PORT_COVERED(Func_9aa60);
PORT_COVERED(Func_9aa6c);
PORT_COVERED(Func_9aa6d);
PORT_COVERED(Func_9aa72);
PORT_COVERED(Func_9aa77);
PORT_COVERED(Func_9aa7c);
