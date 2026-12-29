// Action Help's palettes (see pals.hpp), and the V-Blank function it
// copies to wVBlankFunc.
#include "pals.hpp"

#include "../home/vblank_routines.hpp"
#include "../home/memory.hpp"
#include "../home/pals.hpp"
#include "../home/sprites.hpp"
#include "../data/action_help/pals.hpp"

namespace wl3::action_help {

namespace {

Source own(GB *gb, Source src) { return src.in_romx() ? Source(RomPtr(gb, PALS_BANK, src.address())) : src; }

// For a main power-up (the special ones show as they are): whether Wario
// hasn't got it yet, so its colours are blacked out.
enum class PowerUp { SPECIAL, MISSING, OWNED };

PowerUp power_up(GB *gb)
{
	uint8_t shown = state::ActionHelp(gb).power_up();
	if (shown >= NUM_MAIN_POWER_UPS)
		return PowerUp::SPECIAL;
	return (state::Progress(gb).power_up_level() & POWER_UP_MASK) < shown ? PowerUp::MISSING : PowerUp::OWNED;
}

} // namespace

void load_ob_pals(GB *gb)
{
	const state::Screen screen(gb);
	Source src = pals::LOAD_OB.at(gb);
	switch (power_up(gb)) {
	case PowerUp::SPECIAL:
		return;
	case PowerUp::MISSING:
		home::fill(gb, screen.ob_pals(), 0, 2 * PAL_SIZE);
		home::fill(gb, screen.ob_pals(3), 0, 5 * PAL_SIZE);
		src = screen.ob_pals();
		break;
	case PowerUp::OWNED:
		home::copy_short(gb, src, screen.ob_pals(), 8 * PAL_SIZE);
		break;
	}
	home::apply_pals(gb, own(gb, src), Palettes::SPRITES, 0, 8);
}

void load_ob_pals_4_to_7(GB *gb)
{
	const state::Screen screen(gb);
	Source src = pals::LOAD_OB.at(gb) + 4 * PAL_SIZE;
	switch (power_up(gb)) {
	case PowerUp::SPECIAL:
		return;
	case PowerUp::MISSING:
		home::fill(gb, screen.ob_pals(4), 0, PAL_SIZE);
		home::fill(gb, screen.ob_pals(7), 0, PAL_SIZE);
		src = screen.ob_pals(4);
		break;
	case PowerUp::OWNED:
		home::copy_short(gb, src, screen.ob_pals(4), PAL_SIZE);
		home::copy_short(gb, pals::LOAD_OB.at(gb) + 7 * PAL_SIZE, screen.ob_pals(7), PAL_SIZE);
		break;
	}
	home::apply_pals(gb, own(gb, src), Palettes::SPRITES, 4, 4);
}

void load_bg_pals(GB *gb, uint16_t pals)
{
	home::copy_short(gb, RomPtr(gb, PALS_BANK, pals), state::Screen(gb).bg_pals(), 8 * PAL_SIZE);
	home::apply_pals(gb, RomPtr(gb, PALS_BANK, pals), Palettes::BACKGROUND, 0, 8);
}

void load_pals_with_water(GB *gb)
{
	state::ActionHelp(gb).blacked_out() = 0;
	load_bg_pals(gb, pals::LOAD_PALS_WITH_WATER);
	load_ob_pals(gb);
}

void load_pals_without_water(GB *gb)
{
	state::ActionHelp(gb).blacked_out() = 0;
	load_bg_pals(gb, pals::LOAD_PALS_WITHOUT_WATER);
	load_ob_pals(gb);
}

void load_blacked_out_bg_pals(GB *gb)
{
	state::ActionHelp(gb).blacked_out() = TRUE;
	load_bg_pals(gb, pals::LOAD_BLACKED_OUT_BG);
}

namespace {

class ActionHelpVBlank : public home::VBlankFunction {
public:
	explicit ActionHelpVBlank(GB *gb) : VBlankFunction(gb) {}

	// VBlank_1fb6b7.Func, as copied to wVBlankFunc, plain over memory: the
	// V-Blank handler pushes and pops every register around it. The pending
	// DMA (wPendingDMASourceBank, then the source, destination bank and
	// destination, and the length), the scroll, then hTransferVirtualOAM
	// (a = wVirtualOAM's page).
	void run()
	{
		if (vblank_.is_dma_transfer_pending()) {
			home::pending_vram_dma(gb_);
			vblank_.is_dma_transfer_pending() = 0;
		}
		scroll();
		transfer_sprites();
	}
};

} // namespace

const VBlankRoutine VBLANK_ACTION_HELP{VBLANK_ROUTINE(VBlank_1fb6b7__Func, VBlank_1fb6b7__end),
	[](GB *gb) { ActionHelpVBlank(gb).run(); }};

} // namespace wl3::action_help
