// Ice Skatin' Wario: frozen, he slides until he hits something.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class IceSkating : Transformed {
public:
	explicit IceSkating(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP4_BANK) {}

	void enter_start();
	void bounce_off(); // what he hit

	void update_start();
	void update_skating();
	void update_airborne();
	void update_crash();

private:
	void enter_skating();
	void enter_crash();
	void limit_speed() { cap_walk(0x14, 0x10); }
};

} // namespace wl3::level::wario
