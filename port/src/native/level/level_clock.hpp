// The Time Attack clock.
#pragma once

#include "level_part.hpp"

namespace wl3::level {

class LevelClock : public LevelPart {
public:
	explicit LevelClock(GB *gb) : LevelPart(gb, BANK_TickLevelTime) {}

	void tick(); // a frame on, in Time Attack; it stops at 59:59

private:
	// wLevelTime, in BCD
	enum { MINUTES, SECONDS, FRAMES };

	Byte part(int n) const { return mem_[static_cast<uint16_t>(wLevelTime + n)]; }
	bool count(int n); // true at 60
};

} // namespace wl3::level
