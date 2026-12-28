// Filling, copying and decompressing memory (src/home/copy.asm,
// clear_memory.asm, decompress.asm, far_decompress.asm).
#pragma once

#include "../native.hpp"
#include "../structs.hpp"

namespace wl3::home {

void fill(GB *gb, Place dest, uint8_t value, uint32_t count); // WriteAToHL_BCTimes
// CopyHLToDE_BC; returns the last byte copied
uint8_t copy(GB *gb, Source src, Place dest, uint32_t count);
// FarCopyHLToDE_BC(2): from the ROM bank in wTempBank
void far_copy(GB *gb, uint16_t src, Place dest, uint32_t count);

// Decompress: commands up to a 0 one, each a run of a byte (under $80:
// the count, then the byte) or literal bytes (from $80: the count in the
// low 7 bits, 0 being 256). Returns where both ends stopped.
struct DecompressEnd {
	uint16_t src;
	uint16_t size; // written
	bool any;      // a command ran (the asm leaves d = 0)
	int last_fill; // the last run's byte (the asm leaves it in e), or -1
};
DecompressEnd decompress(GB *gb, RomPtr src, Place dest);
DecompressEnd far_decompress(GB *gb, uint16_t src, Place dest); // FarDecompress: wTempBank

void clear_virtual_oam(GB *gb); // ClearVirtualOAM
// ClearUnusedVirtualOAM; returns the sprites it cleared (b's count)
int clear_unused_virtual_oam(GB *gb);
void fill_bg_map0(GB *gb, uint8_t value); // FillBGMap0: VRAM0's with value, VRAM1's with 0
void clear_bg_map1(GB *gb); // ClearBGMap1

void clear_vram(GB *gb); // ClearVRAM (only on CGB)
void clear_wram(GB *gb); // ClearWRAM: banks 1 to 7
// DisableLCD: waits for V-Blank (once LY passes it); false if the LCD was
// already off
bool disable_lcd(GB *gb);

// idles for the given cycles, if time flows
void idle(GB *gb, int cycles);

// The saved memory's bank that's read and written from here on
void use_sram(GB *gb, uint8_t bank);

// A VRAM DMA from ROM (src's bank, whatever is mapped) or RAM to dest, in
// the half of video memory in use; len is in $10-byte blocks, less one
void vram_dma(GB *gb, RomPtr src, uint16_t dest, uint8_t len);
void vram_dma(GB *gb, const uint8_t *state, uint16_t dest, uint8_t len);
void set_vram_dma(GB *gb, uint16_t src, uint16_t dest); // where the next goes
// The one dma says; a ROM source is in bank
void vram_dma_from(GB *gb, uint8_t bank, const HdmaConfig &dma);

// No V-Blank interrupt until the end of the scope
class WithoutInterrupts {
public:
	explicit WithoutInterrupts(GB *gb) : gb_(gb)
	{
		gb->cpu.ime = false;
		gb->cpu.ime_delay = 0;
	}
	~WithoutInterrupts()
	{
		gb_->cpu.ime = true;
		gb_->cpu.ime_delay = 0;
	}
	WithoutInterrupts(const WithoutInterrupts &) = delete;
	WithoutInterrupts &operator=(const WithoutInterrupts &) = delete;

private:
	GB *gb_;
};

} // namespace wl3::home
