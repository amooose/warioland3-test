// The levels' musical coins (src/home/musical_coin.asm), and the volume
// after their jingle.
#include "../routines.hpp"
#include "memory.hpp"
#include "system.hpp"

namespace wl3::home {

bool level_musical_coins_collected(GB *gb)
{
	bool collected = false;
	farcall(gb, BANK__CheckLevelMusicalCoinFlag, ADDR__CheckLevelMusicalCoinFlag,
		[&] { collected = level_musical_coin_flag(gb); });
	return collected;
}

void resume_normal_volume(GB *gb)
{
	audio::execute_audio_mod(gb, AUDIOMOD_VOLUME, 0x40, SFX_CHANNELS, MUSIC_CHANNELS >> 4); // 1.0q6
	audio::update(gb);
}

} // namespace wl3::home
