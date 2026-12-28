// Leaving a menu or the golf game for the level or the map (return_level.asm).
#pragma once

#include "../native.hpp"

namespace wl3::home {

void return_to_pending_level_state(GB *gb); // the level's pending sub-state
void return_to_map(GB *gb); // the overworld, by its "return to map" transition
void return_to_map_from_level(GB *gb); // the same, with the day or night to change
void return_to_level_from_golf(GB *gb); // Wario out of the door

} // namespace wl3::home
