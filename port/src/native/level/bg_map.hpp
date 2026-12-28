// The BG map address of a place in the level, also left in wBGPtr
#pragma once

#include "../native.hpp"

namespace wl3::level {

uint16_t block_bg_ptr(GB *gb); // of wBlockPos
uint16_t wario_bg_ptr(GB *gb); // of Wario, 24 pixels up

} // namespace wl3::level
