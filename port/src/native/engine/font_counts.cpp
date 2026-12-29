// The font and screen loaders and the number printers; see font_counts.hpp.
#include "font_counts.hpp"

#include "../home/memory.hpp"
#include "../home/pals.hpp"
#include "../data/engine/font_counts.hpp"

namespace wl3::engine {

void load_font_tiles(GB *gb)
{
	home::decompress(gb, rom::FONT_GFX.at(gb), v0Tiles0);
}

void load_font_pals(GB *gb)
{
	home::load_bg_pals(gb, pals::LOAD_FONT.at(gb));
	home::load_ob_pals(gb, pals::LOAD_FONT.at(gb));
}

void load_language_selection_text(GB *gb)
{
	Display(gb).use_vram(BANK_v1BGMap0); // BANK("VRAM1")
	home::decompress(gb, rom::LANGUAGE_SELECTION2_TEXT_MAP.at(gb), v1BGMap0);
	Display(gb).use_vram(0);
	home::decompress(gb, rom::LANGUAGE_SELECTION1_TEXT_MAP.at(gb), v0BGMap0);
}

void load_gb_incompatible_screen_gfx(GB *gb)
{
	home::decompress(gb, rom::GB_INCOMPATIBLE_GFX.at(gb), v0Tiles0);
}

void load_gb_incompatible_screen_map(GB *gb)
{
	home::decompress(gb, rom::GB_INCOMPATIBLE_TILEMAP.at(gb), v0BGMap0);
	Display(gb).set_grey_shades(0xe4); // %11100100
}

namespace {

void print_bcd3(GB *gb, uint16_t dest, const Big16 &number)
{
	Memory mem(gb);
	uint8_t digits[3] = {static_cast<uint8_t>(number.hi() & 0x0f),
		static_cast<uint8_t>(number.lo() >> 4),
		static_cast<uint8_t>(number.lo() & 0x0f)};
	for (uint8_t digit : digits) {
		uint8_t tile = static_cast<uint8_t>(0xa0 + digit * 2);
		mem[dest] = tile;
		mem[static_cast<uint16_t>(dest + TILEMAP_WIDTH)] = static_cast<uint8_t>(tile + 1);
		dest++;
	}
}

} // namespace

void print_number_coins(GB *gb, uint16_t dest)
{
	print_bcd3(gb, dest, state::Progress(gb).num_coins());
}

void print_num_collected_treasures(GB *gb, uint16_t dest)
{
	print_bcd3(gb, dest, state::Progress(gb).num_collected_treasures());
}

} // namespace wl3::engine
