// Loading a room: its header (its limits, how the camera moves, its
// objects), then its graphics and what its blocks do.
//
// The level's header has a room's header for each screen of the level.
// The room's own data (its number in wRoom) is shared by rooms that look
// the same: numbers in tables of block functions, tiles and palettes.
#pragma once

#include "level_part.hpp"

namespace wl3::level {

class RoomLoader : public LevelPart {
public:
	explicit RoomLoader(GB *gb) : LevelPart(gb, BANK_LoadRoomGfx) {}

	void load();

	// The parts of its graphics, from the numbers in wRoom*
	void load_graphics();
	void load_block_functions();
	void load_block_tiles();
	void load_block_attributes();
	void load_main_tiles();
	void load_special_tiles();
	void load_palettes();

private:
	// The first bank of each kind of data; each has a few entries to a bank
	enum : uint8_t {
		BANK_LEVEL_PALETTES = 0x33,
		BANK_LEVEL_DATA = 0x38,
		BANK_SPECIAL_TILES = 0x4e,
		BANK_BLOCK_FUNCTIONS_2 = 0x50,
		BANK_MAIN_TILES = 0x51,
	};

	RomPtr room_header();
	void set_limits(RomPtr header);
	// Entry n of a table of pointers, all in this bank
	uint16_t pointer(uint16_t table, uint8_t n) const { return mem_.word(static_cast<uint16_t>(table + static_cast<uint8_t>(n * 2))); }
	void copy_from(uint8_t bank, uint16_t src, uint16_t dest, uint16_t count)
	{
		mem_.temp_bank() = bank;
		home::copy(gb_, RomPtr::unmapped(gb_, bank, src), dest, count);
	}
	void reset_game() { gb_tail_jump(gb_, ADDR_Init); } // no such level or room
};

} // namespace wl3::level
