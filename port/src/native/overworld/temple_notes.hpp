// bank56.asm's scene object scripts: the music box notes, the prologue's
// six objects.
#pragma once

#include "map_part.hpp"
#include "../data/overworld/temple_notes.hpp"

namespace wl3::overworld {

class TempleNotes : public MapPart {
public:
	explicit TempleNotes(GB *gb) : MapPart(gb, code::TEMPLE_NOTES) {}

	void update_notes(); // Func_15848a
	void update_prologue_objects(); // Func_15868e

private:
	void staff(); // Func_15848a.Func_15849a
	// waits: frames before it goes (0: none, and it goes once)
	void note(StepTimer timer, SceneObject obj, uint8_t waits, uint8_t dy, uint8_t dx, uint16_t rise, uint8_t x_step);
};

} // namespace wl3::overworld
