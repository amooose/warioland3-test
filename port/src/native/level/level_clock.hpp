// The Time Attack clock.
#pragma once

#include "level_part.hpp"
#include "../data/named.hpp"

namespace wl3::level {

class LevelClock : public LevelPart {
public:
	explicit LevelClock(GB *gb) : LevelPart(gb, rom::TICK_LEVEL_TIME_BANK) {}

	void tick(); // a frame on, in Time Attack; it stops at 59:59

private:
	// wLevelTime, in BCD
	enum { MINUTES, SECONDS, FRAMES };

	uint8_t &part(int n) const { return progress_.level_time(n); }
	bool count(int n); // true at 60
};

} // namespace wl3::level
