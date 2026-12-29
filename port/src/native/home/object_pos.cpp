// Places in the object map; see object_pos.hpp.
#include "object_pos.hpp"

namespace wl3::home {

namespace {

constexpr uint8_t SRAM_HI = 0xa0; // HIGH(STARTOF(SRAM))

} // namespace

ObjMapBlock obj_map_block(GB *gb, const Position &pos)
{
	const state::Object object(gb);
	// the y position's block, a page per 16 rows
	uint8_t row = static_cast<uint8_t>(((pos.y.hi() & 0x0f) << 4) + (pos.y.lo() >> 4) + SRAM_HI);
	object.spawn_block_y() = row;
	// the x position's block, two to a byte
	uint8_t x = static_cast<uint8_t>(((pos.x.hi() & 0x0f) << 4) + (pos.x.lo() >> 4));
	uint8_t parity = (x & 1) ^ 1;
	object.unused_object_parity() = parity;
	uint8_t col = static_cast<uint8_t>((x >> 1) + 0xb0);
	object.spawn_block_x() = col;
	return {row, col, parity};
}

void obj_map_block_to_hpos(GB *gb, ObjMapBlock block)
{
	const state::Blocks blocks(gb);
	const state::Object object(gb);
	uint8_t y = static_cast<uint8_t>(block.row - SRAM_HI);
	blocks.pos_y() = static_cast<uint16_t>(static_cast<uint8_t>((object.map_bank() - 1) * 2 + (y >> 4)) * 0x100u + ((y & 0x0f) << 4) + 0x10);
	uint8_t x = static_cast<uint8_t>((block.col - 0xb0) * 2);
	blocks.pos_x() = static_cast<uint16_t>((x >> 4) * 0x100u + ((x & 0x0f) << 4) + static_cast<uint8_t>((block.parity ^ 1) * 16 + 8));
}

uint8_t level_block_to_hpos(GB *gb, uint8_t h, uint8_t l)
{
	const state::Blocks blocks(gb);
	const state::Object object(gb);
	uint8_t y = static_cast<uint8_t>(h - SRAM_HI);
	blocks.pos_y() = static_cast<uint16_t>(static_cast<uint8_t>((blocks.block_ptr_bank() - 1) * 2 + (y >> 4)) * 0x100u + ((y & 0x0f) << 4) + 0x10);
	blocks.pos_x() = static_cast<uint16_t>((l >> 4) * 0x100u + ((l & 0x0f) << 4) + 0x08);
	uint8_t parity = (l & 1) ^ 1;
	object.unused_object_parity() = parity;
	return parity;
}

uint8_t level_col(uint8_t col, uint8_t parity)
{
	return static_cast<uint8_t>((col - 0xb0) * 2 + (parity ^ 1));
}

ObjMapBlock obj_map_col(GB *gb, uint8_t row, uint8_t l)
{
	const state::Object object(gb);
	const state::Blocks blocks(gb);
	object.map_bank() = blocks.block_ptr_bank();
	return {row, static_cast<uint8_t>((l >> 1) + 0xb0), static_cast<uint8_t>((l & 1) ^ 1)};
}

} // namespace wl3::home
