// Lifted by magic: Wario rises until he hits a ceiling.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class Magic : Transformed {
public:
	explicit Magic(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP4_BANK) {}

	void enter_rising();

	void update_rising();
	void update_stopping();
	void update_recovering() { recover(); }
};

} // namespace wl3::level::wario
