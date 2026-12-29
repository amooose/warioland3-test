// The map's common animations (bank76.asm): clouds, sea and cliffs.
#pragma once

#include "map_part.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

// An animation of the map's tiles: a frame every period frames
class TileAnimation : public Struct<BANK_w2d032, 3> {
public:
	using Struct::Struct;
	uint8_t &period() const { return byte(0); } // 0: not running
	uint8_t &counter() const { return byte(1); }
	uint8_t &frame() const { return byte(2); }
	void start(uint8_t new_period) const
	{
		period() = new_period;
		counter() = 0;
		frame() = 0;
	}
};
inline TileAnimation big_cloud(GB *gb, int n) { return {gb, static_cast<uint16_t>(w2d032 + n * 3)}; } // 0 to 3
inline TileAnimation sea(GB *gb) { return {gb, w2d03e}; }
inline TileAnimation small_clouds(GB *gb) { return {gb, w2d041}; }
inline TileAnimation cliffs(GB *gb) { return {gb, w2d046}; }

class CommonAnimations : public MapPart {
public:
	explicit CommonAnimations(GB *gb) : MapPart(gb, rom::UPDATE_COMMON_OW_ANIMATIONS_BANK) {}

	void update(); // UpdateCommonOWAnimations
	void load_gfx(); // _LoadCloudAndSeaGfx

private:
	bool tick(const TileAnimation &animation);
	void copy_tiles(uint16_t src, uint8_t *dest, uint8_t dest_offset, int bit);
	void update_big_clouds(int n);
	void update_sea();
	void update_small_clouds();
};

} // namespace wl3::overworld
