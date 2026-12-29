// The language selection's V-Blank function (language_selection/vblank.asm).
#include "../home/vblank_routines.hpp"
#include "../home/memory.hpp"

namespace wl3::screens {

namespace {

class LanguageSelectionVBlank : public home::VBlankFunction {
public:
	explicit LanguageSelectionVBlank(GB *gb) : VBlankFunction(gb) {}

	// VBlank_LanguageSelection.Func, as copied to wVBlankFunc, plain over
	// memory (the V-Blank handler pushes and pops every register around
	// it): the queued palette change (clear_tiles_queued bit 7) puts the chosen
	// language's row in palette 7 and the other in 6, then the scroll and
	// hTransferVirtualOAM (a = wVirtualOAM's page)
	void run()
	{
		uint8_t queued = game_.clear_tiles_queued();
		if (queued & 0x80) {
			bool japanese = static_cast<uint8_t>((queued & 0x7f) - 1) != 0;
			display_.use_vram(1); // BANK("VRAM1")
			home::fill(gb_, v0BGMap0 + 7 * TILEMAP_WIDTH + 5, japanese ? 0x07 : 0x06, 13);
			home::fill(gb_, v0BGMap0 + 9 * TILEMAP_WIDTH + 5, japanese ? 0x06 : 0x07, 13);
			game_.clear_tiles_queued() &= 0x7f;
		}
		scroll();
		transfer_sprites();
	}
};

} // namespace

const VBlankRoutine VBLANK_LANGUAGE_SELECTION{VBLANK_ROUTINE(VBlank_LanguageSelection__Func, VBlank_LanguageSelection__end),
	[](GB *gb) { LanguageSelectionVBlank(gb).run(); }};

} // namespace wl3::screens
