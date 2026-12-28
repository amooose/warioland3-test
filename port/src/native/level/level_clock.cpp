// The Time Attack clock (tick_time.asm)
#include "level_clock.hpp"

namespace wl3::level {

bool LevelClock::count(int n)
{
	// add 1 / daa, which also puts right a digit past 9
	const uint8_t before = part(n);
	unsigned value = before + 1u;
	if (value > 0x99)
		value += 0x60;
	if ((before & 0x0f) == 0x0f || (value & 0x0f) > 9)
		value += 0x06;
	part(n) = static_cast<uint8_t>(value);
	return static_cast<uint8_t>(value) >= 0x60;
}

void LevelClock::tick()
{
	if (!(mem_.game_mode_flags() & (1 << MODE_TIME_ATTACK_F)) || mem_.level_end_screen())
		return;
	for (int n : {FRAMES, SECONDS}) {
		if (!count(n))
			return;
		part(n) = 0;
	}
	if (!count(MINUTES))
		return;
	part(MINUTES) = 0x59;
	part(SECONDS) = 0x59;
}

void tick_level_time(GB *gb) { LevelClock(gb).tick(); }

} // namespace wl3::level

// No caller reads a register it leaves
PORT_EX(TickLevelTime, 0, ALL_REGISTERS) { wl3::level::tick_level_time(gb); }
