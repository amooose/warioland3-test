// The credits' V-Blank function (credits.asm). See credits.cpp.
#include "../home/vblank.hpp"
#include "../home/memory.hpp"
#include "../home/pals.hpp"

namespace wl3::screens {

namespace {

class CreditsVBlank : public home::VBlankFunction {
public:
	explicit CreditsVBlank(GB *gb) : VBlankFunction(gb) {}

	// VBlank_160439.Func, as copied to wVBlankFunc, plain over memory: the
	// V-Blank handler pushes and pops every register around it. The
	// scroll, then the step wcee4 bit 7 asks for: 1 the text line, 2 the
	// palettes and the window, else the line's attributes and blanks (then
	// step 1); hTransferVirtualOAM (a = wVirtualOAM's page) at the end.
	void run()
	{
		scroll();
		uint8_t step = mem_.unk_cee4();
		if (step & 0x80) {
			uint16_t bg_map = static_cast<uint16_t>(mem_.credits_bg_map_ptr() << 8 | mem_.bg_pointer().lo());
			switch (step & 0x7f) {
			case 1: // .write_text, to the '\n' (the e of de wraps in its page)
				for (uint16_t src = wCreditsTextBuffer;; src++) {
					uint8_t c = mem_[src];
					if (c == 0x7f)
						break;
					mem_[bg_map] = c;
					bg_map = static_cast<uint16_t>((bg_map & 0xff00) | static_cast<uint8_t>(bg_map + 1));
				}
				mem_.unk_cee4() &= 0x7f;
				break;
			case 2: // .asm_160499
				home::apply_bg_pals(gb_, wTempPals1);
				home::apply_ob_pals(gb_, wTempPals2);
				mem_[rLCDC] |= LCDC_WIN_ON | LCDC_WIN_9C00;
				mem_.unk_cee4() &= 0x7f;
				break;
			default:
				mem_[rVBK] = 1; // BANK("VRAM1")
				home::copy(gb_, wCreditsTextPals, bg_map, CREDITS_TEXT_LENGTH);
				mem_[rVBK] = 0;
				home::fill(gb_, bg_map, 0x7e, CREDITS_TEXT_LENGTH);
				mem_.unk_cee4() = 0x01 | (1 << 7);
				break;
			}
		}
		transfer_sprites();
	}
};

} // namespace

} // namespace wl3::screens

using wl3::screens::CreditsVBlank;

PORT_LOCAL_EX(VBlank_160439, Func, 0, ALL_REGISTERS) { CreditsVBlank(gb).run(); }
