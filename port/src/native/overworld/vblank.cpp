// The overworld's V-Blank functions (vblank.asm and each bank's own). The
// original copies one to wVBlankFunc and runs it there each frame; each
// ends with the sprites' transfer.
#include "overworld.hpp"
#include "../home/memory.hpp"
#include "../home/vblank_routines.hpp"

namespace wl3::overworld {

void set_vblank_overworld(GB *gb)
{
	VBLANK_OVERWORLD.install(gb);
}

void set_vblank_ow_scene(GB *gb)
{
	VBLANK_SCENE.install(gb);
}

void set_vblank_cutscene(GB *gb) { VBLANK_CUTSCENE.install(gb); }

// Clouds' and sea's tiles, and the tilemap rows under the top bar
void update_ow_tilemap_vdma(GB *gb)
{
	Memory mem(gb);
	mem[rVBK] = 1;
	home::vram_dma(gb, mem.map_tile_gfx(0x24), 0x1700, 0x0b);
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
		map_wram(gb_, 0x02); // BANK("WRAM2")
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
			home::apply_pal_config(gb_, mem_.bg_pal_config());
		if (mem_.pal_config2())
			home::apply_pal_config(gb_, mem_.ob_pal_config());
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
	void hdma_from(uint8_t bank, const HdmaConfig &dma);
	void copy_15_rows(const uint8_t *src, uint16_t dest);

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

// The HDMA dma says (its source in bank), done once
void VBlank::hdma_from(uint8_t bank, const HdmaConfig &dma)
{
	home::vram_dma_from(gb_, bank, dma);
	dma.source().hi() = 0;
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
		home::vram_dma_from(gb_, bank, mem_.scene_hdma());
	});
}

void VBlank::copy_15_rows(const uint8_t *src, uint16_t dest)
{
	home::vram_dma(gb_, src, static_cast<uint16_t>((dest & 0xff00) - 0x8000), 15 * 2 - 1);
}

void VBlank::overworld()
{
	scroll();
	place_window();
	update_tilemap();
	if (mem_.pal_config1())
		home::apply_pal_config(gb_, mem_.bg_pal_config());
	const uint8_t bank = mem_.hdma_bank();
	in_bank(bank, [&] {
		if (mem_.hdma())
			hdma_from(bank, mem_.scene_hdma());
		if (mem_.unk_2d0b5()) {
			mem_[rVBK] = 1;
			hdma_from(bank, mem_.name_hdma());
		}
	});
	transfer_oam();
}

void VBlank::ow_scene()
{
	scroll();
	if (mem_.ow_pending_tile_update()) {
		copy_15_rows(mem_.map_tiles(), v0BGMap0);
		mem_[rVBK] = 1;
		copy_15_rows(mem_.map_attributes(), v1BGMap0);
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
		mem_[rBGPD] = mem_.shown_bg_pals()[i];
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
	mem_[dest] = mem_.pending_char_tile();
	mem_[rVBK] = 1;
	mem_[dest] = mem_.pending_char_attr();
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

const VBlankRoutine VBLANK_OVERWORLD{VBLANK_ROUTINE(VBlank_Overworld__Func, VBlank_Overworld__end),
	[](GB *gb) { VBlank(gb).overworld(); }};
const VBlankRoutine VBLANK_SCENE{VBLANK_ROUTINE(VBlank_OWScene__Func, VBlank_OWScene__end),
	[](GB *gb) { VBlank(gb).ow_scene(); }};
const VBlankRoutine VBLANK_PAL_TRANSITION{VBLANK_ROUTINE(VBlank_OWPalTransition__Func, VBlank_OWPalTransition__end),
	[](GB *gb) { VBlank(gb).palette_transition(); }};
const VBlankRoutine VBLANK_CUTSCENE{VBLANK_ROUTINE(VBlank_Cutscene__Func, VBlank_Cutscene__end),
	[](GB *gb) { VBlank(gb).cutscene(); }};
const VBlankRoutine VBLANK_STORY{VBLANK_ROUTINE(VBlank_PrologueEpilogue__Func, VBlank_PrologueEpilogue__end),
	[](GB *gb) { VBlank(gb).prologue_epilogue(); }};
const VBlankRoutine VBLANK_GOLF_BUILDING{VBLANK_ROUTINE(_GolfBuilding__func, _GolfBuilding__func_end),
	[](GB *gb) { VBlank(gb).golf_building(); }};
const VBlankRoutine VBLANK_COLLECTION{VBLANK_ROUTINE(VBlank_TreasureCollection__Func, VBlank_TreasureCollection__end),
	[](GB *gb) { VBlank(gb).treasure_collection(); }};
const VBlankRoutine VBLANK_BEST_TIMES{VBLANK_ROUTINE(_InitBestTimeList__func, _InitBestTimeList__func_end),
	[](GB *gb) { VBlank(gb).best_times(); }};

} // namespace wl3::overworld

using wl3::overworld::set_vblank_cutscene;
using wl3::overworld::update_ow_tilemap_vdma;

// Each leaves a, wVirtualOAM's page, for the sprites' transfer
PORT_EX(VBlank_Cutscene, 0, ALL_REGISTERS) { set_vblank_cutscene(gb); }
PORT_EX(Func_1d8c2c, 0, ALL_REGISTERS) { update_ow_tilemap_vdma(gb); }
PORT_COVERED(VBlank_Overworld);
PORT_COVERED(VBlank_OWScene);
