#pragma once

#include "native/native.hpp"

namespace wl3::level {

// For a test that enters partway through an update function, where the asm finds
// the object through h (or a field of it through hl): always wCurObj's in
// play, so a sample with another isn't one.
inline void through_h(GB *gb)
{
	if (gb->test.active && gb->cpu.h != wCurObj >> 8)
		gb->test.unrealistic = true;
}
inline void through_h(GB *gb, uint16_t field)
{
	if (gb->test.active && REG_HL(gb) != field)
		gb->test.unrealistic = true;
}

} // namespace wl3::level
