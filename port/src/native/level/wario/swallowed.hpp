// Swallowed by an enemy, then launched across the room into a wall.
#pragma once

#include "transformed.hpp"

namespace wl3::level::wario {

class Swallowed : Transformed {
public:
	explicit Swallowed(GB *gb) : Transformed(gb, BANK_UpdateWarioStates_Group4) {}

	void enter();
	void enter_launched();

	void update();
	void update_launched();
	void update_crash();
};

} // namespace wl3::level::wario
