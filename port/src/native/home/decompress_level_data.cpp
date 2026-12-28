// A block's place in the level's block map and in the BG map (src/home/
// decompress_level_data.asm; loading the maps is level/map_loader.cpp's).
// The hooks leave the asm's registers for their register-level callers.
#include "level_map.hpp"

#include "../flags.hpp"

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
	Memory mem(gb);
	// the block map spans several SRAM banks of $20 pages each
	uint8_t y_hi = pos.y.hi(), y_lo = pos.y.lo();
	uint8_t page = static_cast<uint8_t>(block_coord(y_hi, y_lo) + (sLevelBlockObjectMap >> 8));
	uint8_t bank = BANK_sLevelBlockObjectMap;
	for (int i = 0; i < 2 && page >= 0xc0; i++) { // HIGH(STARTOF(SRAM) + SIZEOF(SRAM))
		bank++;
		page = static_cast<uint8_t>(page - 0x20);
	}
	mem.block_pointer().hi() = page;
	mem.block_ptr_bank() = bank;
	// (x is read after the writes above, as the asm does)
	uint8_t x_hi = pos.x.hi(), x_lo = pos.x.lo();
	if (x) {
		x[0] = x_hi;
		x[1] = x_lo;
	}
	uint8_t column = block_coord(x_hi, x_lo);
	mem.block_pointer().lo() = column;
	return {static_cast<uint16_t>(page << 8 | column), bank};
}

// each row of blocks is 2 rows of the BG map ($40 bytes), each column 2
// tiles, 16 columns wide
uint16_t block_bg_map_address(GB *gb, uint16_t ptr)
{
	uint16_t row = static_cast<uint16_t>((static_cast<uint8_t>((ptr >> 8) - 0xa0) << 6) & 0x3ff);
	uint16_t bg = static_cast<uint16_t>(((v0BGMap0 >> 8) << 8 | ((ptr & 0x0f) * 2)) + row);
	Memory mem(gb);
	mem.bg_pointer() = bg;
	return bg;
}

} // namespace wl3::home

using namespace wl3::home;

// hl = the block pointer; a = h, b = the bank, d = x's high byte and f
// as the x block's add
PORT(GetBlockPtr)
{
	uint8_t x[2];
	BlockPtr block = block_ptr(gb, wl3::position_at(gb, REG_HL(gb)), x);
	uint8_t x_hi = x[0], x_lo = x[1];
	CPU &cpu = gb->cpu;
	SET_HL(gb, block.ptr);
	cpu.a = static_cast<uint8_t>(block.ptr >> 8);
	cpu.b = block.bank;
	cpu.d = x_hi;
	cpu.f = wl3::flags::add(static_cast<uint8_t>((x_hi & 0x0f) << 4), x_lo >> 4);
}

// hl = the BG map address, a = l, de = the row's offset, f as add hl, de's
// (z from add a)
PORT(GetBlockPtrBGMapAddress)
{
	uint16_t ptr = REG_HL(gb);
	uint16_t bg = block_bg_map_address(gb, ptr);
	uint16_t row = static_cast<uint16_t>((static_cast<uint8_t>((ptr >> 8) - 0xa0) << 6) & 0x3ff);
	uint8_t column = static_cast<uint8_t>((ptr & 0x0f) * 2);
	CPU &cpu = gb->cpu;
	uint16_t base = static_cast<uint16_t>((v0BGMap0 & 0xff00) | column);
	cpu.f = static_cast<uint8_t>(wl3::flags::z(column) | ((base & 0xfff) + (row & 0xfff) > 0xfff ? FLAG_H : 0)
		| (base + row > 0xffff ? FLAG_C : 0));
	SET_DE(gb, row);
	SET_HL(gb, bg);
	cpu.a = static_cast<uint8_t>(bg);
}
