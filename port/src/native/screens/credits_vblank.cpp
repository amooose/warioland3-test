// The credits' V-Blank function (credits.asm). See credits.cpp.
#include "../home/vblank_routines.hpp"
#include "../home/memory.hpp"
#include "../home/pals.hpp"

namespace wl3::screens {

namespace {

class CreditsVBlank : public home::VBlankFunction {
public:
	explicit CreditsVBlank(GB *gb) : VBlankFunction(gb) {}

	// VBlank_160439.Func, as copied to wVBlankFunc, plain over memory: the
	// V-Blank handler pushes and pops every register around it. The
	// scroll, then the step clear_tiles_queued bit 7 asks for: 1 the text line, 2 the
	// palettes and the window, else the line's attributes and blanks (then
	// step 1); hTransferVirtualOAM (a = wVirtualOAM's page) at the end.
	void run()
	{
		scroll();
		uint8_t step = game_.clear_tiles_queued();
		if (step & 0x80) {
			uint16_t bg_map = credits_.next_row();
			switch (step & 0x7f) {
			case 1: // .write_text, to the '\n' (the e of de wraps in its page)
				for (uint32_t i = 0; i < 0x200; i++) { // (garbage may have none)
					uint8_t c = Source(&credits_.text_buffer()).read(gb_, i);
					if (c == 0x7f)
						break;
					mem_[bg_map] = c;
					bg_map = static_cast<uint16_t>((bg_map & 0xff00) | static_cast<uint8_t>(bg_map + 1));
				}
				game_.clear_tiles_queued() &= 0x7f;
				break;
			case 2: // .asm_160499
				home::apply_bg_pals(gb_, screen_.bg_pals());
				home::apply_ob_pals(gb_, screen_.ob_pals());
				display_.show(static_cast<uint8_t>(display_.layers() | LCDC_WIN_ON | LCDC_WIN_9C00));
				game_.clear_tiles_queued() &= 0x7f;
				break;
			default:
				display_.use_vram(1); // BANK("VRAM1")
				home::copy(gb_, &credits_.text_pals(), bg_map, CREDITS_TEXT_LENGTH);
				display_.use_vram(0);
				home::fill(gb_, bg_map, 0x7e, CREDITS_TEXT_LENGTH);
				game_.clear_tiles_queued() = 0x01 | (1 << 7);
				break;
			}
		}
		transfer_sprites();
	}
	state::Credits credits_{gb_};
};

} // namespace

const VBlankRoutine VBLANK_CREDITS{VBLANK_ROUTINE(VBlank_160439__Func, VBlank_160439__end),
	[](GB *gb) { CreditsVBlank(gb).run(); }};

} // namespace wl3::screens
