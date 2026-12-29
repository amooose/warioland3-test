// Wario in a bubble under water: it drifts up until it bursts, on a
// ceiling or at the surface.
#pragma once

#include "transformed.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

class InBubble : Transformed {
public:
	explicit InBubble(GB *gb) : Transformed(gb, rom::UPDATE_WARIO_STATES_GROUP3_BANK) {}

	void enter();
	void update();

private:
	void rise();
	void drift_sideways();
	void burst();
};

} // namespace wl3::level::wario
