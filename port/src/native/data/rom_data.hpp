// A piece of the game's data: the ROM bank it's in, and its address there.
// The headers in this folder name them, one for each source file.
#pragma once

#include "../native.hpp"

namespace wl3 {

struct RomData {
	uint8_t bank;
	uint16_t addr;

	RomPtr at(GB *gb) const { return RomPtr(gb, bank, addr); }
};

#define ROM_DATA(label) {BANK_##label, ADDR_##label}

} // namespace wl3
