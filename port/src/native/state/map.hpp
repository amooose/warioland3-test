// The overworld's map.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Map : public Storage {
public:
	using Storage::Storage;

	uint8_t &stored_transition_param() const { return field<uint8_t, 2>(wStoredTransitionParam); }
	uint8_t &scene_step() const { return field<uint8_t, 2>(w2d013); }
	uint8_t &scene_frames() const { return field<uint8_t, 2>(w2d014); }
	uint8_t &unused_scene_byte() const { return field<uint8_t, 2>(w2d015); }
	uint8_t &scene_map_side() const { return field<uint8_t, 2>(wOWSceneMapSide); }
	uint8_t &scene_action_param() const { return field<uint8_t, 2>(wOWSceneActionParam); }
	uint8_t &temp_unused_scene_byte() const { return field<uint8_t, 2>(w2d018); }
	uint8_t &last_transition_param() const { return field<uint8_t, 2>(wLastTransitionParam); }
	uint8_t &animation_finished() const { return field<uint8_t, 2>(wOWAnimationFinished); }
	Little16 &scene_params_ptr() const { return field<Little16, 2>(wOWSceneParamsPtr); }
	uint8_t &scene_action() const { return field<uint8_t, 2>(wOWSceneAction); }
	uint8_t &temp_ow_scene_action() const { return field<uint8_t, 2>(wTempOWSceneAction); }
	Little16 &temp_ow_scene_params_ptr() const { return field<Little16, 2>(wTempOWSceneParamsPtr); }
	uint8_t &cloud_type() const { return field<uint8_t, 2>(wCloudType); }
	uint8_t &pending_tile_update() const { return field<uint8_t, 2>(wOWPendingTileUpdate); }
	uint8_t &func_counter() const { return field<uint8_t, 2>(wOWFuncCounter); }
	uint8_t &function_step() const { return field<uint8_t, 2>(w2d062); }
	uint8_t &temp_event() const { return field<uint8_t, 2>(wTempEvent); }
	uint8_t &moon_rising() const { return field<uint8_t, 2>(w2d07c); }
	uint8_t &moon_moving() const { return field<uint8_t, 2>(w2d07d); }
	Little16 &tilemap_ptr() const { return field<Little16, 2>(wOWTilemapPtr); }
	Little16 &temp_ow_tilemap_ptr() const { return field<Little16, 2>(wTempOWTilemapPtr); }
	uint8_t &attrmap() const { return field<uint8_t, 2>(wAttrmap); }
	uint8_t &tilemap() const { return field<uint8_t, 2>(wTilemap); }
	uint8_t &scene_sub_step() const { return field<uint8_t, 2>(w2d890); }
	uint8_t &scene_sub_frames() const { return field<uint8_t, 2>(w2d891); }
	uint8_t &tilemap_bank() const { return field<uint8_t, 2>(w2dfff); }
	uint8_t &exit_unlocked() const { return field<uint8_t, 2>(wOWExitUnlocked); }
	// the overworld's map: its tiles and their attributes, and the tiles'
	// graphics kept after them
	uint8_t *tiles(int row = 0, int col = 0) const { return bytes<BANK_wTilemap>(wTilemap + row * TILEMAP_WIDTH + col); }
	uint8_t *attributes(int row = 0, int col = 0) const { return bytes<BANK_wAttrmap>(wAttrmap + row * TILEMAP_WIDTH + col); }
	uint8_t *tile_gfx(int tile) const { return bytes<BANK_wTilemap>(wTilemap + tile * TILE_SIZE); }
	uint8_t *attribute_gfx(int tile) const { return bytes<BANK_wAttrmap>(wAttrmap + tile * TILE_SIZE); }
	// a map tile's attribute (they are 3 pages below the tiles)
	uint8_t &attribute_of(uint8_t *map_tile) const { return *(map_tile - (wTilemap - wAttrmap)); }
};

} // namespace wl3::state
