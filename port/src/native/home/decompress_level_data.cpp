// A block's place in the level's block map and in the BG map (src/home/
// decompress_level_data.asm; loading the maps is level/map_loader.cpp's).
#include "level_map.hpp"


namespace wl3::home {

namespace {

// a coordinate's block: its low 12 bits / $10 ($XWYZ -> $WY), as swap /
// and $0f / add
uint8_t block_coord(uint8_t hi, uint8_t lo)
{
	return static_cast<uint8_t>((hi & 0x0f) << 4 | lo >> 4);
}

} // namespace

BlockPtr block_ptr(GB *gb, const Position &pos, uint8_t *x)
{
	const state::Blocks blocks(gb);
	// the block map spans several SRAM banks of $20 pages each
	uint8_t y_hi = pos.y.hi(), y_lo = pos.y.lo();
	uint8_t page = static_cast<uint8_t>(block_coord(y_hi, y_lo) + (sLevelBlockObjectMap >> 8));
	uint8_t bank = BANK_sLevelBlockObjectMap;
	for (int i = 0; i < 2 && page >= 0xc0; i++) { // HIGH(STARTOF(SRAM) + SIZEOF(SRAM))
		bank++;
		page = static_cast<uint8_t>(page - 0x20);
	}
	blocks.block_pointer().hi() = page;
	blocks.block_ptr_bank() = bank;
	// (x is read after the writes above, as the asm does)
	uint8_t x_hi = pos.x.hi(), x_lo = pos.x.lo();
	if (x) {
		x[0] = x_hi;
		x[1] = x_lo;
	}
	uint8_t column = block_coord(x_hi, x_lo);
	blocks.block_pointer().lo() = column;
	return {static_cast<uint16_t>(page << 8 | column), bank};
}

// each row of blocks is 2 rows of the BG map ($40 bytes), each column 2
// tiles, 16 columns wide
uint16_t block_bg_map_address(GB *gb, uint16_t ptr)
{
	uint16_t row = static_cast<uint16_t>((static_cast<uint8_t>((ptr >> 8) - 0xa0) << 6) & 0x3ff);
	uint16_t bg = static_cast<uint16_t>(((v0BGMap0 >> 8) << 8 | ((ptr & 0x0f) * 2)) + row);
	const state::Blocks blocks(gb);
	blocks.bg_pointer() = bg;
	return bg;
}

} // namespace wl3::home
