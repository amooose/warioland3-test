// The time attack's best time list (bank56.asm).
#pragma once

#include "map_part.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

class BestTimes : public MapPart {
public:
	explicit BestTimes(GB *gb) : MapPart(gb, rom::PRINT_BEST_TIMES_BANK) {}

	void init(); // _InitBestTimeList
	void update(); // _BestTimeList

private:
	void print_times(); // PrintBestTimes
	void print_time(uint8_t level); // PrintBestTimes.PrintLevelTime
	void auto_scroll();
};

} // namespace wl3::overworld
