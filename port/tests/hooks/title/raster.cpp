// The tests' entry points into title/raster.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/title/raster.cpp"
#include "flags.hpp"
#include "hook.hpp"

using namespace wl3::title;
namespace flags = wl3::flags;

// a = wceef and its and, or the last layer's wSCX after WaitNextHBlank's
// and STAT_MODE
PORT_EX(PanIntroBackgroundLayers, 0, ALL_REGISTERS & ~(R_A | R_F))
{
	if (pan_intro_background_layers(gb)) {
		gb->cpu.a = wl3::state::Screen(gb).scx();
		gb->cpu.f = FLAG_Z | FLAG_H;
	} else {
		gb->cpu.a = wl3::state::Save(gb).restored_save_copies();
		gb->cpu.f = flags::and_(gb->cpu.a);
	}
}
// a = the language and its and, or the last rSCY and its add
PORT_EX(AdjustJapaneseTimeAttackDescriptionWindow, 0, ALL_REGISTERS & ~(R_A | R_F))
{
	uint8_t last = 0;
	if (adjust_japanese_time_attack_description_window(gb, &last)) {
		gb->cpu.a = static_cast<uint8_t>(last + 0x07);
		gb->cpu.f = flags::add(last, 0x07);
	} else {
		gb->cpu.a = wl3::state::Progress(gb).language();
		gb->cpu.f = flags::and_(gb->cpu.a);
	}
}
