// The cutscenes' loaders; see loaders.hpp.
#include "loaders.hpp"

#include "../home/memory.hpp"
#include "../home/ow.hpp"
#include "../data/named.hpp"

#include <initializer_list>

namespace wl3::cutscenes {

namespace {

// decompress_tiles0: from gfx's bank (wTempBank, then hCallFuncBank) with
void decompress_far(GB *gb, uint8_t bank, uint16_t gfx, uint16_t dest)
{
	const state::Game game(gb);
	game.temp_bank() = bank;
	home::decompress(gb, RomPtr(gb, bank, gfx), dest);
}

// decompress_tiles1: into VRAM bank 1, then back to bank 0
void decompress_far_vram1(GB *gb, uint8_t bank, uint16_t gfx, uint16_t dest)
{
	Display(gb).use_vram(BANK_v1Tiles0);
	decompress_far(gb, bank, gfx, dest);
	Display(gb).use_vram(0);
}

// The cutscenes' sprite sheets, and the tiles they go to (of either VRAM bank)
struct Sheet {
	uint8_t bank;
	uint16_t gfx;
	uint16_t dest;
};

constexpr Sheet SHEET_1 = {BANK_Cutscenes1Gfx, ADDR_Cutscenes1Gfx, v0Tiles0};
constexpr Sheet SHEET_2 = {BANK_Cutscenes2Gfx, ADDR_Cutscenes2Gfx, v0Tiles0};
constexpr Sheet SHEET_3 = {BANK_Cutscenes3Gfx, ADDR_Cutscenes3Gfx, v0Tiles0};
constexpr Sheet SHEET_4 = {BANK_Cutscenes4Gfx, ADDR_Cutscenes4Gfx, v0Tiles0};
constexpr Sheet SHEET_5 = {BANK_Cutscenes5Gfx, ADDR_Cutscenes5Gfx, v0Tiles2};
constexpr Sheet SHEET_7 = {BANK_Cutscenes7Gfx, ADDR_Cutscenes7Gfx, v0Tiles0};
constexpr Sheet SHEET_8 = {BANK_Cutscenes8Gfx, ADDR_Cutscenes8Gfx, v0Tiles0};
constexpr Sheet SHEET_9 = {BANK_Cutscenes9Gfx, ADDR_Cutscenes9Gfx, v0Tiles0};
constexpr Sheet SHEET_10 = {BANK_Cutscenes10Gfx, ADDR_Cutscenes10Gfx, v0Tiles2};
static_assert(v1Tiles0 == v0Tiles0 && v1Tiles2 == v0Tiles2);

void load_sheets(GB *gb, bool vram1, std::initializer_list<Sheet> sheets)
{
	for (const Sheet &sheet : sheets) {
		if (vram1)
			decompress_far_vram1(gb, sheet.bank, sheet.gfx, sheet.dest);
		else
			decompress_far(gb, sheet.bank, sheet.gfx, sheet.dest);
	}
}

// LoadCutsceneBGMap: a compressed map (in "Cutscene BG Maps") to dest,
// then VRAM bank 0
void load_bg_map(GB *gb, uint16_t map, uint16_t dest)
{
	decompress_far(gb, rom::CUTSCENE01_TILEMAP_BANK, map, dest);
	Display(gb).use_vram(0);
}

void set_top_rows_attributes(GB *gb, uint16_t bg_map, uint8_t attributes)
{
	Display(gb).use_vram(BANK_v1Tiles0);
	home::fill(gb, bg_map, attributes, 5 * TILEMAP_WIDTH);
	Display(gb).use_vram(0);
}

} // namespace

void load_cutscenes1_gfx_vram0(GB *gb) { load_sheets(gb, false, {SHEET_1, SHEET_5}); }
void load_cutscenes1_gfx_vram1(GB *gb) { load_sheets(gb, true, {SHEET_1, SHEET_5}); }
void load_cutscenes2_gfx(GB *gb) { load_sheets(gb, false, {SHEET_2, SHEET_5}); }
void load_cutscenes3_gfx(GB *gb) { load_sheets(gb, false, {SHEET_3, SHEET_5}); }
void load_cutscenes4_gfx(GB *gb) { load_sheets(gb, false, {SHEET_4, SHEET_5}); }
void load_cutscenes7_gfx_vram1(GB *gb) { load_sheets(gb, true, {SHEET_7, SHEET_5}); }
void load_cutscenes7_5_gfx(GB *gb) { load_sheets(gb, false, {SHEET_7, SHEET_5}); }
void load_cutscenes7_10_gfx(GB *gb) { load_sheets(gb, false, {SHEET_7, SHEET_10}); }
void load_cutscenes8_gfx_vram0(GB *gb) { load_sheets(gb, false, {SHEET_8, SHEET_5}); }
void load_cutscenes8_5_gfx_vram1(GB *gb) { load_sheets(gb, true, {SHEET_8, SHEET_5}); }
void load_cutscenes8_10_gfx_vram1(GB *gb) { load_sheets(gb, true, {SHEET_8, SHEET_10}); }
void load_cutscenes9_gfx_vram1(GB *gb) { load_sheets(gb, true, {SHEET_9, SHEET_10}); }
void load_cutscenes9_gfx_vram0(GB *gb) { load_sheets(gb, false, {SHEET_9, SHEET_10}); }

void load_level_main_tiles29_vram1(GB *gb)
{
	Display(gb).use_vram(1);
	home::load_far_tiles(gb, rom::LEVEL_MAIN_TILES29.bank, rom::LEVEL_MAIN_TILES29.addr);
	Display(gb).use_vram(0);
}

void load_level_main_tiles29_vram0(GB *gb)
{
	home::load_far_tiles(gb, rom::LEVEL_MAIN_TILES29.bank, rom::LEVEL_MAIN_TILES29.addr);
}

void clear_temp_bg_ob_pals(GB *gb)
{
	const state::Screen screen(gb);
	home::fill(gb, screen.shown_bg_pals(), 0, 8 * PAL_SIZE);
	home::fill(gb, screen.shown_ob_pals(), 0, 8 * PAL_SIZE);
}

void clear_temp_pals(GB *gb)
{
	const state::Screen screen(gb);
	home::fill(gb, screen.bg_pals(), 0, 8 * PAL_SIZE);
	home::fill(gb, screen.ob_pals(), 0, 8 * PAL_SIZE);
}

void copy_temp_pals_to_bg_ob_pals(GB *gb)
{
	const state::Screen screen(gb);
	home::copy(gb, screen.ob_pals(), screen.shown_ob_pals(), 8 * PAL_SIZE);
	home::copy(gb, screen.bg_pals(), screen.shown_bg_pals(), 8 * PAL_SIZE);
}

void set_bg_priority_on_top_rows_bg_map1(GB *gb)
{
	set_top_rows_attributes(gb, v1BGMap1, BG_BANK0 | BG_PRIO);
}

void set_bg_priority_on_top_rows_vram1(GB *gb)
{
	set_top_rows_attributes(gb, v1BGMap0, BG_BANK1 | BG_PRIO);
}

void set_bg_priority_on_top_rows_vram0(GB *gb)
{
	set_top_rows_attributes(gb, v1BGMap0, BG_BANK0 | BG_PRIO);
}

// the 6x7 block at (0, 5) of v1BGMap0
void set_bg_priority_on_block(GB *gb)
{
	Display(gb).use_vram(BANK_v1Tiles0);
	for (int row = 0; row < 7; row++)
		home::fill(gb, static_cast<uint16_t>(v1BGMap0 + (5 + row) * TILEMAP_WIDTH), BG_BANK0 | BG_PRIO, 6);
	Display(gb).use_vram(0);
}

void load_cutscene_bg_maps(GB *gb, int cutscene)
{
	static constexpr struct {
		int cutscene;
		uint16_t attrmap, tilemap;
		bool bg_map1;
	} MAPS[] = {
		{1, ADDR_Cutscene01Attrmap, ADDR_Cutscene01Tilemap, false},
		{2, ADDR_Cutscene02Attrmap, ADDR_Cutscene02Tilemap, true},
		{7, ADDR_Cutscene07Attrmap, ADDR_Cutscene07Tilemap, false},
		{3, ADDR_Cutscene03Attrmap, ADDR_Cutscene03Tilemap, false},
		{12, ADDR_Cutscene12Attrmap, ADDR_Cutscene12Tilemap, false},
		{13, ADDR_Cutscene13Attrmap, ADDR_Cutscene13Tilemap, false},
		{15, ADDR_Cutscene15Attrmap, ADDR_Cutscene15Tilemap, false},
		{16, ADDR_Cutscene16Attrmap, ADDR_Cutscene16Tilemap, false},
		{17, ADDR_Cutscene17Attrmap, ADDR_Cutscene17Tilemap, false},
		{18, ADDR_Cutscene18Attrmap, ADDR_Cutscene18Tilemap, false},
		{20, ADDR_Cutscene20Attrmap, ADDR_Cutscene20Tilemap, false},
		{22, ADDR_Cutscene22Attrmap, ADDR_Cutscene22Tilemap, false},
		{23, ADDR_Cutscene23Attrmap, ADDR_Cutscene23Tilemap, false},
		{24, ADDR_Cutscene24Attrmap, ADDR_Cutscene24Tilemap, false},
		{26, ADDR_Cutscene26Attrmap, ADDR_Cutscene26Tilemap, false},
		{27, ADDR_Cutscene27Attrmap, ADDR_Cutscene27Tilemap, false},
		{28, ADDR_Cutscene28Attrmap, ADDR_Cutscene28Tilemap, false},
		{29, ADDR_Cutscene29Attrmap, ADDR_Cutscene29Tilemap, false},
		{30, ADDR_Cutscene30Attrmap, ADDR_Cutscene30Tilemap, false},
		{31, ADDR_Cutscene31Attrmap, ADDR_Cutscene31Tilemap, false},
		{32, ADDR_Cutscene32Attrmap, ADDR_Cutscene32Tilemap, false},
		{34, ADDR_Cutscene34Attrmap, ADDR_Cutscene34Tilemap, false},
		{36, ADDR_Cutscene36Attrmap, ADDR_Cutscene36Tilemap, false},
		{37, ADDR_Cutscene37Attrmap, ADDR_Cutscene37Tilemap, false},
		{39, ADDR_Cutscene39Attrmap, ADDR_Cutscene39Tilemap, false},
		{4, ADDR_Cutscene04Attrmap, ADDR_Cutscene04Tilemap, true},
		{5, ADDR_Cutscene05Attrmap, ADDR_Cutscene05Tilemap, true},
		{14, ADDR_Cutscene14Attrmap, ADDR_Cutscene14Tilemap, true},
		{19, ADDR_Cutscene19Attrmap, ADDR_Cutscene19Tilemap, true},
		{21, ADDR_Cutscene21Attrmap, ADDR_Cutscene21Tilemap, true},
		{25, ADDR_Cutscene25Attrmap, ADDR_Cutscene25Tilemap, true},
		{35, ADDR_Cutscene35Attrmap, ADDR_Cutscene35Tilemap, true},
		{38, ADDR_Cutscene38Attrmap, ADDR_Cutscene38Tilemap, true},
		{40, ADDR_Cutscene40Attrmap, ADDR_Cutscene40Tilemap, true},
	};
	for (const auto &maps : MAPS) {
		if (maps.cutscene != cutscene)
			continue;
		uint16_t dest = maps.bg_map1 ? v0BGMap1 : v0BGMap0;
		Display(gb).use_vram(1); // the attrmap to VRAM bank 1
		load_bg_map(gb, maps.attrmap, dest);
		load_bg_map(gb, maps.tilemap, dest);
		return;
	}
}

} // namespace wl3::cutscenes
