// The room Wario is in.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Room : public Storage {
public:
	using Storage::Storage;

	uint8_t &repeat_byte() const { return field<uint8_t, 0>(wRepeatByte); }
	uint8_t &level_room_id() const { return field<uint8_t, 0>(wLevelRoomID); }
	uint8_t &wario_spawn_pos() const { return field<uint8_t, 0>(wWarioSpawnPos); }
	uint8_t &draw_room_width_loop_var() const { return field<uint8_t, 0>(wDrawRoomWidthLoopVar); }
	Big16 &compressed_level_block_map_ptr() const { return field<Big16, 0>(wCompressedLevelBlockMapPtr); }
	uint8_t &lower_y_limit() const { return field<uint8_t, 0>(wRoomLowerYLimit); }
	uint8_t &upper_y_limit() const { return field<uint8_t, 0>(wRoomUpperYLimit); }
	uint8_t &left_x_limit() const { return field<uint8_t, 0>(wRoomLeftXLimit); }
	uint8_t &right_x_limit() const { return field<uint8_t, 0>(wRoomRightXLimit); }
	uint8_t &bottom_edge() const { return field<uint8_t, 0>(wc0c4); }
	uint8_t &top_edge() const { return field<uint8_t, 0>(wc0c5); }
	uint8_t &left_edge() const { return field<uint8_t, 0>(wc0c6); }
	uint8_t &right_edge() const { return field<uint8_t, 0>(wc0c7); }
	uint8_t &room() const { return field<uint8_t, 0>(wRoom); }
	uint8_t &block_function_table() const { return field<uint8_t, 0>(wRoomBlockFunctionTable); }
	uint8_t &tile_map() const { return field<uint8_t, 0>(wRoomTileMap); }
	uint8_t &main_tiles() const { return field<uint8_t, 0>(wRoomMainTiles); }
	uint8_t &special_tiles() const { return field<uint8_t, 0>(wRoomSpecialTiles); }
	uint8_t &room_palettes() const { return field<uint8_t, 0>(wRoomPalettes); }
	uint8_t &block_function_table_bank() const { return field<uint8_t, 0>(wRoomBlockFunctionTableBank); }
	uint8_t &loaded_block_function_bank() const { return field<uint8_t, 0>(wc0d0); }
	uint8_t &main_tiles_bank() const { return field<uint8_t, 0>(wRoomMainTilesBank); }
	uint8_t &special_tiles_bank() const { return field<uint8_t, 0>(wRoomSpecialTilesBank); }
	uint8_t &palette_bank() const { return field<uint8_t, 0>(wPaletteBank); }
	uint8_t &transition_param() const { return field<uint8_t, 0>(wRoomTransitionParam); }
	uint8_t &is_boss_battle() const { return field<uint8_t, 0>(wIsBossBattle); }
	uint8_t &door_transition_counter() const { return field<uint8_t, 0>(wDoorTransitionCounter); }
	uint8_t &floor_transition_timer() const { return field<uint8_t, 0>(wFloorTransitionTimer); }
	uint8_t &floor_transition_dir() const { return field<uint8_t, 0>(wFloorTransitionDir); }
	uint8_t &block_tiles() const { return field<uint8_t, 0>(wRoomBlockTiles); }
	uint8_t &temp_level_room_id() const { return field<uint8_t, 0>(wTempLevelRoomID); }
	uint8_t &unused_ca6c() const { return field<uint8_t, 0>(wUnused_ca6c); }
	uint8_t &is_floor_transition() const { return field<uint8_t, 0>(wIsFloorTransition); }
	uint8_t &level_ob_pals() const { return field<uint8_t, 0>(wcaa1); }
	uint8_t &coin_cooldown() const { return field<uint8_t, 0>(wCoinCooldown); }
	uint8_t &unused_is_paused() const { return field<uint8_t, 0>(wUnused_IsPaused); }
	uint8_t &block_attributes() const { return field<uint8_t, 3>(wRoomBlockAttributes); }
	uint8_t &transition_effect_step() const { return field<uint8_t, 3>(wTransitionEffectStep); }
	Little16 &door_transition_effect_bg_ptr() const { return field<Little16, 3>(wDoorTransitionEffectBGPtr); }
	uint8_t &door_transition_orientation() const { return field<uint8_t, 3>(wDoorTransitionOrientation); }
};

} // namespace wl3::state
