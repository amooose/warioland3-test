// The overworld's V-Blank functions (vblank.asm and each bank's own). The
// original copies one to wVBlankFunc and runs it there each frame; each
// ends with the sprites' transfer.
#include "overworld.hpp"
#include "../home/memory.hpp"
#include "../home/vblank.hpp"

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

void set_vblank_cutscene(GB *gb) { home::copy(gb, ROM(gb, VBlank_Cutscene) + 0x0c, wVBlankFunc, 0x51); }

// Clouds' and sea's tiles, and the tilemap rows under the top bar
void update_ow_tilemap_vdma(GB *gb)
{
	constexpr uint16_t TILEMAP_ROWS = wTilemap + 0x24 * TILE_SIZE;
	Memory mem(gb);
	mem[rVBK] = 1;
	home::vram_dma(gb, TILEMAP_ROWS, 0x1700, 0x0b);
	if (uint8_t hi = mem.unk_2d044().hi()) // a source in this routine's bank
		home::vram_dma(gb, RomPtr(gb, BANK_Func_1d8c2c, static_cast<uint16_t>(hi << 8 | mem.unk_2d044().lo())), 0x0ec0, 0x13);
	mem[rVBK] = 0;
}

namespace {

class VBlank : public home::VBlankFunction {
public:
	explicit VBlank(GB *gb) : VBlankFunction(gb), routines_(gb) {}

	void overworld(); // the map
	void ow_scene(); // a scene on it
	void palette_transition(); // between day and night
	void cutscene();
	void prologue_epilogue(); // and the temple
	void golf_building();
	void treasure_collection();
	void best_times();

private:
	void scroll()
	{
		mem_[rWBK] = 0x02; // BANK("WRAM2")
		VBlankFunction::scroll();
	}
	void place_window()
	{
		mem_[rWY] = mem_.wy();
		mem_[rWX] = static_cast<uint8_t>(mem_.wx() + WX_OFS);
	}
	void flip_lcdc_flags()
	{
		if (uint8_t flip = mem_.lcdc_flags_to_flip()) {
			mem_[rLCDC] = static_cast<uint8_t>(mem_[rLCDC] ^ flip);
			mem_.lcdc_flags_to_flip() = 0;
		}
	}
	void apply_pal_configs()
	{
		if (mem_.pal_config1())
			home::apply_pal_config(gb_, wPalConfig1);
		if (mem_.pal_config2())
			home::apply_pal_config(gb_, wPalConfig2);
	}
	void update_tilemap()
	{
		in_bank(BANK_Func_1d8c2c, [&] { update_ow_tilemap_vdma(gb_); });
	}
	void write_pending_char();
	void transfer_oam()
	{
		mem_[rVBK] = 0;
		transfer_sprites();
	}

	enum VramBank { ITS_OWN, AS_IT_IS }; // wHDMADestVRAMBank, or the one mapped
	void pending_hdma(VramBank vram_bank);
	void hdma_from(uint8_t bank, uint16_t params);
	void copy_15_rows(uint16_t src, uint16_t dest);

	template <class F>
	void in_bank(uint8_t bank, F fn)
	{
		const uint8_t mapped = mem_.rom_bank();
		routines_.switch_bank(bank);
		fn();
		routines_.switch_bank(mapped);
	}

