// bank56.asm's scene object scripts: the music box notes, the prologue's
// six objects.
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

class TempleNotes : public MapPart {
public:
	explicit TempleNotes(GB *gb) : MapPart(gb, BANK_Func_15868e) {}

	void update_notes(); // Func_15848a
	void update_prologue_objects(); // Func_15868e

private:
	void staff(); // Func_15848a.Func_15849a
	void note(uint16_t note, uint16_t obj, bool waits, uint8_t dy, uint8_t dx, uint16_t rise, uint8_t x_step);
};

} // namespace wl3::overworld
