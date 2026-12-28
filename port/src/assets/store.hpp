// The assets loaded: what the game asks for by its place in the ROM.
#pragma once

#include "assets.h"

#include <cstdint>
#include <span>
#include <unordered_map>
#include <vector>

struct Assets {
	// what the ROM has packed at each place, unpacked
	std::unordered_map<uint32_t, std::vector<uint8_t>> unpacked;
	const uint8_t *rom = nullptr; // the ROM itself, for the tests to compare with
};

namespace wl3::assets {

// The data packed at an address in the ROM, when it came from the assets'
// files. Playing from the ROM itself there's none.
inline const std::vector<uint8_t> *unpacked(const GB *gb, uint8_t bank, uint16_t address)
{
	if (!gb->assets)
		return nullptr;
	const auto found = gb->assets->unpacked.find(address < 0x4000 ? address : bank * 0x4000u + (address - 0x4000u));
	return found == gb->assets->unpacked.end() ? nullptr : &found->second;
}

} // namespace wl3::assets
