// The intro and the start menu.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Intro : public Storage {
public:
	using Storage::Storage;

	uint8_t &bgx_offset_far() const { return field<uint8_t, 0>(wIntroBGXOffsetFar); }
	uint8_t &bgx_offset_centre() const { return field<uint8_t, 0>(wIntroBGXOffsetCentre); }
	uint8_t &bgx_offset_near() const { return field<uint8_t, 0>(wIntroBGXOffsetNear); }
	uint8_t &start_menu_selection() const { return field<uint8_t, 3>(wStartMenuSelection); }
};

} // namespace wl3::state
