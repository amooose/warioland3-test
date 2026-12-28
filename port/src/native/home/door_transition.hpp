// A door: the screen closes in around Wario, tile by tile, and opens again
// in the other room.
#pragma once

#include "../native.hpp"

namespace wl3::home {

void update_door_transition(GB *gb); // DoorTransition: the next step

} // namespace wl3::home
