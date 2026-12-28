// The bank2b scenes' objects (the epilogue's, the temple's, the
// prologue's): three state machines over tables of animations.
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

class SceneSprites : public MapPart {
public:
	explicit SceneSprites(GB *gb) : MapPart(gb, BANK_Func_ac074) {}

	void epilogue_front_objs(); // Func_ac074
	void epilogue_back_objs(); // Func_ac080
	void temple_front_objs(); // Func_ac2b2
	void temple_back_objs(); // UpdateTempleSceneObjs
	void prologue_front_objs(); // UpdatePrologueSceneObjects
	void prologue_back_objs(); // Func_ac3fd
	void epilogue_obj(uint16_t state); // Func_ac0b6
	void temple_obj(uint16_t state); // UpdateTempleSceneObjAnimation
	void prologue_obj(uint16_t state); // Func_ac409

private:
	bool scene_obj(uint16_t state);
	void run(const void *machine, uint16_t state);
	void carry(uint16_t obj, uint16_t phase); // Func_ac0b6.Func_ac1c3
};

} // namespace wl3::overworld
