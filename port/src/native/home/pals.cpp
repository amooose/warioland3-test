// Home's palette routines; see pals.hpp.
#include "pals.hpp"

#include "memory.hpp"
#include "../data/named.hpp"

namespace wl3::home {

namespace {

constexpr uint8_t PALS_SIZE = 8 * PAL_SIZE;

uint8_t store_pals(GB *gb, Place dest, Palettes set)
{
	uint8_t last = 0;
	for (uint8_t i = 0; i < PALS_SIZE; i++)
		dest.write(gb, i, last = PaletteWriter::read(gb, set, i));
	return last;
}

constexpr Palettes set_of(bool bg) { return bg ? Palettes::BACKGROUND : Palettes::SPRITES; }

// The level's treasure (wLevelEndScreen's) index, and its palette in
// TreasurePals by the colour wLevelTreasurePals gives it; with WRAM bank
// wLevelTreasurePals mapped.
struct TreasurePal {
	uint8_t index;
	uint16_t pals;
};

TreasurePal treasure_pal(GB *gb)
{
	const state::Progress progress(gb);
	const state::Collection collection(gb);
	uint8_t index = static_cast<uint8_t>((progress.level_end_screen() & 0x7f) - 1);
	uint8_t colour = (&collection.level_treasure_pals())[index];
	uint8_t offset = static_cast<uint8_t>((colour - OBPAL_TREASURE_YELLOW) * 8);
	return {index, static_cast<uint16_t>(rom::TREASURE_PALS.addr + offset)};
}

} // namespace

uint8_t apply_pals(GB *gb, Source src, Palettes set, uint8_t first, int count)
{
	const PaletteWriter shown(gb, set, first * PAL_SIZE);
	uint8_t last = 0;
	for (uint32_t i = 0; i < static_cast<uint32_t>(count * PAL_SIZE); i++)
		shown.write(last = src.read(gb, i));
	return last;
}

uint8_t copy_short(GB *gb, Source src, Place dest, int count)
{
	uint8_t last = 0;
	for (uint32_t i = 0; i < (count ? static_cast<uint32_t>(count) : 256); i++)
		dest.in_page(i).write(gb, 0, last = src.read(gb, i));
	return last;
}

uint8_t apply_bg_pals(GB *gb, Source src)
{
	return apply_pals(gb, src, Palettes::BACKGROUND, 0, 8);
}

uint8_t apply_ob_pals(GB *gb, Source src)
{
	return apply_pals(gb, src, Palettes::SPRITES, 0, 8);
}

uint8_t store_bg_pals(GB *gb, Place dest)
{
	return store_pals(gb, dest, Palettes::BACKGROUND);
}

uint8_t store_ob_pals(GB *gb, Place dest)
{
	return store_pals(gb, dest, Palettes::SPRITES);
}

void load_bg_pals(GB *gb, Source pals) { copy_short(gb, pals, state::Screen(gb).bg_pals(), PALS_SIZE); }
void load_ob_pals(GB *gb, Source pals) { copy_short(gb, pals, state::Screen(gb).ob_pals(), PALS_SIZE); }
void load_obj_pals(GB *gb, Source pals) { copy_short(gb, pals, state::Screen(gb).ob_pals(4), 4 * PAL_SIZE); }

void set_wario_pal(GB *gb, uint16_t pals)
{
	const state::Wario wario(gb);
	const state::Screen screen(gb);
	wario.pals_ptr() = pals;
	RomPtr src(gb, rom::WARIO_DEFAULT_PAL.bank, pals);
	copy_short(gb, src, screen.ob_pals(), 2 * PAL_SIZE);
	apply_pals(gb, src, Palettes::SPRITES, 0, 2);
}

void load_collected_treasure_pal_clear_screen(GB *gb)
{
	const state::Screen screen(gb);
	TreasurePal pal = treasure_pal(gb);
	copy_short(gb, RomPtr(gb, rom::TREASURE_PALS.bank, pal.pals), screen.ob_pals(7), PAL_SIZE);
}

void load_collected_treasure_pal_level(GB *gb)
{
	Memory mem(gb);
	const state::Screen screen(gb);
	TreasurePal pal = treasure_pal(gb);
	uint8_t offset = static_cast<uint8_t>(pal.index * 8);
	// in its page, for any index
	uint8_t *dest = &mem.in_page(screen.ob_pals(4), offset);
	copy_short(gb, RomPtr(gb, rom::TREASURE_PALS.bank, pal.pals), dest, PAL_SIZE);
	apply_pals(gb, RomPtr(gb, rom::TREASURE_PALS.bank, pal.pals), Palettes::SPRITES, static_cast<uint8_t>((4 * PAL_SIZE | offset) / PAL_SIZE), 1);
}

uint16_t set_pals(GB *gb, bool bg, uint16_t src, uint8_t count, uint8_t first, uint8_t *last, int code_bank)
{
	Memory mem = Memory::in(gb, code_bank);
	const PaletteWriter shown(gb, set_of(bg), static_cast<uint8_t>(first * PAL_SIZE));
	uint8_t v = 0;
	for (int i = 0; i < (count ? count : 256); i++) {
		for (int j = 0; j < PAL_SIZE; j++)
			shown.write(v = mem[src++]);
	}
	if (last)
		*last = v;
	return src;
}

void black_out_pals(GB *gb, bool bg, uint8_t count, uint8_t first)
{
	const PaletteWriter shown(gb, set_of(bg), static_cast<uint8_t>(first * PAL_SIZE));
	for (int i = 0; i < (count ? count : 256); i++) {
		for (int j = 0; j < PAL_SIZE; j++)
			shown.write(0);
	}
}

void copy_and_apply_ob_pals(GB *gb, uint16_t src, Place dest, uint8_t count, uint8_t first, int code_bank)
{
	RomPtr from = code_bank < 0 ? RomPtr::mapped(gb, src) : RomPtr(gb, static_cast<uint8_t>(code_bank), src);
	copy_short(gb, from, dest, static_cast<uint8_t>(count * 8));
	apply_pals(gb, from, Palettes::SPRITES, first, count ? count : 256);
}

} // namespace wl3::home
