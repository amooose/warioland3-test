// Blind Wario: the screen goes dark; bumping into something ends it.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Blind : Transformed {
public:
	explicit Blind(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP4_BANK) {}

	void enter_standing();

	void update_standing();
	void update_walking();
	void update_turning();
	void update_airborne();

private:
	void enter_walking();
	void enter_turning();
	void enter_airborne();

	void jump();
	void fall();
	void walk_by_input();
	bool bumped(uint8_t state); // into something: this state's update is over
};

} // namespace wl3::level::wario
