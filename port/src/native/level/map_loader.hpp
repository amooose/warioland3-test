// Loading a level's block and object maps into SRAM.
//
// They're compressed, a row at a time: a count under $80 repeats the next
// byte; from $80, that many bytes follow; 0 ends the map.
#pragma once

#include "level_part.hpp"
#include "../data/named.hpp"

namespace wl3::level {

class MapLoader : public LevelPart {
public:
	explicit MapLoader(GB *gb) : LevelPart(gb, rom::LEVEL_BLOCK_AND_OBJECT_MAPS.bank) {}

	void load(); // (a level saved part way has them already)
	void load_block_map(); // from wCompressedLevelBlockMapPtr
	void load_object_map();
	// All the objects can spawn again
	void restore_objects();

private:
	enum : uint8_t { OBJECT_MAP_COLUMN = 0xb0 };

	RomPtr find_maps(); // the level's, at 0 if it has none
	void point_to(uint8_t bank, uint16_t map)
	{
		room_.compressed_level_block_map_ptr() = map;
		game_.temp_bank() = bank;
	}
	template <class F>
	void decompress(uint8_t mask, uint8_t first_column, uint8_t columns, F put);
};

} // namespace wl3::level
