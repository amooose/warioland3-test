// The registers the original's sprite routines leave
#pragma once

#include "native/home/sprites.hpp"

namespace wl3::home {

void set_sprite_regs(GB *gb, const SpriteEnd &end);
// UpdateWarioAnimation; bank: the frameset's, or -1 for the bank mapped
void update_wario_animation_regs(GB *gb, int bank);

} // namespace wl3::home
