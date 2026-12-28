// The levels' musical coins (src/home/musical_coin.asm), and the volume
// after their jingle.
#include "../flags.hpp"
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

// nz if collected (Func_9aaf4, C++, reads nothing else)
PORT_EX(CheckLevelMusicalCoinFlag, 0, ALL_REGISTERS & ~(R_A | R_F))
{
	gb->cpu.a = wl3::home::level_musical_coins_collected(gb);
	gb->cpu.f = wl3::flags::and_(gb->cpu.a);
}

PORT_EX(ResumeNormalVolume, 0, ALL_REGISTERS) { wl3::home::resume_normal_volume(gb); }
