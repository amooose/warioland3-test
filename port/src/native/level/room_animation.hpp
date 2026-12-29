// A room's animated tiles, and the palettes it cycles through. V-Blank
// updates them, if there's time left.
#pragma once

#include "level_part.hpp"
#include "../data/named.hpp"

namespace wl3::level {

class RoomAnimation : public LevelPart {
public:
	explicit RoomAnimation(GB *gb) : LevelPart(gb, rom::LOAD_ROOM_GFX_BANK) {}

	void start_tiles(); // the group in wAnimatedTilesGroup
	void start_palettes(); // the cycle in wRoomPalCycle
	void update_tiles();
	void update_palettes();

private:
	enum { FRAMES = 4, FRAME_SIZE = 8 * TILE_SIZE, FIRST_TILE = 0x70 };

	bool time_left(uint8_t lines) const { return display_.line() < LY_VBLANK - lines; }
	static bool next_frame(Byte counter, uint8_t duration);
};

} // namespace wl3::level
