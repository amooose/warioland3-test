// The golf minigame.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Golf : public Storage {
public:
	using Storage::Storage;

	uint8_t &area() const { return field<uint8_t, 1>(w1d800); }
	uint8_t &ram_start() const { return field<uint8_t, 1>(wGolfRAMStart); }
	uint8_t &menu_option() const { return field<uint8_t, 1>(wGolfMenuOption); }
	uint8_t &predetermined_hole() const { return field<uint8_t, 1>(wPredeterminedGolfHole); }
	uint8_t &course_hole() const { return field<uint8_t, 1>(wGolfCourseHole); }
	uint8_t &course() const { return field<uint8_t, 1>(wGolfCourse); }
	uint8_t &course_score() const { return field<uint8_t, 1>(wGolfCourseScore); }
	uint8_t &course_tile_map() const { return field<uint8_t, 1>(wGolfCourseTileMap); }
	uint8_t &hole_ram_start() const { return field<uint8_t, 1>(wGolfHoleRAMStart); }
	uint8_t &pin_flag_tiles() const { return field<uint8_t, 1>(wGolfPinFlagTiles); }
	uint8_t &building_course_attr_map() const { return field<uint8_t, 1>(wGoldBuildingCourseAttrMap); }
	uint8_t &bg_pals() const { return field<uint8_t, 1>(w1db00); }
	uint8_t &hole_data() const { return field<uint8_t, 1>(wGolfHoleData); }
	uint8_t &par() const { return field<uint8_t, 1>(wGolfPar); }
	uint8_t &water_spawn1() const { return field<uint8_t, 1>(wGolfWaterSpawn1); }
	uint8_t &water_spawn2() const { return field<uint8_t, 1>(wGolfWaterSpawn2); }
	uint8_t &hole_data_end() const { return field<uint8_t, 1>(wGolfHoleDataEnd); }
	uint8_t &queued_tiles() const { return field<uint8_t, 1>(w1db90); }
	uint8_t &building_state() const { return field<uint8_t, 1>(w1dc00); }
	uint8_t &hole_state() const { return field<uint8_t, 1>(wGolfHoleState); }
	uint8_t &lobby_state() const { return field<uint8_t, 1>(wGolfLobbyState); }
	uint8_t &next_hole_state() const { return field<uint8_t, 1>(w1dc01); }
	uint8_t &vblank_mode() const { return field<uint8_t, 1>(wGolfVBlankMode); }
	uint8_t &has_all_musical_coin_flags() const { return field<uint8_t, 1>(wHasAllMusicalCoinFlags); }
	uint8_t &anim_last_frame() const { return field<uint8_t, 1>(wGolfAnimLastFrame); }
	uint8_t &counter() const { return field<uint8_t, 1>(wGolfCounter); }
	uint8_t &pin_flag_counter() const { return field<uint8_t, 1>(w1dc0b); }
	uint8_t &lcd_config() const { return field<uint8_t, 1>(wGolfLCDConfig); }
	uint8_t &wario_tiles_bank() const { return field<uint8_t, 1>(wGolfWarioTilesBank); }
	uint8_t &hole_tier() const { return field<uint8_t, 1>(wGolfHoleTier); }
	uint8_t &price() const { return field<uint8_t, 1>(wGolfPrice); }
	Big16 &wario_tiles_ptr() const { return field<Big16, 1>(wGolfWarioTilesPtr); }
	uint8_t &attributes_dma_length() const { return field<uint8_t, 1>(w1dc13); }
	Big16 &oam_ptr() const { return field<Big16, 1>(wGolfOAMPtr); }
	Big16 &num_coins() const { return field<Big16, 1>(wGolfNumCoins); }
	uint8_t &para_goom_stopped() const { return field<uint8_t, 1>(w1dc20); }
	uint8_t &view_jumped() const { return field<uint8_t, 1>(w1dc21); }
	uint8_t &stroke() const { return field<uint8_t, 1>(wGolfStroke); }
	uint8_t &max_strokes() const { return field<uint8_t, 1>(wGolfMaxStrokes); }
	uint8_t &result() const { return field<uint8_t, 1>(wGolfResult); }
	uint8_t &wx() const { return field<uint8_t, 1>(wGolfWX); }
	uint8_t &display_mode() const { return field<uint8_t, 1>(wGolfDisplayMode); }
	uint8_t &hole_scrolling_dir() const { return field<uint8_t, 1>(wGolfHoleScrollingDir); }
	uint8_t &menu_scrolling_dir() const { return field<uint8_t, 1>(wGolfMenuScrollingDir); }
	uint8_t &hole_direction() const { return field<uint8_t, 1>(wGolfHoleDirection); }
	uint8_t &shot_direction() const { return field<uint8_t, 1>(wShotDirection); }
	uint8_t &has_wario_animation_finished() const { return field<uint8_t, 1>(wHasGolfWarioAnimationFinished); }
	Little16 &x_scroll() const { return field<Little16, 1>(wGolfXScroll); }
	uint8_t &menu_target_scx() const { return field<uint8_t, 1>(wGolfMenuTargetSCX); }
	Little16 &temp_x_scroll() const { return field<Little16, 1>(wTempGolfXScroll); }
	uint8_t &wario_y_pos() const { return field<uint8_t, 1>(wGolfWarioYPos); }
	Little16 &wario_x_pos() const { return field<Little16, 1>(wGolfWarioXPos); }
	Little16 &para_goom_y_pos() const { return field<Little16, 1>(wGolfParaGoomYPos); }
	Little16 &para_goom_x_pos() const { return field<Little16, 1>(wGolfParaGoomXPos); }
	Little16 &hole_hole_x_pos() const { return field<Little16, 1>(wGolfHoleHoleXPos); }
	Little16 &last_para_goom_y_pos() const { return field<Little16, 1>(wLastGolfParaGoomYPos); }
	Little16 &last_para_goom_x_pos() const { return field<Little16, 1>(wLastGolfParaGoomXPos); }
	Little16 &block() const { return field<Little16, 1>(w1dc3e); }
	Little16 &wario_target_x_pos() const { return field<Little16, 1>(wGolfWarioTargetXPos); }
	uint8_t &wario_dir() const { return field<uint8_t, 1>(wGolfWarioDir); }
	uint8_t &ground_level_y_pos() const { return field<uint8_t, 1>(wGroundLevelYPos); }
	uint8_t &terrain() const { return field<uint8_t, 1>(wGolfTerrain); }
	uint8_t &shot_terrain_modifier() const { return field<uint8_t, 1>(wShotTerrainModifier); }
	uint8_t &terrain_landed_on() const { return field<uint8_t, 1>(w1dc47); }
	uint8_t &stroke_terrain() const { return field<uint8_t, 1>(wStrokeGolfTerrain); }
	uint8_t &is_power_gauge_falling() const { return field<uint8_t, 1>(wIsPowerGaugeFalling); }
	uint8_t &shot_power_gauge_cursor() const { return field<uint8_t, 1>(wShotPowerGaugeCursor); }
	uint8_t &shot_power_level() const { return field<uint8_t, 1>(wShotPowerLevel); }
	uint8_t &selected_shot_power_gauge() const { return field<uint8_t, 1>(wSelectedShotPowerGauge); }
	uint8_t &shot_spin() const { return field<uint8_t, 1>(wShotSpin); }
	uint8_t &wario_y_vel() const { return field<uint8_t, 1>(wGolfWarioYVel); }
	Little16 &shot_y_vel() const { return field<Little16, 1>(wShotYVel); }
	uint8_t &shot_x_vel() const { return field<uint8_t, 1>(wShotXVel); }
	uint8_t &shot_frames() const { return field<uint8_t, 1>(w1dc51); }
	uint8_t &terrain_before_shot() const { return field<uint8_t, 1>(w1dc53); }
	uint8_t &para_goom_state() const { return field<uint8_t, 1>(wGolfParaGoomState); }
	uint8_t &para_goom_duration() const { return field<uint8_t, 1>(wGolfParaGoomDuration); }
	uint8_t &para_goom_frameset_offset() const { return field<uint8_t, 1>(wGolfParaGoomFramesetOffset); }
	uint8_t &wario_state() const { return field<uint8_t, 1>(wGolfWarioState); }
	uint8_t &wario_duration() const { return field<uint8_t, 1>(wGolfWarioDuration); }
	uint8_t &wario_frameset_offset() const { return field<uint8_t, 1>(wGolfWarioFramesetOffset); }
	uint8_t &wario_current_frame() const { return field<uint8_t, 1>(wGolfWarioCurrentFrame); }
	uint8_t &wario_sprite() const { return field<uint8_t, 1>(wGolfWarioSprite); }
	uint8_t &wario_y_coord() const { return field<uint8_t, 1>(wGolfWarioYCoord); }
	uint8_t &wario_x_coord() const { return field<uint8_t, 1>(wGolfWarioXCoord); }
	uint8_t &wario_frame() const { return field<uint8_t, 1>(wGolfWarioFrame); }
	uint8_t &ram_end() const { return field<uint8_t, 1>(wGolfRAMEnd); }
	Little16 &hole_x() const { return field<Little16, 1>(w1db82); } // in the hole's data
	Big16 &attributes_dest() const { return field<Big16, 1>(wdc11); } // where V-Blank loads them
	uint8_t &best_scores(int course) const { return *bytes<0>(wGolfBestScores + course); }
	uint8_t &terrain_blocks(int block) const { return *bytes<1>(wGolfTerrainBlocks + block); }
};

} // namespace wl3::state
