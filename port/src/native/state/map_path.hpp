// Wario's way across the map.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class MapPath : public Storage {
public:
	using Storage::Storage;

	uint8_t &next_map_side() const { return field<uint8_t, 2>(wNextMapSide); }
	uint8_t &temp_unlockable_connection_id() const { return field<uint8_t, 2>(wTempUnlockableConnectionID); }
	uint8_t &cur_map_side() const { return field<uint8_t, 2>(wCurMapSide); }
	uint8_t &map_side_level_id() const { return field<uint8_t, 2>(wMapSideLevelID); }
	Little16 &unlocked_level_arrows_ptr() const { return field<Little16, 2>(wUnlockedLevelArrowsPtr); }
	uint8_t &level1() const { return field<uint8_t, 2>(wLevel1); }
	uint8_t &level2() const { return field<uint8_t, 2>(wLevel2); }
	uint8_t &owy_coord1() const { return field<uint8_t, 2>(wOWYCoord1); }
	uint8_t &owx_coord1() const { return field<uint8_t, 2>(wOWXCoord1); }
	uint8_t &owy_coord2() const { return field<uint8_t, 2>(wOWYCoord2); }
	uint8_t &owx_coord2() const { return field<uint8_t, 2>(wOWXCoord2); }
	uint8_t &target_y() const { return field<uint8_t, 2>(w2d06f); }
	uint8_t &target_x() const { return field<uint8_t, 2>(w2d070); }
	uint8_t &ow_path_shape() const { return field<uint8_t, 2>(wOWPathShape); }
	uint8_t &leg() const { return field<uint8_t, 2>(w2d072); }
	uint8_t &level_arrow_directions1() const { return field<uint8_t, 2>(wLevelArrowDirections1); }
	uint8_t &level_arrow_tiles1() const { return field<uint8_t, 2>(w2d074); }
	uint8_t &level_arrow_directions2() const { return field<uint8_t, 2>(wLevelArrowDirections2); }
	uint8_t &level_arrow_tiles2() const { return field<uint8_t, 2>(w2d076); }
	uint8_t &accessible_map_sides() const { return field<uint8_t, 2>(wAccessibleMapSides); }
	uint8_t &queued_map_tiles() const { return field<uint8_t, 2>(w2d07f); }
	uint8_t &tile_to_place_in_ow() const { return field<uint8_t, 2>(wTileToPlaceInOW); }
	uint8_t &attr_to_place_in_ow() const { return field<uint8_t, 2>(wAttrToPlaceInOW); }
	uint8_t &line_flags() const { return field<uint8_t, 2>(w2d0a0); }
	uint8_t &line_steps_left() const { return field<uint8_t, 2>(w2d0a1); }
	uint8_t &line_longer() const { return field<uint8_t, 2>(w2d0a2); }
	uint8_t &line_accumulated() const { return field<uint8_t, 2>(w2d0a3); }
	uint8_t &line_shorter() const { return field<uint8_t, 2>(w2d0a4); }
	uint8_t &line_step_y() const { return field<uint8_t, 2>(w2d0a5); }
	uint8_t &line_step_x() const { return field<uint8_t, 2>(w2d0a6); }
	uint8_t &owy_distance() const { return field<uint8_t, 2>(wOWYDistance); }
	uint8_t &owx_distance() const { return field<uint8_t, 2>(wOWXDistance); }
	uint8_t &preview_frames() const { return field<uint8_t, 2>(w2d0e2); }
	uint8_t &preview_step() const { return field<uint8_t, 2>(w2d0e3); }
	uint8_t &ow_allowed_d_pad_input() const { return field<uint8_t, 2>(wOWAllowedDPadInput); }
	uint8_t &shown_level_arrows() const { return field<uint8_t, 2>(w2d10c); }
	uint8_t &map_step_sfx_frames() const { return field<uint8_t, 2>(w2d10d); }
	uint8_t &map_run() const { return field<uint8_t, 2>(w2d10e); }
	uint8_t &preview_arrows() const { return field<uint8_t, 2>(w2d800); }
	uint8_t &moved_preview_arrow() const { return field<uint8_t, 2>(w2d880); }
	uint8_t &preview_arrow_index() const { return field<uint8_t, 2>(w2d88b); }
	uint8_t &preview_wario_y() const { return field<uint8_t, 2>(w2d88e); }
	uint8_t &preview_wario_x() const { return field<uint8_t, 2>(w2d88f); }
	// the path preview's: this level's paths
	Little16 &preview_level_paths() const { return field<Little16, BANK_w2d889>(w2d889); }
	uint8_t &preview_arrow_wait() const { return field<uint8_t, BANK_w2d880>(w2d880 + 8); }

	SceneObject preview_arrow() const; // the path preview's arrow being moved
	SceneObject preview_arrow(int n) const; // and each one's slot
	uint8_t *preview_arrow_slot(int n) const { return &preview_arrows() + n * 0x20; } // $20 bytes
};

} // namespace wl3::state
