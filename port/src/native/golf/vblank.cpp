// The golf game's V-Blank functions (hole_ram.asm).
#include "../home/memory.hpp"
#include "../home/sprites.hpp"
#include "../home/vblank_routines.hpp"

namespace wl3::golf {

namespace {

class GolfVBlank : public home::VBlankFunction {
public:
	explicit GolfVBlank(GB *gb) : VBlankFunction(gb) {}

	// The golf game's WRAM bank (and, as its number is odd, VRAM bank 1)
	void map_golf_ram(bool vram1 = false)
	{
		map_wram(gb_, BANK_wGolfHoleRAMStart);
		if (vram1)
			display_.use_vram(BANK_wGolfHoleRAMStart);
	}

	// VBlank_1c84e0.Func: the course's clear screen
	void clear_screen()
	{
		map_golf_ram();
		scroll_x();
		transfer_sprites();
	}

	void scroll_x() { display_.set_scroll_x(mem_.scx()); }

	void place_window()
	{
		display_.set_window_x(mem_.golf_wx());
		display_.show(mem_.golf_lcd_config());
	}

	// Golf Wario's tiles, from wGolfWarioTilesBank at wGolfWarioTilesPtr (big-endian), to VRAM $8000
	void wario_tiles_dma(uint8_t len)
	{
		uint8_t bank = mem_.golf_wario_tiles_bank();
		home::vram_dma(gb_, RomPtr(gb_, bank,
			static_cast<uint16_t>(mem_.golf_wario_tiles_ptr())), 0, len);
	}

	void animate_flag()
	{
		map_golf_ram(true);
		scroll_x();
		place_window();
		home::vram_dma(gb_, &mem_.golf_pin_flag_tiles(), 0x1740, 0x03); // 4 dma_tiles
		display_.use_vram(0);
		transfer_sprites();
	}

	void show_lobby()
	{
		map_golf_ram(true);
		mem_[v0BGMap0 + 10 * TILEMAP_WIDTH + 5] = 0x03; // ldcoord_a 5, 10
		display_.show(mem_.golf_lcd_config());
		display_.use_vram(0);
		mem_.golf_vblank_mode() = 0;
		transfer_sprites();
	}

	void load_wario_tiles()
	{
		map_golf_ram();
		mem_.golf_vblank_mode() = 0;
		scroll_x();
		place_window();
		wario_tiles_dma(0x7f);
		transfer_sprites();
	}

	void load_window_tiles()
	{
		map_golf_ram(true);
		mem_.golf_vblank_mode() = 0;
		scroll_x();
		place_window();
		home::vram_dma(gb_, &mem_.golf_queued_tiles(), 0x0f00, 0x03);
		display_.use_vram(0);
		transfer_sprites();
	}

	// add a / add $e0 / ldcoord_a x, 8 / inc a / ldcoord_a x, 9
	void draw_coin_digit(uint8_t v, int x)
	{
		uint8_t tile = static_cast<uint8_t>(v * 2 + 0xe0);
		mem_[static_cast<uint16_t>(v0BGMap0 + 8 * TILEMAP_WIDTH + x)] = tile;
		mem_[static_cast<uint16_t>(v0BGMap0 + 9 * TILEMAP_WIDTH + x)] = static_cast<uint8_t>(tile + 1);
	}

	// update the coin number in the Golf Lobby
	void draw_coins()
	{
		map_golf_ram();
		display_.use_vram(0);
		draw_coin_digit(mem_.golf_num_coins().hi(), 6);
		draw_coin_digit(mem_.golf_num_coins().lo() >> 4, 7);
		draw_coin_digit(mem_.golf_num_coins().lo() & 0x0f, 8);
		transfer_sprites();
	}

	// VBlank_1c9eb3.Func without the WX and LCDC writes. No recording reaches
	// it, and it switches the ROM bank, so every fuzz check of it at its ROM
	// address is inconclusive: it was checked against the ROM bytes by hand.
	void load_wario_tiles_only()
	{
		map_golf_ram();
		mem_.golf_vblank_mode() = 0;
		scroll_x();
		wario_tiles_dma(0x7f);
		transfer_sprites();
	}

