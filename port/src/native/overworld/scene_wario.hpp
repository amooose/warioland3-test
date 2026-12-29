// Wario in the overworld's scenes (bank2b.asm): his state's animation
// (a table of framesets and the states they end in), his sprite, and the
// sprites and tiles of each group of states.
#pragma once

#include "map_part.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

class SceneWario : public MapPart {
public:
	explicit SceneWario(GB *gb) : MapPart(gb, rom::UPDATE_SCENE_WARIO_BANK) {}

	void update(); // UpdateSceneWario
	void set_state(uint8_t state); // SetSceneWarioState

private:
	void animate(); // UpdateSceneWario.DoAnimation
	void footsteps(); // Func_ac4fa
	void panic_steps(); // Func_ac515
	void look_around_sounds(); // UpdateSceneWario.asm_ac65f
	void look_up_sounds();
};

} // namespace wl3::overworld
