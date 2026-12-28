// The save screens' V-Blank functions (pause/save/vblank.asm).
#include "../home/vblank.hpp"

namespace wl3::pause {

namespace {

class SaveVBlank : public home::VBlankFunction {
public:
	explicit SaveVBlank(GB *gb) : VBlankFunction(gb) {}

	// The save screens' V-Blank functions, as copied to wVBlankFunc (see
	// ram_code.c), plain over memory: the V-Blank handler pushes and pops
	// every register around them.
	void saving() { transfer_sprites(); }

	// VBlank_SaveScreen.Func: the queued tile (wcee4 bit 7; its big-endian
	// address in wBGMapTileVRAM0Queue): tile $02, palette 5
	void save_screen()
	{
		if (mem_.unk_cee4() & 0x80) {
			uint16_t at = mem_.word_be(wBGMapTileVRAM0Queue);
			mem_[rVBK] = 1; // BANK("VRAM1")
			mem_[at] = 0x05; // pal
			mem_[rVBK] = 0;
			mem_[at] = 0x02;
			mem_.unk_cee4() &= 0x7f;
		}
		transfer_sprites();
	}
};

} // namespace

} // namespace wl3::pause

using wl3::pause::SaveVBlank;

PORT_LOCAL_EX(VBlank_Saving, Func, 0, ALL_REGISTERS) { SaveVBlank(gb).saving(); }
PORT_LOCAL_EX(VBlank_SaveScreen, Func, 0, ALL_REGISTERS) { SaveVBlank(gb).save_screen(); }
