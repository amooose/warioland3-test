// The overworld: its state table, HandleOverworld and level selection, and
// setting up the map and its scenes (init.asm): which side of the map, the
// cutscene or scene to play, the map's graphics, bars and sprites. Its other
// parts have a header each.
#pragma once

#include "map_part.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

// VBlank_Overworld / VBlank_OWScene: their .Func (vblank.cpp, run from
// RAM) to wVBlankFunc
void set_vblank_overworld(GB *gb);
void set_vblank_ow_scene(GB *gb);
void set_vblank_cutscene(GB *gb);
// GetMapLevelCoords: where a level of the current map side is (its y and
// x), from MapLevelCoords
uint16_t map_level_coords(GB *gb, uint8_t level);
// Func_1d8c2c: the overworld tilemap's attributes, and the VDMA at cliffs_gfx
void update_ow_tilemap_vdma(GB *gb);

void switch_day_night(GB *gb); // SwitchDayNight: wDayNight's bit 4
void do_day_night_spell(GB *gb); // DoDayNightSpell
void get_crayon_flags(GB *gb); // GetCrayonFlags: to wCrayonFlags
void clear_bottom_left_bg_priority(GB *gb); // Func_80bd9
void save_after_level(GB *gb); // Func_803e6
void check_best_times(GB *gb); // Func_80de0
void draw_coin_count(GB *gb); // DrawCoinCount
uint8_t level_with_treasure(GB *gb, uint8_t treasure); // GetLevelThatContainsTreasure
void check_if_event_has_cutscene(GB *gb); // CheckIfEventHasCutscene
void init_cutscene(GB *gb); // _InitCutscene
void set_obj_position_to_level_coords(GB *gb, SceneObject obj, uint8_t level); // SetObjPositionToLevelCoords

class Overworld : public MapPart {
public:
	explicit Overworld(GB *gb) : MapPart(gb, rom::OVERWORLD_STATE_TABLE_BANK) {}

	void handle(); // HandleOverworld
	void after_cutscene(); // InitOverworld.after_cutscene

private:
	bool treasure_collected(uint8_t treasure) { return home::is_treasure_collected(gb_, treasure); }
	void set_compass(); // SetCompassSprite
	void load_compass(); // LoadCompassSprite
	void stop_music() { stop_music2(gb_); }

	void run_state(); // OverworldStateTable
	void update_cutscene(); // UpdateCutscene
	void leave_temple_scene(); // Func_80e33
	void select_level(); // SelectLevel

	// init.asm: the map
	void init(); // InitOverworld
	void load_map_without_scene(); // InitOverworld.load_map_without_scene
	void play_scene(uint8_t state); // .play_ow_scene, .cutscene_check
	void wait_for_a(); // Func_804ec
	void update_scene(); // Func_80540
	void update_map_side(); // Func_805d7
	void init_map_side(); // InitMapSide
	void init_map_side_gfx(uint16_t gfx_routine);
	void init_east_map_side(); // InitEastMapSide
	void finish_map_side(); // Func_8065e
	void show_top_bar(); // the top bar's buttons, in the window

	// init.asm: a scene on the map
	void init_scene(); // InitOWScene
	void init_scene_map_side(uint16_t gfx_routine, uint16_t maps_routine);
	void init_north_scene(); // InitMapSideForScene_North
	void finish_scene_map_side(); // Func_8086f
	void copy_level_name_gfx(uint16_t dest);

	// init.asm: loading
	// LoadBGMapsToWRAM: the tilemap to backup_scy, the attrmap to wAttrmap
	void load_bg_maps(uint8_t tilemap_bank, uint16_t tilemap, uint8_t attrmap_bank, uint16_t attrmap);
	void load_common_gfx(); // LoadOverworldCommonGfx
	void load_glow_gfx(); // LoadOverworldGlowGfx
	void clear_ow_wram(); // ClearOWWRAM
	void set_stored_transition_param_as_return_to_map(); // SetStoredTransitionParamAsReturnToMap
	void update_stored_transition_param(); // UpdateStoredTransitionParam
	void load_pals_for_scene(); // LoadPalsForOWScene
	void load_map_side_pals(bool scene); // _LoadMapSidePals, _LoadPalsForOWScene
	void load_west_maps(); // Func_80ae7
	void load_south_maps(); // Func_80af5
	void load_east_maps(); // Func_80b1b
	void write_bg_map_from_wram(); // WriteBGMapFromWRAM
	void reset_clouds(); // Func_80b54
	void clear_pal7_colours();
};

} // namespace wl3::overworld
