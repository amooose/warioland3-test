// The golf game's V-Blank functions (hole_ram.asm).
#include "../home/memory.hpp"
#include "../home/sprites.hpp"
#include "../home/vblank.hpp"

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
			mem_[rVBK] = BANK_wGolfHoleRAMStart;
	}

	void scroll_x() { mem_[rSCX] = mem_.scx(); }

	void place_window()
	{
		mem_[rWX] = mem_.golf_wx();
		mem_[rLCDC] = mem_.golf_lcd_config();
	}

	// Golf Wario's tiles, from wGolfWarioTilesBank (written straight to the
	// MBC) at wGolfWarioTilesPtr (big-endian), to VRAM $8000
	void wario_tiles_dma(uint8_t len)
	{
		uint8_t bank = mem_.golf_wario_tiles_bank();
		if (gb_switches_banks(gb_))
			mem_[rROMB0] = bank;
		home::vram_dma(gb_, RomPtr(gb_, bank,
			static_cast<uint16_t>(mem_.golf_wario_tiles_ptr())), 0, len);
	}

	void animate_flag()
	{
		map_golf_ram(true);
		scroll_x();
		place_window();
		home::vram_dma(gb_, &mem_.golf_pin_flag_tiles(), 0x1740, 0x03); // 4 dma_tiles
		mem_[rVBK] = 0;
		transfer_sprites();
	}

	void show_lobby()
	{
		map_golf_ram(true);
		mem_[v0BGMap0 + 10 * TILEMAP_WIDTH + 5] = 0x03; // ldcoord_a 5, 10
		mem_[rLCDC] = mem_.golf_lcd_config();
		mem_[rVBK] = 0;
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
		home::vram_dma(gb_, &mem_.unk_1db90(), 0x0f00, 0x03);
		mem_[rVBK] = 0;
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
		mem_[rVBK] = 0;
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
		mem_[rVBK] = 1; // BANK("VRAM1")
		home::vram_dma(gb_, map, mem_.golf_attributes_dest(), mem_.unk_1dc13());
		mem_[rVBK] = 0;
		transfer_sprites();
	}

	void load_course_attrmap() { load_attrmap(&mem_.gold_building_course_attr_map()); }

	void load_pals()
	{
		map_golf_ram();
		mem_.golf_vblank_mode() = 0;
		scroll_x();
		home::copy_golf_bg_pals(gb_, &mem_.unk_1db00());
		transfer_sprites();
	}

	void load_flag_attrmap() { load_attrmap(&mem_.golf_pin_flag_tiles()); }
};

} // namespace

} // namespace wl3::golf

using wl3::golf::GolfVBlank;

PORT_LOCAL_EX(VBlank_1c9d1d, Func, 0, ALL_REGISTERS) { GolfVBlank(gb).animate_flag(); }
PORT_LOCAL_EX(VBlank_1c9e8d, Func, 0, ALL_REGISTERS) { GolfVBlank(gb).show_lobby(); }
PORT_LOCAL_EX(VBlank_1c9eb3, Func, 0, ALL_REGISTERS) { GolfVBlank(gb).load_wario_tiles(); }
PORT_LOCAL_EX(VBlank_1c9ef1, Func, 0, ALL_REGISTERS) { GolfVBlank(gb).load_window_tiles(); }
PORT_LOCAL_EX(VBlank_1c9f36, Func, 0, ALL_REGISTERS) { GolfVBlank(gb).draw_coins(); }
PORT_LOCAL_EX(VBlank_1c9f7a, Func, 0, ALL_REGISTERS) { GolfVBlank(gb).load_wario_tiles_only(); }
PORT_LOCAL_EX(VBlank_1c9fe1, Func, 0, ALL_REGISTERS) { GolfVBlank(gb).scroll_only(); }
PORT_LOCAL_EX(VBlank_1c9ffa, Func, 0, ALL_REGISTERS) { GolfVBlank(gb).load_course_attrmap(); }
PORT_LOCAL_EX(VBlank_1ca033, Func, 0, ALL_REGISTERS) { GolfVBlank(gb).load_pals(); }
PORT_LOCAL_EX(VBlank_1ca056, Func, 0, ALL_REGISTERS) { GolfVBlank(gb).load_flag_attrmap(); }
