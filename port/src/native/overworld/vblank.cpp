// The overworld's V-Blank functions (vblank.asm and each bank's own). The
// original copies one to wVBlankFunc and runs it there each frame; each
// ends with the sprites' transfer.
#include "overworld.hpp"
#include "../home/memory.hpp"
#include "../home/vblank_routines.hpp"
#include "../data/overworld/vblank.hpp"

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
	const state::Map map(gb);
	const state::Animation animation(gb);
	Display(gb).use_vram(1);
	home::vram_dma(gb, map.tile_gfx(0x24), 0x1700, 0x0b);
	if (uint8_t hi = animation.cliffs_gfx().hi()) // a source in this routine's bank
		home::vram_dma(gb, RomPtr(gb, code::OW_TILEMAP_VDMA, static_cast<uint16_t>(hi << 8 | animation.cliffs_gfx().lo())), 0x0ec0, 0x13);
	Display(gb).use_vram(0);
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
		VBlankFunction::scroll();
	}
	void place_window()
	{
		display_.place_window(static_cast<uint8_t>(screen_.wx() + WX_OFS), screen_.wy());
	}
	void flip_lcdc_flags()
	{
		if (uint8_t flip = vblank_.lcdc_flags_to_flip()) {
			display_.show(static_cast<uint8_t>(display_.layers() ^ flip));
			vblank_.lcdc_flags_to_flip() = 0;
		}
	}
	void apply_pal_configs()
	{
		if (map_pals_.config1())
			home::apply_pal_config(gb_, map_pals_.bg());
		if (map_pals_.config2())
			home::apply_pal_config(gb_, map_pals_.objects());
	}
	void update_tilemap()
	{
		update_ow_tilemap_vdma(gb_);
	}
	void write_pending_char();
	void transfer_oam()
	{
		display_.use_vram(0);
		transfer_sprites();
	}

	enum VramBank { ITS_OWN, AS_IT_IS }; // wHDMADestVRAMBank, or the one mapped
	void pending_hdma(VramBank vram_bank);
	void hdma_from(uint8_t bank, const HdmaConfig &dma);
	void copy_15_rows(const uint8_t *src, uint16_t dest);

	Routines routines_;
	state::Map map_{gb_};
	state::MapPals map_pals_{gb_};
	state::Text text_{gb_};
	state::VBlank vblank_{gb_};
};

// The HDMA dma says (its source in bank), done once
void VBlank::hdma_from(uint8_t bank, const HdmaConfig &dma)
{
	home::vram_dma_from(gb_, bank, dma);
	dma.source().hi() = 0;
}

void VBlank::pending_hdma(VramBank vram_bank)
{
	const uint8_t bank = vblank_.hdma_bank();
	if (!bank)
		return;
	vblank_.hdma_bank() = 0;
	if (vram_bank == ITS_OWN)
		display_.use_vram(vblank_.hdma_dest_vram_bank());
	home::vram_dma_from(gb_, bank, vblank_.scene_tiles());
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
	if (map_pals_.config1())
		home::apply_pal_config(gb_, map_pals_.bg());
	const uint8_t bank = vblank_.hdma_bank();
	if (vblank_.hdma())
		hdma_from(bank, vblank_.scene_tiles());
	if (vblank_.queued_vdma()) {
		display_.use_vram(1);
		hdma_from(bank, vblank_.name_tiles());
	}
	transfer_oam();
}

void VBlank::ow_scene()
{
	scroll();
	if (map_.pending_tile_update()) {
		copy_15_rows(map_.tiles(), v0BGMap0);
		display_.use_vram(1);
		copy_15_rows(map_.attributes(), v1BGMap0);
		map_.pending_tile_update() = 0;
	}
	if (const uint8_t bank = vblank_.hdma_bank())
		home::start_hdma(gb_, bank);
	display_.use_vram(0);
	update_tilemap();
	apply_pal_configs();
	transfer_oam();
}

void VBlank::palette_transition()
{
	scroll();
	place_window();
	update_tilemap();
	const PaletteWriter palettes(gb_, Palettes::BACKGROUND, 0);
	for (int i = 0; i < 8 * PAL_SIZE; i++)
		palettes.write(screen_.shown_bg_pals()[i]);
	transfer_oam();
}

void VBlank::cutscene()
{
	scroll();
	display_.place_window(screen_.cutscene_wx(), screen_.cutscene_wy());
	flip_lcdc_flags();
	apply_pal_configs();
	transfer_oam();
}

// The text box's next character (SceneCommon)
void VBlank::write_pending_char()
{
	const uint8_t lo = text_.pending_char_dest().lo();
	if (!lo)
		return;
	text_.pending_char_dest().lo() = 0;
	const auto dest = static_cast<uint16_t>(text_.pending_char_dest().hi() << 8 | lo);
	mem_[dest] = text_.pending_char_tile();
	display_.use_vram(1);
	mem_[dest] = text_.pending_char_attr();
}

void VBlank::prologue_epilogue()
{
	scroll();
	pending_hdma(ITS_OWN);
	write_pending_char();
	display_.use_vram(0);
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
