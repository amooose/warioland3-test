// Wario in a bubble under water: it drifts up until it bursts, on a
// ceiling or at the surface.
#pragma once

#include "transformed.hpp"

namespace wl3::level::wario {

class InBubble : Transformed {
public:
	explicit InBubble(GB *gb) : Transformed(gb, BANK_UpdateWarioStates_Group3) {}

	void enter();
	void update();

private:
	void rise();
	void drift_sideways();
	void burst();
};

} // namespace wl3::level::wario
