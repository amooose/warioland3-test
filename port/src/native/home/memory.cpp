// Home's memory routines; see memory.hpp.
#include "memory.hpp"
#include "assets/store.hpp"

namespace wl3::home {

void bankswitch(GB *gb, uint8_t bank, uint16_t home_routine)
{
	if (!gb_switches_banks(gb))
		return;
	uint16_t pc = gb->cpu.pc;
	gb->cpu.pc = home_routine;
	Memory mem(gb);
	mem.rom_bank() = bank;
	mem[rROMB0 + 0x100] = bank;
	gb->cpu.pc = pc;
}

namespace {

void set_vram_dma(GB *gb, uint16_t src, uint16_t dest)
{
	Memory mem(gb);
	mem[rVDMA_SRC_HIGH] = static_cast<uint8_t>(src >> 8);
	mem[rVDMA_SRC_LOW] = static_cast<uint8_t>(src);
	mem[rVDMA_DEST_HIGH] = static_cast<uint8_t>(dest >> 8);
	mem[rVDMA_DEST_LOW] = static_cast<uint8_t>(dest);
}

} // namespace

void vram_dma(GB *gb, RomPtr src, uint16_t dest, uint8_t len)
{
	set_vram_dma(gb, src.addr(), dest);
	gb_vram_dma(gb, src.bank(), len);
}

void vram_dma(GB *gb, const uint8_t *state, uint16_t dest, uint8_t len)
{
	set_vram_dma(gb, GameState(gb).address(state), dest);
	gb_vram_dma_ram(gb, static_cast<int>((state - gb->wram[0]) / 0x1000), len);
}

void vram_dma_from(GB *gb, uint8_t bank, const HdmaConfig &dma)
{
	if (dma.source() < 0xd000) {
		vram_dma(gb, RomPtr(gb, bank, dma.source()), dma.dest(), dma.mode());
		return;
	}
	set_vram_dma(gb, dma.source(), dma.dest());
	gb_vram_dma_ram(gb, 2, dma.mode()); // the tile buffers, where the configs are
}

void idle(GB *gb, int cycles)
{
	if (!gb->no_tick)
		gb_tick(gb, cycles);
}

void fill(GB *gb, Place dest, uint8_t value, uint32_t count)
{
	for (uint32_t i = 0; i < count; i++)
		dest.write(gb, i, value);
}

uint8_t copy(GB *gb, Source src, Place dest, uint32_t count)
{
	uint8_t last = 0;
	for (uint32_t i = 0; i < count; i++)
		dest.write(gb, i, last = src.read(gb, i));
	return last;
}

void far_copy(GB *gb, uint16_t src, Place dest, uint32_t count)
{
	Memory mem(gb);
	uint8_t bank = mem.rom_bank();
	bankswitch(gb, mem.temp_bank(), ADDR_FarCopyHLToDE_BC2);
	copy(gb, RomPtr(gb, mem.temp_bank(), src), dest, count);
	bankswitch(gb, bank, ADDR_FarCopyHLToDE_BC2);
}

DecompressEnd decompress(GB *gb, RomPtr src, Place dest)
{
	DecompressEnd end = {0, 0, false, -1};
	uint32_t at = 0;
	if (const auto *data = assets::unpacked(gb, src.bank(), src.addr())) {
		for (uint8_t v : *data)
			dest.write(gb, at++, v);
		end.any = at != 0;
		end.size = static_cast<uint16_t>(at);
		return end;
	}
	auto next = [&] {
		uint8_t v = *src;
		++src;
		return v;
	};
	while (uint8_t cmd = next()) {
		if (cmd & 0x80) {
			int n = (cmd & 0x7f) ? (cmd & 0x7f) : 256;
			while (n--)
				dest.write(gb, at++, next());
		} else {
			uint8_t value = next();
			while (cmd--)
				dest.write(gb, at++, value);
			end.last_fill = value;
		}
		end.any = true;
	}
	end.src = src.addr();
	end.size = static_cast<uint16_t>(at);
	return end;
}

DecompressEnd far_decompress(GB *gb, uint16_t src, Place dest)
{
	Memory mem(gb);
	uint8_t bank = mem.rom_bank();
	bankswitch(gb, mem.temp_bank(), ADDR_FarDecompress);
	DecompressEnd end = decompress(gb, RomPtr(gb, mem.temp_bank(), src), dest);
	bankswitch(gb, bank, ADDR_FarDecompress);
	return end;
}

void clear_virtual_oam(GB *gb)
{
	Memory mem(gb);
	fill(gb, &mem.virtual_oam(), 0, OAM_SIZE);
	mem.virtual_oam_byte_size() = 0;
}

// A sprite at a time. As in the asm, a remainder under 4 would clear 256
// sprites; it never happens, sprites being added 4 bytes at a time.
int clear_unused_virtual_oam(GB *gb)
{
	Memory mem(gb);
	uint8_t used = mem.virtual_oam_byte_size();
	int sprites = 0;
	if (used < OAM_SIZE) {
		sprites = (OAM_SIZE - used) >> 2;
		if (!sprites)
			sprites = 256;
		fill(gb, &mem.virtual_oam() + used, 0, static_cast<uint32_t>(sprites * 4));
	}
	mem.virtual_oam_byte_size() = 0;
	return sprites;
}

void fill_bg_map0(GB *gb, uint8_t value)
{
	Memory mem(gb);
	mem[rVBK] = BANK_v1BGMap0;
	fill(gb, v1BGMap0, 0, v1BGMap1 - v1BGMap0);
	mem[rVBK] = 0;
	fill(gb, v0BGMap0, value, v0BGMap1 - v0BGMap0);
}

void clear_bg_map1(GB *gb)
{
	fill(gb, v0BGMap1, 0xff, v0End - v0BGMap1);
}

void clear_vram(GB *gb)
{
	Memory mem(gb);
	if (!mem.cgb())
		return;
	mem[rVBK] = BANK_v1Tiles0;
	fill(gb, 0x8000, 0, 0x2000);
	mem[rVBK] = 0;
	fill(gb, 0x8000, 0, 0x2000);
}

void clear_wram(GB *gb)
{
	Memory mem(gb);
	for (uint8_t bank = 1; bank < 8; bank++) {
		map_wram(gb, bank);
		fill(gb, gb->wram[bank], 0, 0x1000);
	}
	map_wram(gb, 0);
}

// The hardware only lets the LCD off during V-Blank.
bool disable_lcd(GB *gb)
{
	Memory mem(gb);
	if (!(mem[rLCDC] & LCDC_ON))
		return false;
	uint8_t ie = mem[rIE];
	mem.temp_ie() = ie;
	mem[rIE] = static_cast<uint8_t>(ie & ~IE_VBLANK);
	while (mem[rLY] != LY_VBLANK + 1)
		idle(gb, 32);
	mem[rLCDC] = static_cast<uint8_t>(mem[rLCDC] & ~LCDC_ON);
	mem[rIF] = 0;
	mem[rIE] = mem.temp_ie();
	return true;
}

} // namespace wl3::home
