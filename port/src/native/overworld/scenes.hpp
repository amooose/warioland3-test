// The map's scenes (bank20.asm): set up for the unlocked events, and played.
#pragma once

#include "map_part.hpp"
#include "../data/overworld/scenes.hpp"

namespace wl3::overworld {

class Scenes : public MapPart {
public:
	explicit Scenes(GB *gb) : MapPart(gb, code::SCENES) {}

	void init(); // Func_81dce
	bool get_params(uint8_t event); // GetOWSceneParams
	void update(); // Func_818ad
	void draw_unlock_marker(); // Func_82bb8
	void draw_highlight_marker(); // Func_82bda

private:
	uint16_t add_offset(uint16_t hl, uint8_t a); // AddOffsetInPointerTable
	uint16_t cth_word(uint16_t table, uint8_t a, uint8_t c); // GetCthWordFromAthTable
	uint16_t map_level_coords(uint8_t level); // GetMapLevelCoords
	uint8_t *first_tile(); // GetOWCoordInTilemap: wOWCoords1's
	uint8_t *second_tile(); // and wOWCoords2's
	void copy_far_bytes(uint8_t bank, uint16_t src, Place dest, uint8_t count);

	bool read_params(uint16_t ptr); // GetOWSceneParams_GotPtr
	bool next_params();
	void prepare_scene(); // Func_81dce.PrepareScene
	void init_action(); // Func_81dce.DoInitFunc
	void draw_unlocked_levels(); // DrawUnlockedLevels
	void draw_connection(); // DrawUnlockedLevels.Func_81e88
	void draw_arrow();
	void place_tile(uint8_t *tile);
	bool left_exit_or_junction(); // IsLeftExitOrJunction
	void get_unlocked_level_data(); // GetUnlockedOWLevelData
	void get_unlocked_level_arrows(); // GetUnlockedLevelArrows
	void move_to_arrow(uint8_t arrows); // GetConnectedLevel1ArrowCoord
	uint8_t *connected_level_tile(); // GetConnectedLevel1CoordsInTilemap
	void show_level_arrow(uint8_t arrows); // ShowLevelArrowInOW
	void show_level_point(); // ShowLevelPointInOW
	void apply_tile_pal(); // Func_81feb
	void place_queued_tiles(); // Func_81f21

	void end(); // Func_81931
	void stop_sfx();
	void play_action(); // Func_8195d
	void next_step(); // Func_82a8d, Func_82c22
	void finish_action(); // Func_82c29
	void wait(uint8_t frames); // Func_82c1d
	bool common_step(uint8_t step);
	void unlock_level(); // UnlockLevel
	void wait_after_tiles(uint8_t frames);
	void place_arrow(uint8_t arrows);
	void place_tiles_and_next(); // Func_82ad2
	void highlight_level(); // Func_82c33
	void update_marker_animation(uint8_t bank, uint16_t frameset);
	void draw_marker();
};

} // namespace wl3::overworld
