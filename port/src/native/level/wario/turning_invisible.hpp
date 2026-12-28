// Wario fading away; once invisible he's played like normal Wario.
#pragma once

#include "transformed.hpp"

namespace wl3::level::wario {

class TurningInvisible : Transformed {
public:
	explicit TurningInvisible(GB *gb) : Transformed(gb, BANK_UpdateWarioStates_Group3) {}

	void enter();
	void update();
};

} // namespace wl3::level::wario
