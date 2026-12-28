// The tests' entry points into level/bg_map.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/bg_map.cpp"
#include "hook.hpp"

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
