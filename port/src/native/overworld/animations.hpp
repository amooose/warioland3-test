// The map's common animations (bank76.asm): clouds, sea and cliffs.
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

class CommonAnimations : public MapPart {
public:
	explicit CommonAnimations(GB *gb) : MapPart(gb, BANK_UpdateCommonOWAnimations) {}

	void update(); // UpdateCommonOWAnimations
	void load_gfx(); // _LoadCloudAndSeaGfx

private:
	bool tick(uint16_t addr);
	void copy_tiles(uint16_t src, uint16_t dest, uint8_t dest_offset, int bit);
	void update_big_clouds(uint16_t addr, uint8_t offset);
	void update_sea(uint16_t addr);
	void update_small_clouds(uint16_t addr);
};

} // namespace wl3::overworld
