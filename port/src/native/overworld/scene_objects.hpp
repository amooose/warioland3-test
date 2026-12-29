// The map's scene objects (bank2d.asm): each side's object scripts.
#pragma once

#include "map_part.hpp"
#include "../data/overworld/scene_objects.hpp"

namespace wl3::overworld {

class SceneObjects : public MapPart {
public:
	explicit SceneObjects(GB *gb) : MapPart(gb, code::SCENE_OBJECTS) {}

	void update() // Func_b4a37
	{
		update_before();
		update_after();
	}
	void update_before(); // Func_b4a3d
	void update_after(); // Func_b4aa9

private:
	void run(uint8_t side, SceneObject obj); // Func_b4fa2 and the like
	void run_state(uint8_t side, SceneObject obj, uint8_t s); // Func_b4fab and the like
	void after(uint8_t special);
};

} // namespace wl3::overworld
