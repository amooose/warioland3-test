// Snowman Wario, who becomes a snowball on a slope: it grows as it rolls
// and breaks against a wall.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Snowman : Transformed {
public:
	explicit Snowman(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP4_BANK) {}

	void enter_start();
	void enter_bumped();

	void update_start();
	void update_standing();
	void update_walking();
	void update_turning();
	void update_airborne();
	void update_landing();
	void update_bumped();

	void update_rolling();
	void update_rolling_airborne();
	void update_crash();

private:
	// The snowball's (wTransformationProgress)
	enum Size : uint8_t { NO_SNOWBALL, SMALL, MEDIUM, BIG };

	void enter_standing();
	void enter_walking();
	void enter_turning();
	void jump();
	void fall();
	void enter_airborne(Animation animation);
	void land();
	void walk_by_input();

	void become_snowball();
	void enter_rolling();
	void enter_crash();
	void grow();
	void limit_roll() { cap_walk(0x18, 0x14); }
};

} // namespace wl3::level::wario
