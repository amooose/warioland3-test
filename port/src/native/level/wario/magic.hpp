// Lifted by magic: Wario rises until he hits a ceiling.
#pragma once

#include "transformed.hpp"

namespace wl3::level::wario {

class Magic : Transformed {
public:
	explicit Magic(GB *gb) : Transformed(gb, BANK_UpdateWarioStates_Group4) {}

	void enter_rising();

	void update_rising();
	void update_stopping();
	void update_recovering() { recover(); }
};

} // namespace wl3::level::wario
