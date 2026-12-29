// The save screens' V-Blank functions (pause/save/vblank.asm).
#include "../home/vblank_routines.hpp"

namespace wl3::pause {

namespace {

class SaveVBlank : public home::VBlankFunction {
public:
	explicit SaveVBlank(GB *gb) : VBlankFunction(gb) {}

	// The save screens' V-Blank functions, as copied to wVBlankFunc (see
	// ram_code.c), plain over memory: the V-Blank handler pushes and pops
	// every register around them.
	void saving() { transfer_sprites(); }

	// VBlank_SaveScreen.Func: the queued tile (clear_tiles_queued bit 7; its big-endian
	// address in wBGMapTileVRAM0Queue): tile $02, palette 5
	void save_screen()
	{
		if (game_.clear_tiles_queued() & 0x80) {
			uint16_t at = vblank_.queued_tile(0).at;
			display_.use_vram(1); // BANK("VRAM1")
			mem_[at] = 0x05; // pal
			display_.use_vram(0);
			mem_[at] = 0x02;
			game_.clear_tiles_queued() &= 0x7f;
		}
		transfer_sprites();
	}
};

} // namespace

const VBlankRoutine VBLANK_SAVING{VBLANK_ROUTINE(VBlank_Saving__Func, VBlank_Saving__end),
	[](GB *gb) { SaveVBlank(gb).saving(); }};
const VBlankRoutine VBLANK_SAVE_SCREEN{VBLANK_ROUTINE(VBlank_SaveScreen__Func, VBlank_SaveScreen__end),
	[](GB *gb) { SaveVBlank(gb).save_screen(); }};

} // namespace wl3::pause
