// A V-Blank function (the original copies one to wVBlankFunc, and the
// V-Blank interrupt runs it there): what it writes to the screen, ending
// with the sprites.
#pragma once

#include "../native.hpp"

namespace wl3::home {

// The sprites to the screen: hTransferVirtualOAM
inline void transfer_sprites(GB *gb)
{
	gb->cpu.a = static_cast<uint8_t>(wVirtualOAM >> 8);
	transfer_virtual_oam(gb);
}

class VBlankFunction {
protected:
	explicit VBlankFunction(GB *gb) : gb_(gb), mem_(gb) {}

	void scroll()
	{
		mem_[rSCY] = mem_.scy();
		mem_[rSCX] = mem_.scx();
	}
	void transfer_sprites() { home::transfer_sprites(gb_); }

	GB *gb_;
	Memory mem_;
};

} // namespace wl3::home
