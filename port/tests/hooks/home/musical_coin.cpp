// The tests' entry points into home/musical_coin.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/musical_coin.cpp"
#include "flags.hpp"
#include "hook.hpp"

// nz if collected (Func_9aaf4, C++, reads nothing else)
PORT_EX(CheckLevelMusicalCoinFlag, 0, ALL_REGISTERS & ~(R_A | R_F))
{
	gb->cpu.a = wl3::home::level_musical_coins_collected(gb);
	gb->cpu.f = wl3::flags::and_(gb->cpu.a);
}

PORT_EX(ResumeNormalVolume, 0, ALL_REGISTERS) { wl3::home::resume_normal_volume(gb); }
