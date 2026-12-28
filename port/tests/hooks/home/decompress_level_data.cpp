// The tests' entry points into home/decompress_level_data.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/decompress_level_data.cpp"
#include "flags.hpp"
#include "hook.hpp"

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
