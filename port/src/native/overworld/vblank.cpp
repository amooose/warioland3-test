// overworld/vblank (src/engine/overworld/vblank.asm): setting the
// overworld's V-Blank functions, and the functions themselves.
#include "../native.hpp"
#include "../home/ow.hpp"
#include "../home/memory.hpp"
#include "overworld.hpp"

namespace wl3::overworld {

void set_vblank_overworld(GB *gb)
{
	home::copy(gb, ROM(gb, VBlank_Overworld) + 0x0c, wVBlankFunc, ADDR_VBlank_OWScene - (ADDR_VBlank_Overworld + 0x0c));
}

void set_vblank_ow_scene(GB *gb)
{
	home::copy(gb, ROM(gb, VBlank_OWScene) + 0x0c, wVBlankFunc,
		ADDR_UnreferencedOpenTreasureCollection - (ADDR_VBlank_OWScene + 0x0c));
}

namespace {

// The overworld's V-Blank functions, as copied to wVBlankFunc (see
// ram_code.c): plain C++ over memory. Their calls return to base + n, the
// block's start wherever it runs from. They end in hTransferVirtualOAM,
// which takes a (wVirtualOAM's page) and returns into the V-Blank
// handler's pops.
class OverworldVblank {
public:
	explicit OverworldVblank(GB *gb) : gb_(gb), mem_(gb) {}

	void overworld(); // VBlank_Overworld.Func
	void ow_scene(); // VBlank_OWScene.Func

private:
	void switch_bank(uint8_t bank)
	{
		if (!gb_switches_banks(gb_))
			return;
		mem_.rom_bank() = bank;
		mem_[rROMB0 + 0x100] = bank;
	}
	// fn with bank mapped (ld a, [wROMBank] / push af / ld a, b /
	// bankswitch ... pop af / bankswitch)
	template <class F>
	void in_bank(uint8_t bank, F fn)
	{
		uint8_t rom = mem_.rom_bank();
		switch_bank(bank);
		fn();
		switch_bank(rom);
	}
	void hdma_from(uint8_t bank, uint16_t params);
	void hdma_15_rows(uint16_t src, uint16_t dest);
	void transfer_oam()
	{
		gb_->cpu.a = static_cast<uint8_t>(wVirtualOAM >> 8);
		gb_tail_jump(gb_, hTransferVirtualOAM);
	}

	GB *gb_;
	Memory mem_;
};

// the HDMA whose 5 parameters are at params (a ROM source in bank), the
// first cleared
void OverworldVblank::hdma_from(uint8_t bank, uint16_t params)
{
	home::vram_dma_from(gb_, bank, params);
	mem_[params] = 0;
}

// the scroll and window; the sprites' update (Func_1d8c2c); wPalConfig1;
// the HDMAs at wHDMA (from wHDMABank) and w2d0b5 (to VRAM1)
void OverworldVblank::overworld()
{
	mem_[rWBK] = 0x02; // BANK("WRAM2")
	mem_[rSCY] = mem_.scy();
	mem_[rSCX] = mem_.scx();
	mem_[rWY] = mem_.wy();
	mem_[rWX] = static_cast<uint8_t>(mem_.wx() + WX_OFS);
	in_bank(BANK_Func_1d8c2c, [&] { update_ow_tilemap_vdma(gb_); });
	if (mem_.pal_config1())
		home::apply_pal_config(gb_, wPalConfig1);
	uint8_t bank = mem_.hdma_bank();
	in_bank(bank, [&] {
		if (mem_.hdma())
			hdma_from(bank, wHDMA);
		if (mem_.unk_2d0b5()) {
			mem_[rVBK] = 0x01; // BANK("VRAM1")
			hdma_from(bank, w2d0b5);
		}
	});
	mem_[rVBK] = 0;
	transfer_oam();
}

// a 15-row HDMA from src to dest
void OverworldVblank::hdma_15_rows(uint16_t src, uint16_t dest)
{
	home::vram_dma(gb_, static_cast<uint16_t>(src & 0xff00), static_cast<uint16_t>((dest & 0xff00) - 0x8000), 15 * 2 - 1); // 15 dma_rows
}

// the scroll; a pending tilemap and attribute map update; the HDMA in
// w2d0b5 (from wHDMABank); the sprites' update; the palette configs
void OverworldVblank::ow_scene()
{
	mem_[rWBK] = 0x02;
	mem_[rSCY] = mem_.scy();
	mem_[rSCX] = mem_.scx();
	if (mem_.ow_pending_tile_update()) {
		hdma_15_rows(wTilemap, v0BGMap0);
		mem_[rVBK] = 0x01; // BANK("VRAM1")
		hdma_15_rows(wAttrmap, v1BGMap0);
		mem_.ow_pending_tile_update() = 0;
	}
	if (uint8_t bank = mem_.hdma_bank())
		in_bank(bank, [&] { home::start_hdma(gb_, bank); });
	mem_[rVBK] = 0;
	in_bank(BANK_Func_1d8c2c, [&] { update_ow_tilemap_vdma(gb_); });
	in_bank(BANK_ApplyPalConfig1, [&] {
		if (mem_.pal_config1_register())
			home::apply_pal_config(gb_, wPalConfig1);
		if (mem_.pal_config2())
			home::apply_pal_config(gb_, wPalConfig2);
	});
	transfer_oam();
}

} // namespace

} // namespace wl3::overworld

using wl3::overworld::OverworldVblank;

PORT_LOCAL_EX(VBlank_Overworld, Func, 0, ALL_REGISTERS & ~R_A) { OverworldVblank(gb).overworld(); }
PORT_LOCAL_EX(VBlank_OWScene, Func, 0, ALL_REGISTERS & ~R_A) { OverworldVblank(gb).ow_scene(); }

// Only C++ modules set these now.
PORT_COVERED(VBlank_Overworld);
PORT_COVERED(VBlank_OWScene);
