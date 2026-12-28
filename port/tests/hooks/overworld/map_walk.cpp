// The tests' entry points into overworld/map_walk.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/map_walk.cpp"
#include "hook.hpp"

using wl3::overworld::MapWalk;

// The overworld's state Func_805d7 calls it, then LoadCompassSprite, which
// loads its own registers.
PORT_EX(Func_80e89, 0, ALL_REGISTERS) { MapWalk(gb).update(); }

// Called from InitMapSide (init.asm, now C++ too) and from here only.
PORT_COVERED(Func_80ee7);
PORT_COVERED(Func_80f0d);
PORT_COVERED(Func_80f3c);
PORT_COVERED(Func_80fb8);
PORT_COVERED(Func_80fd6);
PORT_COVERED(Func_80ff7);
PORT_COVERED(Func_81034);
PORT_COVERED(Func_81077);
PORT_COVERED(Func_810a9);
PORT_COVERED(Func_810bb);
PORT_COVERED(Func_81142);
PORT_COVERED(Func_8115c);
PORT_COVERED(Func_811cf);
PORT_COVERED(Func_81200);
PORT_COVERED(Func_81240);
PORT_COVERED(Func_81346);
PORT_COVERED(LoadMapLevelFromLevelIndex);
PORT_COVERED(PlaySFX_12A);
PORT_COVERED(Func_81055);
PORT_COVERED(Func_82041);
PORT_COVERED(Func_8208d);
PORT_COVERED(Func_820e6);
PORT_COVERED(Func_8212c);
PORT_COVERED(GetOWAllowedDPadInput);
PORT_COVERED(Func_8137a);
PORT_COVERED(Func_81398);
PORT_COVERED(Func_8139f);
PORT_COVERED(Func_813ad);
PORT_COVERED(Func_813b4);
PORT_COVERED(Func_813ef);
PORT_COVERED(Func_813f6);
PORT_COVERED(Func_81413);
PORT_COVERED(Func_8142d);

// Only the map's C++ runs these.
PORT_COVERED(Func_810fc);
PORT_COVERED(Func_821a1);
PORT_COVERED(Func_82208);
PORT_COVERED(Func_82111);
