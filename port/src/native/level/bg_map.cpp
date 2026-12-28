// The BG map address of a place in the level (get_bg_ptr.asm)
#include "bg_map.hpp"
#include "../ram.hpp"

namespace wl3::level {

namespace {

uint16_t bg_ptr(Memory mem, uint16_t y, uint16_t x)
{
	const unsigned row = y >> 3 & (TILEMAP_HEIGHT - 1), column = x >> 3 & (TILEMAP_WIDTH - 1);
	const auto ptr = static_cast<uint16_t>(v0BGMap0 + row * TILEMAP_WIDTH + column);
	mem.bg_pointer() = ptr;
	return ptr;
}

} // namespace

uint16_t block_bg_ptr(GB *gb)
{
	const Memory mem(gb);
	return bg_ptr(mem, mem.block_y(), mem.block_x());
}

uint16_t wario_bg_ptr(GB *gb)
{
	const Memory mem(gb);
	return bg_ptr(mem, static_cast<uint16_t>(mem.wario_y() - 0x18), mem.wario_x());
}

} // namespace wl3::level

// hl = the address
PORT_EX(GetBlockBGPtr, 0, ALL_REGISTERS & ~(R_H | R_L)) { SET_HL(gb, wl3::level::block_bg_ptr(gb)); }
PORT_EX(GetWarioBGPtr, 0, ALL_REGISTERS & ~(R_H | R_L)) { SET_HL(gb, wl3::level::wario_bg_ptr(gb)); }

// unreferenced: a = the nybble for column l / 2 of the row at h
PORT_EX(Func_8eac, 0, ALL_REGISTERS & ~(R_A | R_H | R_L))
{
	const bool odd = gb->cpu.l & 1;
	gb->cpu.l = static_cast<uint8_t>((gb->cpu.l >> 1) + 0xb0);
	const uint8_t pair = wl3::Memory(gb)[REG_HL(gb)];
	gb->cpu.a = odd ? pair & 0x0f : pair >> 4;
}
