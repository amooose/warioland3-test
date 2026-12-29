// The bars over the map.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class MapBars : public Storage {
public:
	using Storage::Storage;

	uint8_t &bar_transition_param() const { return field<uint8_t, 2>(w2d02c); }
	uint8_t &ow_bars_state() const { return field<uint8_t, 2>(wOWBarsState); }
	uint8_t &ow_bars_state_counter() const { return field<uint8_t, 2>(wOWBarsStateCounter); }
	uint8_t &top_bar_selection() const { return field<uint8_t, 2>(wTopBarSelection); }
	uint8_t &top_bar_selectable_buttons() const { return field<uint8_t, 2>(wTopBarSelectableButtons); }
	uint8_t &bottom_bar_action() const { return field<uint8_t, 2>(wBottomBarAction); }
	uint8_t &bottom_bar_state() const { return field<uint8_t, 2>(wBottomBarState); }
	uint8_t &magnifying_glass_counter() const { return field<uint8_t, 2>(wMagnifyingGlassCounter); }
	uint8_t &level_name_state() const { return field<uint8_t, 2>(w2d0e0); }
	uint8_t &bottom_bar_flags() const { return field<uint8_t, 2>(wBottomBarFlags); }
};

} // namespace wl3::state
