// Split Wario: cut in two by a blade, he's thrown back, falls apart and
// puts himself together.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Split : Transformed {
public:
	explicit Split(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP4_BANK) {}

	void enter_hit();

	void update_hit();
	void update_knocked_back();
	void update_falling_apart();
	void update_falling_apart_airborne();

private:
	void land_apart();
	void put_together();
};

} // namespace wl3::level::wario
