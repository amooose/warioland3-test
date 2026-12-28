// The tests' entry points into clear/musical_coin_flags.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/clear/musical_coin_flags.cpp"
#include "hook.hpp"

// b = TRUE if set (CheckLevelMusicalCoinFlag, C++, reads nothing else)
PORT_EX(_CheckLevelMusicalCoinFlag, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = wl3::home::level_musical_coin_flag(gb); }