	Routines routines_;
};

// The HDMA whose 5 parameters are at params (its source in bank), done once
void VBlank::hdma_from(uint8_t bank, uint16_t params)
{
	home::vram_dma_from(gb_, bank, params);
	mem_[params] = 0;
}

void VBlank::pending_hdma(VramBank vram_bank)
{
	const uint8_t bank = mem_.hdma_bank();
	if (!bank)
		return;
	mem_.hdma_bank() = 0;
	in_bank(bank, [&] {
		if (vram_bank == ITS_OWN)
			mem_[rVBK] = mem_.hdma_dest_vram_bank();
		home::vram_dma_from(gb_, bank, wHDMA);
	});
}

void VBlank::copy_15_rows(uint16_t src, uint16_t dest)
{
	home::vram_dma(gb_, static_cast<uint16_t>(src & 0xff00), static_cast<uint16_t>((dest & 0xff00) - 0x8000), 15 * 2 - 1);
}

void VBlank::overworld()
{
	scroll();
	place_window();
	update_tilemap();
	if (mem_.pal_config1())
		home::apply_pal_config(gb_, wPalConfig1);
	const uint8_t bank = mem_.hdma_bank();
	in_bank(bank, [&] {
		if (mem_.hdma())
			hdma_from(bank, wHDMA);
		if (mem_.unk_2d0b5()) {
			mem_[rVBK] = 1;
			hdma_from(bank, w2d0b5);
		}
	});
	transfer_oam();
}

void VBlank::ow_scene()
{
	scroll();
	if (mem_.ow_pending_tile_update()) {
		copy_15_rows(wTilemap, v0BGMap0);
		mem_[rVBK] = 1;
		copy_15_rows(wAttrmap, v1BGMap0);
		mem_.ow_pending_tile_update() = 0;
	}
	if (const uint8_t bank = mem_.hdma_bank())
		in_bank(bank, [&] { home::start_hdma(gb_, bank); });
	mem_[rVBK] = 0;
	update_tilemap();
	in_bank(BANK_ApplyPalConfig1, [&] { apply_pal_configs(); });
	transfer_oam();
}

void VBlank::palette_transition()
{
	scroll();
	place_window();
	update_tilemap();
	mem_[rBGPI] = BGPI_AUTOINC | 0;
	for (int i = 0; i < 8 * PAL_SIZE; i++)
		mem_[rBGPD] = mem_[static_cast<uint16_t>(wTempBGPals + i)];
	transfer_oam();
}

void VBlank::cutscene()
{
	scroll();
	mem_[rWY] = mem_.cutscene_wy();
	mem_[rWX] = mem_.cutscene_wx();
	flip_lcdc_flags();
	in_bank(BANK_ApplyPalConfig1, [&] { apply_pal_configs(); });
	transfer_oam();
}

// The text box's next character (SceneCommon)
void VBlank::write_pending_char()
{
	const uint8_t lo = mem_.pending_char_dest().lo();
	if (!lo)
		return;
	mem_.pending_char_dest().lo() = 0;
	const auto dest = static_cast<uint16_t>(mem_.pending_char_dest().hi() << 8 | lo);
	mem_[dest] = mem_[wPendingCharTile];
	mem_[rVBK] = 1;
	mem_[dest] = mem_[wPendingCharAttr];
}

void VBlank::prologue_epilogue()
{
	scroll();
	pending_hdma(ITS_OWN);
	write_pending_char();
	mem_[rVBK] = 0;
	apply_pal_configs();
	flip_lcdc_flags();
	transfer_oam();
}

void VBlank::golf_building()
{
	scroll();
	pending_hdma(AS_IT_IS);
	transfer_oam();
}

void VBlank::treasure_collection()
{
	scroll();
	transfer_oam();
}

void VBlank::best_times()
{
	scroll();
	transfer_oam();
}

} // namespace

} // namespace wl3::overworld

using wl3::overworld::set_vblank_cutscene;
using wl3::overworld::update_ow_tilemap_vdma;

using wl3::overworld::VBlank;

// Each leaves a, wVirtualOAM's page, for the sprites' transfer
PORT_LOCAL_EX(VBlank_Overworld, Func, 0, ALL_REGISTERS) { VBlank(gb).overworld(); }
PORT_LOCAL_EX(VBlank_OWScene, Func, 0, ALL_REGISTERS) { VBlank(gb).ow_scene(); }
PORT_LOCAL_EX(VBlank_OWPalTransition, Func, 0, ALL_REGISTERS) { VBlank(gb).palette_transition(); }
PORT_LOCAL_EX(VBlank_Cutscene, Func, 0, ALL_REGISTERS) { VBlank(gb).cutscene(); }
PORT_LOCAL_EX(VBlank_PrologueEpilogue, Func, 0, ALL_REGISTERS) { VBlank(gb).prologue_epilogue(); }
PORT_LOCAL_EX(_GolfBuilding, func, 0, ALL_REGISTERS) { VBlank(gb).golf_building(); }
PORT_LOCAL_EX(VBlank_TreasureCollection, Func, 0, ALL_REGISTERS) { VBlank(gb).treasure_collection(); }
PORT_LOCAL_EX(_InitBestTimeList, func, 0, ALL_REGISTERS) { VBlank(gb).best_times(); }
PORT_EX(VBlank_Cutscene, 0, ALL_REGISTERS) { set_vblank_cutscene(gb); }
PORT_EX(Func_1d8c2c, 0, ALL_REGISTERS) { update_ow_tilemap_vdma(gb); }
PORT_COVERED(VBlank_Overworld);
PORT_COVERED(VBlank_OWScene);
