// Wario fading away; once invisible he's played like normal Wario.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class TurningInvisible : Transformed {
public:
	explicit TurningInvisible(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void enter();
	void update();
};

} // namespace wl3::level::wario
