// The blocks a level's switch turns on and off: 8 kinds, each with its
// other half 8 on.
#pragma once

#include "level_part.hpp"
#include "../data/named.hpp"

namespace wl3::level {

class SwitchBlocks : public LevelPart {
public:
	explicit SwitchBlocks(GB *gb) : LevelPart(gb, rom::UPDATE_SWITCHABLE_BLOCKS_BANK) {}

	void update(); // turns them all over in the map, if the switch was

private:
	enum : uint8_t { BLOCKS_OFF = 0x60, BLOCKS_ON = 0x68, KINDS = 8 };

	void turn(uint8_t bank, uint8_t end_page, bool on);
};

} // namespace wl3::level
