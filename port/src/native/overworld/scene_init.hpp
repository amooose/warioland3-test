// The map scenes' objects at their start (bank2d.asm, _InitOWObjects): each
// side's events place their scene objects (and tiles, palettes, graphics)
// by event_status: 0 before the event, 0x80 to play it, 1 after.
#pragma once

#include "map_part.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

class SceneInit : public MapPart {
public:
	explicit SceneInit(GB *gb) : MapPart(gb, rom::INIT_OW_OBJECTS_BANK) {}

	void run(); // _InitOWObjects

private:
	struct Place {
		uint8_t y, x, state;
	};
	void place(SceneObject obj, Place place); // InitSceneObjParams
	void tiles(uint16_t data); // Func_b586d
	void priority(uint8_t *attrs, uint8_t count); // SetBGMapBytesPriority
	void gfx(uint8_t bank, uint16_t src, uint8_t tile); // the LoadOverworld*Gfx
	bool unlockable() const;

	void north(uint8_t param, uint8_t c); // InitOWObjects_North
	void west(uint8_t param, uint8_t c); // InitOWObjects_West
	void south(uint8_t param, uint8_t c); // InitOWObjects_South
	void east(uint8_t param, uint8_t c); // InitOWObjects_East
	void bottom_bar(); // Func_b417a
	void top_bar(); // Func_b4247
};

} // namespace wl3::overworld
