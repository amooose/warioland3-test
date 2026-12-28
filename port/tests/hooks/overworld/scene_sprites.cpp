// The tests' entry points into overworld/scene_sprites.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/scene_sprites.cpp"
#include "hook.hpp"

using wl3::overworld::SceneSprites;

PORT_EX(Func_ac074, 0, ALL_REGISTERS) { SceneSprites(gb).epilogue_front_objs(); }
PORT_EX(Func_ac080, 0, ALL_REGISTERS) { SceneSprites(gb).epilogue_back_objs(); }
PORT_EX(Func_ac2b2, 0, ALL_REGISTERS) { SceneSprites(gb).temple_front_objs(); }
PORT_EX(UpdateTempleSceneObjs, 0, ALL_REGISTERS) { SceneSprites(gb).temple_back_objs(); }
PORT_EX(UpdatePrologueSceneObjects, 0, ALL_REGISTERS) { SceneSprites(gb).prologue_front_objs(); }
PORT_EX(Func_ac3fd, 0, ALL_REGISTERS) { SceneSprites(gb).prologue_back_objs(); }
// bc: a scene object's state (wCurSceneObj's to wSceneObj15's), else a
// fuzzed one no caller passes
static void run_obj(GB *gb, void (SceneSprites::*run)(wl3::SceneObject))
{
	uint16_t state = REG_BC(gb);
	if (state < wCurSceneObjState || state >= wSceneObjsEnd || (state & 7) != (wCurSceneObjState & 7)) {
		gb->test.unrealistic = true;
		return;
	}
	(SceneSprites(gb).*run)(wl3::Memory(gb).scene_object_at(static_cast<uint16_t>(state - 6)));
}
PORT_EX(Func_ac0b6, 0, ALL_REGISTERS) { run_obj(gb, &SceneSprites::epilogue_obj); }
PORT_EX(UpdateTempleSceneObjAnimation, 0, ALL_REGISTERS) { run_obj(gb, &SceneSprites::temple_obj); }
PORT_EX(Func_ac409, 0, ALL_REGISTERS) { run_obj(gb, &SceneSprites::prologue_obj); }

// Only the machines above run these.
PORT_COVERED(Func_ac000);
PORT_COVERED(Func_ac00b);
PORT_COVERED(Func_ac016);
PORT_COVERED(Func_ac021);
PORT_COVERED(Func_ac02c);
PORT_COVERED(Func_ac037);
PORT_COVERED(Func_ac042);
PORT_COVERED(Func_ac047);
PORT_COVERED(Func_ac04c);
PORT_COVERED(Func_ac051);
PORT_COVERED(Func_ac056);
PORT_COVERED(SetObjStateIfAnimationIsFinished);
