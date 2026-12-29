// clear/musical_coin_flags (src/engine/clear/musical_coin_flags.asm): the
// level's musical coin flag, which home code calls (the rest is C++,
// src/native/clear).
#include "../native.hpp"
#include "../home/system.hpp"

namespace wl3::home {

// _CheckLevelMusicalCoinFlag: wMusicalCoinFlags' bit for wOWLevel (the
// asm rotates the byte to it and back, leaving it as it was)
bool level_musical_coin_flag(GB *gb)
{
	const state::Progress progress(gb);
	auto level = static_cast<uint8_t>(progress.ow_level() - 1);
	return progress.musical_coin_flags(level >> 3) >> (level & 0x07) & 1;
}

} // namespace wl3::home