	void scroll_only()
	{
		map_golf_ram();
		scroll_x();
		transfer_sprites();
	}

	// Shared by VBlank_1c9ffa.Func and VBlank_1ca056.Func: the map's
	// attributes into VRAM1
	void load_attrmap(const uint8_t *map)
	{
		map_golf_ram();
		mem_.golf_vblank_mode() = 0;
		scroll_x();
		display_.use_vram(1); // BANK("VRAM1")
		home::vram_dma(gb_, map, mem_.golf_attributes_dest(), mem_.golf_attributes_dma_length());
		display_.use_vram(0);
		transfer_sprites();
	}

	void load_course_attrmap() { load_attrmap(&mem_.gold_building_course_attr_map()); }

	void load_pals()
	{
		map_golf_ram();
		mem_.golf_vblank_mode() = 0;
		scroll_x();
		home::copy_golf_bg_pals(gb_, &mem_.golf_bg_pals());
		transfer_sprites();
	}

	void load_flag_attrmap() { load_attrmap(&mem_.golf_pin_flag_tiles()); }
};

} // namespace

const VBlankRoutine VBLANK_GOLF_CLEAR{VBLANK_ROUTINE(VBlank_1c84e0__Func, VBlank_1c84e0__end),
	[](GB *gb) { GolfVBlank(gb).clear_screen(); }};
const VBlankRoutine VBLANK_HOLE{VBLANK_ROUTINE(VBlank_1c9d1d__Func, VBlank_1c9d1d__end),
	[](GB *gb) { GolfVBlank(gb).animate_flag(); }};
const VBlankRoutine VBLANK_LOBBY{VBLANK_ROUTINE(VBlank_1c9e8d__Func, VBlank_1c9e8d__end),
	[](GB *gb) { GolfVBlank(gb).show_lobby(); }};
const VBlankRoutine VBLANK_HOLE_WARIO{VBLANK_ROUTINE(VBlank_1c9eb3__Func, VBlank_1c9eb3__end),
	[](GB *gb) { GolfVBlank(gb).load_wario_tiles(); }};
const VBlankRoutine VBLANK_HOLE_WINDOW{VBLANK_ROUTINE(VBlank_1c9ef1__Func, VBlank_1c9ef1__end),
	[](GB *gb) { GolfVBlank(gb).load_window_tiles(); }};
const VBlankRoutine VBLANK_LOBBY_COINS{VBLANK_ROUTINE(VBlank_1c9f36__Func, VBlank_1c9f36__end),
	[](GB *gb) { GolfVBlank(gb).draw_coins(); }};
const VBlankRoutine VBLANK_LOBBY_WARIO{VBLANK_ROUTINE(VBlank_1c9f7a__Func, VBlank_1c9f7a__end),
	[](GB *gb) { GolfVBlank(gb).load_wario_tiles_only(); }};
const VBlankRoutine VBLANK_BUILDING{VBLANK_ROUTINE(VBlank_1c9fe1__Func, VBlank_1c9fe1__end),
	[](GB *gb) { GolfVBlank(gb).scroll_only(); }};
const VBlankRoutine VBLANK_BUILDING_COURSE{VBLANK_ROUTINE(VBlank_1c9ffa__Func, VBlank_1c9ffa__end),
	[](GB *gb) { GolfVBlank(gb).load_course_attrmap(); }};
const VBlankRoutine VBLANK_BUILDING_PALS{VBLANK_ROUTINE(VBlank_1ca033__Func, VBlank_1ca033__end),
	[](GB *gb) { GolfVBlank(gb).load_pals(); }};
const VBlankRoutine VBLANK_BUILDING_FLAG{VBLANK_ROUTINE(VBlank_1ca056__Func, VBlank_1ca056__end),
	[](GB *gb) { GolfVBlank(gb).load_flag_attrmap(); }};

} // namespace wl3::golf
