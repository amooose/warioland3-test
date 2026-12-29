// The animated tiles and palettes.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Animation : public Storage {
public:
	using Storage::Storage;

	uint8_t &tiles_group() const { return field<uint8_t, 0>(wAnimatedTilesGroup); }
	uint8_t &tiles_frame_duration() const { return field<uint8_t, 0>(wAnimatedTilesFrameDuration); }
	uint8_t &tiles_gfx() const { return field<uint8_t, 0>(wAnimatedTilesGfx); }
	uint8_t &tiles_frame() const { return field<uint8_t, 0>(wAnimatedTilesFrame); }
	uint8_t &tiles_frame_count() const { return field<uint8_t, 0>(wAnimatedTilesFrameCount); }
	uint8_t &pal_cycle() const { return field<uint8_t, 0>(wRoomPalCycle); }
	uint8_t &pal_cycle_duration() const { return field<uint8_t, 0>(wRoomPalCycleDuration); }
	Big16 &pal_cycle_ptr() const { return field<Big16, 0>(wRoomPalCyclePtr); }
	uint8_t &pal_cycle_index() const { return field<uint8_t, 0>(wRoomPalCycleIndex); }
	uint8_t &pal_cycle_counter() const { return field<uint8_t, 0>(wRoomPalCycleCounter); }
	uint8_t &animated_tiles_enabled() const { return field<uint8_t, 0>(wRoomAnimatedTilesEnabled); }
	uint8_t &animated_pals_enabled() const { return field<uint8_t, 0>(wRoomAnimatedPalsEnabled); }
	uint8_t &tiles_to_copy() const { return field<uint8_t, 2>(w2d031); }
	Big16 &cliffs_gfx() const { return field<Big16, 2>(w2d044); }
	uint8_t &sea_shaking() const { return field<uint8_t, 2>(w2d049); }
	uint8_t &temp_animated_tiles_frame_duration() const { return field<uint8_t, 3>(wTempAnimatedTilesFrameDuration); }
	uint8_t &temp_animated_tiles_group() const { return field<uint8_t, 3>(wTempAnimatedTilesGroup); }
};

} // namespace wl3::state
