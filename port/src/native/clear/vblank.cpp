// clear/vblank (src/engine/clear/vblank.asm): the clear screens' V-Blank
// functions.
#include "../home/vblank.hpp"

namespace wl3::clear {

namespace {

class VBlank : public home::VBlankFunction {
public:
	explicit VBlank(GB *gb) : VBlankFunction(gb) {}

	// The clear screens' V-Blank functions, as copied to wVBlankFunc,
	// plain over memory: the V-Blank handler pushes and pops every register
	// around them. They call hTransferVirtualOAM (a = wVirtualOAM's page)
	// at the end.

	// a tile's bit plane rotated down a row: from src (its last row's byte)
	// up, each byte the one 2 above (dec l and dec e x2 stay in the page)
	void rotate_tile_plane(uint16_t src)
	{
		uint8_t last = mem_[src];
		uint16_t at = src;
		uint8_t from = static_cast<uint8_t>(src - 2);
		for (int i = 0; i < TILE_SIZE - 1; i++) {
			mem_[at] = mem_[static_cast<uint16_t>((src & 0xff00) | from)];
			at = static_cast<uint16_t>(at - 1); // ld [hld], a
			at = static_cast<uint16_t>((at & 0xff00) | static_cast<uint8_t>(at - 1)); // dec l
			from = static_cast<uint8_t>(from - 2);
		}
		mem_[at] = last;
	}

	// VBlank_ClearScreen.Func: the scroll, and tile $71's rows rotated
	void clear_screen()
	{
		scroll();
		mem_[rVBK] = 0;
		rotate_tile_plane(v0Tiles2 + 0x71 * TILE_SIZE + (TILE_SIZE - 2));
		rotate_tile_plane(v0Tiles2 + 0x71 * TILE_SIZE + (TILE_SIZE - 1));
		transfer_sprites();
	}

	// the queue's next (big-endian address, byte) entry at at
	uint16_t write_queued(uint16_t at)
	{
		uint16_t dest = mem_.word_be(at);
		mem_[dest] = mem_[at + 2];
		return static_cast<uint16_t>(at + 3);
	}

	// VBlank_MusicalCoinsScreen.Func: the scroll, and the queued writes
	// (wcee4 bit 7): an attribute (with its low bits set) or two tiles
	void musical_coins()
	{
		scroll();
		uint8_t queued = mem_.unk_cee4();
		if (queued & 0x80) {
			if (queued & 0x7f) { // .asm_d47d9
				mem_[rVBK] = 1; // BANK("VRAM1")
				write_queued(wBGMapTileVRAM0Queue);
			} else {
				write_queued(write_queued(wBGMapTileVRAM0Queue));
			}
			mem_.unk_cee4() &= 0x7f;
		}
		transfer_sprites();
	}
};

} // namespace

} // namespace wl3::clear

using wl3::clear::VBlank;

PORT_LOCAL_EX(VBlank_ClearScreen, Func, 0, ALL_REGISTERS) { VBlank(gb).clear_screen(); }
PORT_LOCAL_EX(VBlank_MusicalCoinsScreen, Func, 0, ALL_REGISTERS) { VBlank(gb).musical_coins(); }
