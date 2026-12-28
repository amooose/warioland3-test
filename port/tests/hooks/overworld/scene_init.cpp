// The tests' entry points into overworld/scene_init.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/scene_init.cpp"
#include "hook.hpp"

using wl3::overworld::SceneInit;

// Farcalled by the scenes (C++), which read no registers after.
PORT_EX(_InitOWObjects, 0, ALL_REGISTERS) { SceneInit(gb).run(); }

// Only _InitOWObjects runs these (Func_b4000, the bank's first byte, is a
// lone ret).
PORT_COVERED(Func_b4000);
PORT_COVERED(Func_b4874);
PORT_COVERED(Func_b586d);
PORT_COVERED(InitSceneObjParams);
PORT_COVERED(SetBGMapBytesPriority);
PORT_COVERED(LoadOverworld3Gfx);
PORT_COVERED(LoadOverworld4Gfx);
PORT_COVERED(LoadOverworldRocksGfx);
PORT_COVERED(LoadOverworldTowerGfx);
PORT_COVERED(LoadOverworldFanGfx);
PORT_COVERED(LoadOverworldExplosion1Gfx);
PORT_COVERED(LoadOverworldThunderGfx);
PORT_COVERED(LoadOverworldExplosion2Gfx);
PORT_COVERED(LoadOverworldTorchGfx);
PORT_COVERED(LoadOverworldFireGfx);
PORT_COVERED(LoadOverworldExplosion3Gfx);
PORT_COVERED(LoadOverworldSmokeGfx);
PORT_COVERED(Func_b4001);
PORT_COVERED(InitOWObjects_North);
PORT_COVERED(InitOWObjects_West);
PORT_COVERED(InitOWObjects_South);
PORT_COVERED(InitOWObjects_East);
PORT_COVERED(Func_b403e);
PORT_COVERED(Func_b4082);
PORT_COVERED(Func_b408e);
PORT_COVERED(Func_b409c);
PORT_COVERED(Func_b40c0);
PORT_COVERED(Func_b40d9);
PORT_COVERED(Func_b40ff);
PORT_COVERED(Func_b4140);
PORT_COVERED(Func_b4141);
PORT_COVERED(Func_b4143);
PORT_COVERED(Func_b4162);
PORT_COVERED(Func_b4166);
PORT_COVERED(Func_b416a);
PORT_COVERED(Func_b416e);
PORT_COVERED(Func_b4172);
PORT_COVERED(Func_b4176);
PORT_COVERED(Func_b417a);
PORT_COVERED(Func_b4247);
PORT_COVERED(Func_b42e7);
PORT_COVERED(Func_b431f);
PORT_COVERED(Func_b4351);
PORT_COVERED(Func_b435f);
PORT_COVERED(Func_b438f);
PORT_COVERED(Func_b43a8);
PORT_COVERED(Func_b43dd);
PORT_COVERED(Func_b4448);
PORT_COVERED(Func_b4474);
PORT_COVERED(Func_b44b7);
PORT_COVERED(Func_b44e7);
PORT_COVERED(Func_b4509);
PORT_COVERED(Func_b4520);
PORT_COVERED(Func_b4567);
PORT_COVERED(Func_b45c8);
PORT_COVERED(Func_b45f5);
PORT_COVERED(Func_b461b);
PORT_COVERED(Func_b4637);
PORT_COVERED(Func_b4653);
PORT_COVERED(Func_b4665);
PORT_COVERED(Func_b46a0);
PORT_COVERED(Func_b46d9);
PORT_COVERED(Func_b4712);
PORT_COVERED(Func_b4771);
PORT_COVERED(Func_b4792);
PORT_COVERED(Func_b47f7);
PORT_COVERED(Func_b481b);
PORT_COVERED(Func_b4832);
PORT_COVERED(Func_b4873);
