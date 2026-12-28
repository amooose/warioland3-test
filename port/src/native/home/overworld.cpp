// Home's overworld helpers (src/home/overworld.asm): pointer tables, an
// OW object's movement, its tile in wTilemap, the level names' and the
// HDMA's parameters, the BG map and palette configs. See ow.hpp.
#include "ow.hpp"

#include "memory.hpp"

namespace wl3::home {

uint8_t *ow_map_tile(GB *gb, uint8_t y_pos, uint8_t x_pos)
{
	Memory mem(gb);
	uint8_t y = y_pos & 0xf8;
	uint8_t rows = static_cast<uint8_t>(y << 2 | y >> 6); // rlca / rlca: y / 8 * 32
	uint8_t x = x_pos & 0xf8;
	x = static_cast<uint8_t>(x << 1 | x >> 7); // rlca
	x = static_cast<uint8_t>(x << 4 | x >> 4); // swap: x / 8
	uint8_t lo = static_cast<uint8_t>(x + (rows & 0xf0));
	mem.ow_tilemap_ptr().lo() = lo;
	uint8_t *tile = mem.map_tiles() + ((rows & 0x0f) << 8 | lo);
	mem.ow_tilemap_ptr().hi() = static_cast<uint8_t>(mem.address(tile) >> 8);
	return tile;
}

uint16_t load_level_name(GB *gb, uint8_t side, uint8_t index)
{
	Memory mem(gb);
	mem.hdma_bank() = static_cast<uint8_t>(BANK_LevelNamesJPGfx + mem.language());
	mem.hdma() = 0;
	uint8_t side_hi = static_cast<uint8_t>(side << 4 | side >> 4); // swap: *$10
	uint16_t src = static_cast<uint16_t>(ADDR_LevelNamesJPGfx + (side_hi << 8)); // aka LevelNamesENGfx
	src = static_cast<uint16_t>(src + (static_cast<uint8_t>(index * 2) << 8));
	mem.name_hdma().set(src, 0x1500, 32 - 1); // 32 dma_tiles
	return src;
}

void start_hdma(GB *gb, uint8_t bank)
{
	Memory mem(gb);
	mem[rVBK] = BANK_v1Tiles0; // BANK("VRAM1")
	vram_dma_from(gb, bank, mem.name_hdma());
	mem.hdma_bank() = 0;
}

void load_far_bg_map(GB *gb, uint8_t bank, uint16_t src)
{
	Memory mem(gb);
	uint8_t rom = mem.rom_bank();
	bankswitch(gb, bank, ADDR_LoadFarBGMap);
	copy(gb, RomPtr(gb, bank, src), v0BGMap0, 18 * TILEMAP_WIDTH);
	bankswitch(gb, rom, ADDR_LoadFarBGMap);
}

PalConfigEnd apply_pal_config(GB *gb, const PalConfig &pals)
{
	Memory mem(gb);
	uint8_t reg = pals.reg();
	pals.reg() = 0;
	mem[static_cast<uint16_t>(0xff00 | reg)] = pals.index();
	uint8_t data = static_cast<uint8_t>(reg + 1);
	int blocks = pals.number() ? pals.number() : 256;
	uint16_t src = pals.source();
	uint8_t last = 0;
	for (int i = 0; i < blocks * 8; i++)
		mem[static_cast<uint16_t>(0xff00 | data)] = last = mem.pointed(src++, 2);
	return {src, data, last};
}

OWMovement apply_ow_movement(GB *gb, const SceneObject &obj, uint16_t table, bool mirrored, int code_bank)
{
	Memory mem = Memory::in(gb, code_bank);
	uint8_t &counter = obj.unk7(); // indexes the table's (y, x) offsets
	uint16_t entry = static_cast<uint16_t>(table + counter * 2);
	counter++;
	uint8_t dy = mem[entry], dx = mem[entry + 1];
	obj.y() += dy;
	obj.x() = static_cast<uint8_t>(mirrored ? obj.x() - dx : obj.x() + dx);
	OWMovement end = {static_cast<uint16_t>(entry + 2), dy, dx, 0, false};
	end.next = mem[end.entry];
	if (end.next == 0x80) { // the end
		counter = 0;
		end.finished = true;
	}
	return end;
}

} // namespace wl3::home
