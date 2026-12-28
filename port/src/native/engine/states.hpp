// What each state of the game (wState) does in a frame.
#pragma once

#include "../native.hpp"

namespace wl3 {

namespace title {
void run_title(GB *gb);
void run_game_over(GB *gb);
} // namespace title

namespace overworld {
void run_overworld(GB *gb);
void run_epilogue(GB *gb);
} // namespace overworld

namespace level {
void run_level(GB *gb);
void run_collect_key(GB *gb);
} // namespace level

namespace clear { void run_clear_screen(GB *gb); }
namespace pause { void run_pause_menu(GB *gb); }
namespace action_help { void run_action_help(GB *gb); }

namespace golf {
void run_golf(GB *gb);
void run_golf_building(GB *gb);
} // namespace golf

namespace screens {
void run_credits(GB *gb);
void run_gb_incompatible(GB *gb);
void run_language_selection(GB *gb);
void run_perfect(GB *gb);
} // namespace screens

} // namespace wl3
