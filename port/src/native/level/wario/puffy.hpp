// Puffy Wario: blown up like a balloon, he rises until he hits a ceiling.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Puffy : Transformed {
public:
	explicit Puffy(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void enter_inflating();

	void update_inflating();
	void update_rising();
	void update_turning();
	void update_deflating();

private:
	void enter_rising();
	void enter_turning();
	void enter_deflating();
	bool float_up(uint8_t state); // false if that ended the state
};

} // namespace wl3::level::wario
