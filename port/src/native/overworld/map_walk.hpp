// Wario on a side of the map (bank20.asm): Func_80e89 and its states.
#pragma once

#include "map_part.hpp"
#include "../data/overworld/map_walk.hpp"

namespace wl3::overworld {

class MapWalk : public MapPart {
public:
	explicit MapWalk(GB *gb) : MapPart(gb, code::MAP_WALK) {}

	void update(); // Func_80e89
	void place_on_level(); // Func_8212c
	void update_wario(); // Func_82041
	void set_wario_oam(uint8_t oam); // SetOWWarioOAM
	uint8_t next_path_leg(); // Func_810fc
	void path_distances(); // Func_821a1
	void path_step(); // Func_82208
	uint16_t level_paths(); // Func_82111

private:
	void next_state();

	// the states, by scene_step
	void arrive(); // Func_80ee7
	void start_music(); // Func_80f0d
	void start_on_level(); // Func_80f3c
	void show_level_name(); // Func_80fb8
	void fade_in_level_name(); // Func_80fd6
	void on_level(); // Func_80ff7
	void walk_towards(uint8_t direction); // Func_81034
	void start_walk(); // Func_810bb
	void walk(); // Func_8115c
	void walk_out(); // Func_811cf
	void next_side(); // Func_81200
	void temple(); // Func_81346
	void temple_step(); // Func_8137a

	bool exit_step(uint8_t &step, uint8_t &end, uint8_t right_end, uint8_t left_end);
	static uint8_t dpad(uint8_t pad); // Func_810a9
	bool enter_level(); // Func_81240
	bool go_to_temple(); // Func_81077
	void load_map_level_from_level_index(); // LoadMapLevelFromLevelIndex
	uint16_t map_level_coords(uint8_t level); // GetMapLevelCoords
	void get_allowed_dpad_input(); // GetOWAllowedDPadInput
	void set_next_level(); // Func_820e6
	void face_path(); // Func_81142
	void update_objects(); // Func_81055
	void draw_wario(); // Func_8208d
	state::MapWario map_wario_{gb_};
};

} // namespace wl3::overworld
