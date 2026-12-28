// Home's palette routines; see pals.hpp.
#include "pals.hpp"

#include "memory.hpp"

namespace wl3::home {

namespace {

constexpr uint8_t PALS_SIZE = 8 * PAL_SIZE;

uint8_t apply_pals(GB *gb, Source src, uint16_t index_reg, uint8_t index, uint16_t data_reg)
{
	Memory mem(gb);
	mem[index_reg] = index;
	uint8_t last = 0;
	for (int i = 0; i < PALS_SIZE; i++)
		mem[data_reg] = last = src.read(gb, static_cast<uint32_t>(i));
	return last;
}

uint8_t store_pals(GB *gb, Place dest, uint16_t index_reg, uint16_t data_reg)
{
	Memory mem(gb);
	uint8_t last = 0;
	for (uint8_t i = 0; i < PALS_SIZE; i++) {
		mem[index_reg] = i;
		dest.write(gb, i, last = mem[data_reg]);
	}
	return last;
}

// a palette from src to rOBPD
RomPtr apply_ob_pal(GB *gb, RomPtr src)
{
	Memory mem(gb);
	for (int i = 0; i < PAL_SIZE; i++, ++src)
		mem[rOBPD] = *src;
	return src;
}

// The level's treasure (wLevelEndScreen's) index, and its palette in
// TreasurePals by the colour wLevelTreasurePals gives it; with WRAM bank
// wLevelTreasurePals mapped.
struct TreasurePal {
	uint8_t index;
	uint16_t pals;
};

TreasurePal treasure_pal(GB *gb)
{
	Memory mem(gb);
	uint8_t index = static_cast<uint8_t>((mem.level_end_screen() & 0x7f) - 1);
	uint8_t colour = (&mem.level_treasure_pals())[index];
	uint8_t offset = static_cast<uint8_t>((colour - OBPAL_TREASURE_YELLOW) * 8);
	return {index, static_cast<uint16_t>(ADDR_TreasurePals + offset)};
}

} // namespace

uint8_t copy_short(GB *gb, Source src, Place dest, int count)
{
	uint8_t last = 0;
	for (uint32_t i = 0; i < (count ? static_cast<uint32_t>(count) : 256); i++)
		dest.in_page(i).write(gb, 0, last = src.read(gb, i));
	return last;
}

uint8_t apply_bg_pals(GB *gb, Source src)
{
	return apply_pals(gb, src, rBGPI, BGPI_AUTOINC | 0, rBGPD);
}

uint8_t apply_ob_pals(GB *gb, Source src)
{
	return apply_pals(gb, src, rOBPI, OBPI_AUTOINC | 0, rOBPD);
}

uint8_t store_bg_pals(GB *gb, Place dest)
{
	return store_pals(gb, dest, rBGPI, rBGPD);
}

uint8_t store_ob_pals(GB *gb, Place dest)
{
	return store_pals(gb, dest, rOBPI, rOBPD);
}

void load_bg_pals(GB *gb, Source pals) { copy_short(gb, pals, GameState(gb).bg_pals(), PALS_SIZE); }
void load_ob_pals(GB *gb, Source pals) { copy_short(gb, pals, GameState(gb).ob_pals(), PALS_SIZE); }
void load_obj_pals(GB *gb, Source pals) { copy_short(gb, pals, GameState(gb).ob_pals(4), 4 * PAL_SIZE); }

void set_wario_pal(GB *gb, uint16_t pals)
{
	Memory mem(gb);
	mem.wario_pals_ptr() = pals;
	uint8_t bank = mem.rom_bank();
	bankswitch(gb, BANK_WarioDefaultPal, ADDR_SetWarioPal); // BANK("Wario Palettes")
	mem.call_func_bank() = BANK_WarioDefaultPal;
	RomPtr src(gb, BANK_WarioDefaultPal, pals);
	hcall(gb, ADDR_CopyHLToDE_Short, [&] { copy_short(gb, src, mem.ob_pals(), 2 * PAL_SIZE); });
	mem[rOBPI] = OBPI_AUTOINC | 0;
	for (int i = 0; i < 2; i++)
		src = apply_ob_pal(gb, src);
	bankswitch(gb, bank, ADDR_SetWarioPal);
}

void load_collected_treasure_pal_clear_screen(GB *gb)
{
	Memory mem(gb);
	WramBank mapped(gb, BANK_wLevelTreasurePals);
	TreasurePal pal = treasure_pal(gb);
	uint8_t bank = mem.rom_bank();
	bankswitch(gb, BANK_TreasurePals, ADDR_LoadCollectedTreasurePal_ClearScreen);
	// an unneeded farcall, the bank being mapped
	farcall(gb, BANK_TreasurePals, ADDR_CopyHLToDE_Short,
		[&] { copy_short(gb, RomPtr(gb, BANK_TreasurePals, pal.pals), mem.ob_pals(7), PAL_SIZE); });
	bankswitch(gb, bank, ADDR_LoadCollectedTreasurePal_ClearScreen);
}

void load_collected_treasure_pal_level(GB *gb)
{
	Memory mem(gb);
	WramBank mapped(gb, BANK_wLevelTreasurePals);
	TreasurePal pal = treasure_pal(gb);
	uint8_t bank = mem.rom_bank();
	bankswitch(gb, BANK_TreasurePals, ADDR_LoadCollectedTreasurePal_Level);
	uint8_t offset = static_cast<uint8_t>(pal.index * 8);
	// in its page, for any index
	uint8_t *dest = &mem.in_page(mem.ob_pals(4), offset);
	farcall(gb, BANK_TreasurePals, ADDR_CopyHLToDE_Short, [&] { copy_short(gb, RomPtr(gb, BANK_TreasurePals, pal.pals), dest, PAL_SIZE); });
	mem[rOBPI] = static_cast<uint8_t>(OBPI_AUTOINC | (4 * PAL_SIZE) | offset);
	apply_ob_pal(gb, RomPtr(gb, BANK_TreasurePals, pal.pals));
	bankswitch(gb, bank, ADDR_LoadCollectedTreasurePal_Level);
}

// the palette index register at palette `first` (times 8, in a byte),
// auto-incrementing
static void select_pal(GB *gb, bool bg, uint8_t first)
{
	Memory mem(gb);
	mem[bg ? rBGPI : rOBPI] = static_cast<uint8_t>((first * 8) | BGPI_AUTOINC);
}

uint16_t set_pals(GB *gb, bool bg, uint16_t src, uint8_t count, uint8_t first, uint8_t *last, int code_bank)
{
	Memory mem = Memory::in(gb, code_bank);
	select_pal(gb, bg, first);
	uint8_t v = 0;
	for (int i = 0; i < (count ? count : 256); i++) {
		for (int j = 0; j < PAL_SIZE; j++)
			mem[bg ? rBGPD : rOBPD] = v = mem[src++];
	}
	if (last)
		*last = v;
	return src;
}

void black_out_pals(GB *gb, bool bg, uint8_t count, uint8_t first)
{
	Memory mem(gb);
	select_pal(gb, bg, first);
	for (int i = 0; i < (count ? count : 256); i++) {
		for (int j = 0; j < PAL_SIZE; j++)
			mem[bg ? rBGPD : rOBPD] = 0;
	}
}

void copy_and_apply_ob_pals(GB *gb, uint16_t src, Place dest, uint8_t count, uint8_t first, int code_bank)
{
	Memory mem(gb);
	RomPtr from = code_bank < 0 ? RomPtr::mapped(gb, src) : RomPtr(gb, static_cast<uint8_t>(code_bank), src);
	copy_short(gb, from, dest, static_cast<uint8_t>(count * 8));
	mem[rOBPI] = static_cast<uint8_t>((first * 8) | OBPI_AUTOINC);
	for (int i = 0; i < (count ? count : 256); i++)
		from = apply_ob_pal(gb, from);
}

} // namespace wl3::home
