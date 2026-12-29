// The tests' entry points into home/memory.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/memory.cpp"
#include "hook.hpp"

namespace {

using namespace wl3::home;

// The flags the asm's final dec b leaves: z and n, carry kept.
uint8_t dec_b_flags(GB *gb)
{
	return static_cast<uint8_t>((gb->cpu.f & FLAG_C) | FLAG_Z | FLAG_N);
}

// a b count (0 is 256) or a bc count (0 is 65536)
uint32_t b_count(GB *gb)
{
	return gb->cpu.b ? gb->cpu.b : 0x100;
}

uint32_t bc_count(GB *gb)
{
	uint16_t bc = REG_BC(gb);
	return bc ? bc : 0x10000;
}

// hl and de after copying n bytes
void copied(GB *gb, uint16_t hl, uint16_t de, uint32_t n)
{
	SET_HL(gb, static_cast<uint16_t>(hl + n));
	SET_DE(gb, static_cast<uint16_t>(de + n));
}

void decompressed(GB *gb, const DecompressEnd &end)
{
	SET_HL(gb, end.src);
	SET_BC(gb, static_cast<uint16_t>(REG_BC(gb) + end.size));
	if (end.any)
		gb->cpu.d = 0;
	if (end.last_fill >= 0)
		gb->cpu.e = static_cast<uint8_t>(end.last_fill);
}

} // namespace

PORT_EX(WriteAToHL_BTimes, 0, 0)
{
	uint16_t hl = REG_HL(gb);
	uint32_t n = b_count(gb);
	fill(gb, hl, gb->cpu.a, n);
	SET_HL(gb, static_cast<uint16_t>(hl + n));
	gb->cpu.b = 0;
	gb->cpu.f = dec_b_flags(gb);
}

PORT_EX(WriteAToHL_BCTimes, 0, 0)
{
	uint16_t hl = REG_HL(gb);
	uint32_t n = bc_count(gb);
	fill(gb, hl, gb->cpu.a, n);
	SET_HL(gb, static_cast<uint16_t>(hl + n));
	SET_BC(gb, 0);
	gb->cpu.f = dec_b_flags(gb); // push af / pop af keep the entry carry
}

PORT_EX(CopyHLToDE_BC, 0, 0)
{
	uint16_t hl = REG_HL(gb), de = REG_DE(gb);
	uint32_t n = bc_count(gb);
	gb->cpu.a = copy(gb, hl, de, n);
	copied(gb, hl, de, n);
	SET_BC(gb, 0);
	gb->cpu.f = FLAG_Z | FLAG_N; // and a clears carry
}

PORT_EX(CopyHLToDE, 0, 0)
{
	uint16_t hl = REG_HL(gb), de = REG_DE(gb);
	uint32_t n = b_count(gb);
	gb->cpu.a = copy(gb, hl, de, n);
	copied(gb, hl, de, n);
	gb->cpu.b = 0;
	gb->cpu.f = dec_b_flags(gb);
}

// FarCopyHLToDE_BC and FarCopyHLToDE_BC2 differ only in their loops; both
// pop the entry's af (a = the bank they came from, the entry's flags)
// before switching back.
static void far_copy_regs(GB *gb)
{
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	uint16_t hl = REG_HL(gb), de = REG_DE(gb);
	uint32_t n = bc_count(gb);
	far_copy(gb, hl, de, n);
	copied(gb, hl, de, n);
	SET_BC(gb, 0);
	gb->cpu.a = bank;
}

PORT_EX(FarCopyHLToDE_BC, 0, 0)
{
	far_copy_regs(gb);
}

PORT_EX(FarCopyHLToDE_BC2, 0, 0)
{
	far_copy_regs(gb);
}

PORT_EX(Decompress, 0, 0)
{
	decompressed(gb, decompress(gb, wl3::RomPtr::mapped(gb, REG_HL(gb)), REG_BC(gb)));
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z | FLAG_H; // and a
}

PORT_EX(FarDecompress, 0, 0)
{
	uint8_t bank = wl3::state::Game(gb).rom_bank();
	decompressed(gb, far_decompress(gb, REG_HL(gb), REG_BC(gb)));
	gb->cpu.a = bank; // pop af: the entry's flags too
}

PORT_EX(ClearVirtualOAM, 0, 0)
{
	clear_virtual_oam(gb);
	SET_HL(gb, wVirtualOAM + OAM_SIZE);
	gb->cpu.b = 0;
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z; // xor a
}

PORT_EX(ClearUnusedVirtualOAM, 0, 0)
{
	uint8_t used = wl3::state::Sprites(gb).virtual_oam_byte_size();
	int sprites = clear_unused_virtual_oam(gb);
	SET_HL(gb, static_cast<uint16_t>(((wVirtualOAM & 0xff00) | used) + sprites * 4));
	if (sprites)
		gb->cpu.b = 0;
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z; // xor a
}

// FillBGMap0 with a, and the two that jump to it with their value
static void fill_bg_map0_regs(GB *gb)
{
	uint8_t value = gb->cpu.a;
	fill_bg_map0(gb, value);
	gb->cpu.d = value;
	gb->cpu.a = value;
	SET_HL(gb, v0BGMap1);
	SET_BC(gb, 0);
	gb->cpu.f = FLAG_Z | FLAG_N; // the second fill's dec b, after xor a
}

PORT_EX(FillBGMap0, 0, 0)
{
	fill_bg_map0_regs(gb);
}

PORT_EX(FillBGMap0_With7f, 0, 0)
{
	gb->cpu.a = 0x7f;
	fill_bg_map0_regs(gb);
}

PORT_EX(ClearBGMap0, 0, 0)
{
	gb->cpu.a = 0xff;
	fill_bg_map0_regs(gb);
}

PORT_EX(ClearBGMap1, 0, 0)
{
	clear_bg_map1(gb);
	gb->cpu.a = 0xff;
	SET_HL(gb, v0End);
	SET_BC(gb, 0);
	gb->cpu.f = dec_b_flags(gb);
}

PORT_EX(ClearVRAM, 0, 0)
{
	clear_vram(gb);
	gb->cpu.a = 0;
	if (!wl3::state::Game(gb).cgb()) {
		gb->cpu.f = FLAG_Z | FLAG_H; // and a
		return;
	}
	SET_HL(gb, 0xa000);
	SET_BC(gb, 0);
	gb->cpu.f = FLAG_Z | FLAG_N; // the fill's dec b, after xor a
}

PORT_EX(ClearWRAM, 0, 0)
{
	clear_wram(gb);
	gb->cpu.e = 8;
	SET_HL(gb, 0xe000);
	SET_BC(gb, 0);
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z; // xor a
}

PORT_EX(DisableLCD, 0, 0)
{
	uint8_t lcdc = wl3::Memory(gb)[rLCDC];
	if (!disable_lcd(gb)) {
		gb->cpu.a = lcdc;
		gb->cpu.f = static_cast<uint8_t>((gb->cpu.f & FLAG_C) | FLAG_Z | FLAG_H); // bit
		return;
	}
	gb->cpu.a = wl3::state::Game(gb).temp_ie();
	gb->cpu.f = FLAG_Z; // xor a
}
