// An object touching Wario.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Interaction : public Storage {
public:
	using Storage::Storage;

	uint8_t &unused_c1b8() const { return field<uint8_t, 0>(wUnused_c1b8); }
	uint8_t &interaction_type() const { return field<uint8_t, 0>(wObjInteractionType); }
	uint8_t &coll_box_top() const { return field<uint8_t, 0>(wObjCollBoxTop); }
	uint8_t &coll_box_bottom() const { return field<uint8_t, 0>(wObjCollBoxBottom); }
	uint8_t &coll_box_left() const { return field<uint8_t, 0>(wObjCollBoxLeft); }
	uint8_t &coll_box_right() const { return field<uint8_t, 0>(wObjCollBoxRight); }
	uint8_t &screen_y_pos() const { return field<uint8_t, 0>(wObjScreenYPos); }
	uint8_t &screen_x_pos() const { return field<uint8_t, 0>(wObjScreenXPos); }
	uint8_t &interaction_side() const { return field<uint8_t, 0>(wInteractionSide); }
	uint8_t &depth_above() const { return field<uint8_t, 0>(wc1c1); }
	uint8_t &depth_below() const { return field<uint8_t, 0>(wc1c2); }
	uint8_t &depth_on_right() const { return field<uint8_t, 0>(wc1c3); }
	uint8_t &depth_on_left() const { return field<uint8_t, 0>(wc1c4); }
	uint8_t &direction() const { return field<uint8_t, 0>(wObjDirection); }
};

} // namespace wl3::state
