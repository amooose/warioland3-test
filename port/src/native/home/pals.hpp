// Loading and copying palettes (src/home/load_pals.asm, bg_ob_pals.asm).
#pragma once

#include "../native.hpp"

namespace wl3::home {

// Shows count palettes, from the set's first'th on; returns the last byte
uint8_t apply_pals(GB *gb, Source src, Palettes set, uint8_t first, int count);

// CopyHLToDE_Short: count bytes (0 is 256), stepping only the destination's
// low byte (it stays in its page); returns the last byte
uint8_t copy_short(GB *gb, Source src, Place dest, int count);

// 8 palettes from src to the palette data register, from palette 0
// (LoadBG/OBPalettesFromWRAM, FillWhiteBG/OBPal, ApplyTempPals1ToBGPals,
// ApplyTempPals2ToOBPals); returns the last byte
uint8_t apply_bg_pals(GB *gb, Source src);
uint8_t apply_ob_pals(GB *gb, Source src);
// all 8 palettes read back to dest (StoreBGPals, StoreOBPals); returns the
// last byte
uint8_t store_bg_pals(GB *gb, Place dest);
uint8_t store_ob_pals(GB *gb, Place dest);

void load_bg_pals(GB *gb, Source pals); // LoadPalsToTempPals1
void load_ob_pals(GB *gb, Source pals); // LoadPalsToTempPals2
void load_obj_pals(GB *gb, Source pals); // LoadObjPals: 4, to OB palettes 4-7

// Wario's palettes (in the "Wario Palettes" bank) to wTempPals2 and the
// first two OB palettes
void set_wario_pal(GB *gb, uint16_t pals); // SetWarioPal

// The collected treasure's palette, in OB palette 7 of wTempPals2 (the
// clear screen), or applied as OB palette 4 + the treasure's index (the
// level)
void load_collected_treasure_pal_clear_screen(GB *gb); // LoadCollectedTreasurePal_ClearScreen
void load_collected_treasure_pal_level(GB *gb); // LoadCollectedTreasurePal_Level

// count OB palettes from src to dest and applied from OB palette `first`
// (CopyAndApplyOBPals; a count of 0 is 256)
void copy_and_apply_ob_pals(GB *gb, uint16_t src, Place dest, uint8_t count, uint8_t first, int code_bank = -1); // src in code_bank (-1: mapped)
// SetBGPals / SetOBPals: count palettes from src, from palette `first`
// (a count of 0 is 256); returns the end of src (and
// the last byte in *last)
uint16_t set_pals(GB *gb, bool bg, uint16_t src, uint8_t count, uint8_t first, uint8_t *last = nullptr, int code_bank = -1);
// BlackOutBGPals / BlackOutOBPals: count palettes from `first` black
void black_out_pals(GB *gb, bool bg, uint8_t count, uint8_t first);

} // namespace wl3::home
