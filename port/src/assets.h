// The game's data in files (src/assets): extracted once from the player's
// own ROM, and loaded in its place.
#ifndef WL3_ASSETS_H
#define WL3_ASSETS_H

#include "gb.h"

#ifdef __cplusplus
extern "C" {
#endif

// What's wrong is reported on stderr.
bool assets_exist(const char *folder);
bool assets_extract(const uint8_t *rom, size_t rom_size, const char *folder);
// The game's data where the ROM has it, without the original's code
bool assets_load(GB *gb, const char *folder);

#if WL3_INTERPRETER
// For the tests: each read of the assets is compared with the ROM, and a
// different byte (one that's in none of them) reported.
void assets_compare_with(GB *gb, const uint8_t *rom);
// Back to that ROM, to run the original's code
void assets_put_back_rom(GB *gb);
void assets_check_read(const GB *gb, size_t rom_offset);
#else
static inline void assets_check_read(const GB *gb, size_t rom_offset) {}
#endif

#ifdef __cplusplus
}
#endif

#endif
