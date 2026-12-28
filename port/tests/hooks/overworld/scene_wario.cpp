// The tests' entry points into overworld/scene_wario.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/scene_wario.cpp"
#include "hook.hpp"

using wl3::overworld::SceneWario;

// UpdateSceneWario: called by the scenes (C++), nothing reads its
// registers. SetSceneWarioState: still called by C, so it leaves them as
// the asm does.
PORT_EX(UpdateSceneWario, 0, ALL_REGISTERS) { SceneWario(gb).update(); }
PORT_EX(SetSceneWarioState, 0, ALL_REGISTERS) { SceneWario(gb).set_state(gb->cpu.a); }

// Only UpdateSceneWario runs these.
PORT_COVERED(Func_ac4fa);
PORT_COVERED(Func_ac515);
