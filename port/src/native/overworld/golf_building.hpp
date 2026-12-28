// The golf building, outside (bank2b.asm): Wario walks in from the side
// he came from, to the door, and goes in or off to a side.
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

class GolfBuilding : public MapPart {
public:
	explicit GolfBuilding(GB *gb) : MapPart(gb, BANK__GolfBuilding) {}

	void init(); // _GolfBuilding
	void update(); // Func_adbfe

private:
	uint8_t walk(bool right); // ApplySceneWarioMovementLeft / Right
	void place_wario(); // _GolfBuilding.Func_ada43
	void fill_bg_pals(); // _GolfBuilding.FillBGPalettes
	void leave(); // Func_adbfe.exit
	void step(); // Func_adbfe.Func_adc2f
	// the scene's state, in a palette fade's bytes (unused here)
	uint8_t &scene_phase() const { return mem_.pal_fade6_colour2_green_current(); }
	uint8_t &scene_step() const { return mem_.pal_fade6_colour2_green_target(); }
	uint8_t &scene_frames() const { return mem_.pal_fade6_colour2_green_sign(); }
};

} // namespace wl3::overworld
