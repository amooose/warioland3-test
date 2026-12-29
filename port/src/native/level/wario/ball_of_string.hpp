// Ball o' String Wario: wrapped up by a spider, he rolls from wall to wall
// until the string comes off.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class BallOfString : Transformed {
public:
	explicit BallOfString(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void enter_wrapping();
	void bounce_off(); // what he hit

	void update_wrapping();
	void update_rolling();
	void update_airborne();
	void update_knocked_back();
	void update_unwrapping();
	void update_dizzy() { recover_after_animation(OAM1); }

private:
	void enter_rolling();
	void enter_knocked_back();
	void enter_unwrapping();
	void enter_dizzy();
	void fall();
	void limit_roll() { cap_walk(0x18, 0x14); }
};

} // namespace wl3::level::wario
