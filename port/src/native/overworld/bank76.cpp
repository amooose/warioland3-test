// overworld/bank76 (src/engine/overworld/bank76.asm) as plain C++: called
// from the overworld's V-Blank functions (C++), which read no register
// after it. The animations are in overworld/animations.cpp.
#include "../native.hpp"
#include "../routines.hpp"
#include "overworld.hpp"

namespace wl3::overworld {

namespace {

constexpr uint16_t TILEMAP_ROWS = wTilemap + 0x24 * TILE_SIZE;

} // namespace

void update_ow_tilemap_vdma(GB *gb)
{
	Memory mem(gb);
	mem[rVBK] = 1; // BANK("VRAM1")
	home::vram_dma(gb, TILEMAP_ROWS, 0x1700, 0x0b);
	if (uint8_t hi = mem.unk_2d044().hi()) // a source in this routine's bank
		home::vram_dma(gb, RomPtr(gb, BANK_Func_1d8c2c, static_cast<uint16_t>(hi << 8 | mem.unk_2d044().lo())), 0x0ec0, 0x13);
	mem[rVBK] = 0;
}

} // namespace wl3::overworld

PORT_EX(Func_1d8c2c, 0, ALL_REGISTERS) { wl3::overworld::update_ow_tilemap_vdma(gb); }
