// Starting a room (start_room.asm): loading it, placing Wario and the
// camera, drawing it and spawning its objects.
#include "start_room.hpp"
#include "camera.hpp"
#include "load_objects.hpp"
#include "map_loader.hpp"
#include "object_map.hpp"
#include "room_loader.hpp"
#include "switch_blocks.hpp"
#include "tile_queue.hpp"
#include "wario/transitions.hpp"
#include "../home/floor_transition.hpp"
#include "../home/wario.hpp"

namespace wl3::level {

// ---- The steps ----

void RoomStart::load_room()
{
	in_wram(BANK_wRoomBlockAttributes, [&] { RoomLoader(gb_).load(); });
}

void RoomStart::place_wario()
{
	ObjectMap(gb_).find_wario_spawn();
	mem_.wario_y() = mem_.pos_y();
	mem_.wario_x() = mem_.pos_x();
	if ((mem_.camera_config_flags() & CAM_SCROLLING_MASK) >= CAM_TRANSITIONS && !resuming())
		home::update_floor(gb_);
}

void RoomStart::place_camera()
{
	Camera camera(gb_);
	camera.place();
	camera.show();
}

void RoomStart::draw_room()
{
	in_sram(BANK_sLevelBlockObjectMap, [&] { TileQueue(gb_).draw_room(); });
}

void RoomStart::spawn_objects()
{
	in_sram(BANK_sLevelBlockObjectMap, [&] { ObjectMap(gb_).spawn_in_view(); });
}

// ---- From another room ----

void RoomStart::start_golf()
{
	in_wram(BANK_wTempAnimatedTilesFrameDuration, [&] {
		mem_.temp_animated_tiles_frame_duration() = mem_.animated_tiles_frame_duration();
		mem_.temp_animated_tiles_group() = mem_.animated_tiles_gfx();
	});
	mem_.pending_sub_state() = mem_.sub_state();
	mem_.state() = ST_GOLF;
	mem_.sub_state() = 0;
}

void RoomStart::from_transition()
{
	if (way_in() == ROOMTRANSITION_GOLF) {
		start_golf();
		return;
	}

	routines_.disable_lcd();
	routines_.in_bank(BANK_DespawnAllObjects, ADDR_DespawnAllObjects, [&] { despawn_all_objects(gb_); });
	in_objects_wram([&] {
		routines_.in_bank(BANK_InitObjectVars_FromTransition, ADDR_InitObjectVars_FromTransition, [&] { init_objects_for_room(gb_); });
	});

	// The room his feet are in, wherever he went in
	map_sram(0);
	if (way_in() == ROOMTRANSITION_TELEPORT) {
		mem_.wario_y().hi() = 1;
		mem_.wario_x().hi() = 0;
	}
	mem_.wario_y() = static_cast<uint16_t>(mem_.wario_y() - 0x10);
	const uint8_t y_screen = mem_.wario_y().hi(), x_screen = mem_.wario_x().hi();
	mem_.unused_ca6c() = static_cast<uint8_t>(x_screen | y_screen << 4 | y_screen >> 4);
	set_room_id(y_screen, x_screen);

	clear({wFloorTransitionDir, wFloorTransitionTimer, wCameraYDelta, wCameraXDelta, wScrollUpEdge,
		wScrollDownEdge, wGroundShakeCounter, wSCYShake});
	mem_.temp_level_room_id() = mem_.level_room_id();

	load_room();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	home::clear_particles(gb_);
	place_wario();
	place_camera();
	if (mem_.room_transition_param() & ROOMTRANSITIONF_RELOAD_OBJECTS)
		MapLoader(gb_).restore_objects();
	mem_.room_transition_param() = ROOMTRANSITION_NONE;
	SwitchBlocks(gb_).update();
	draw_room();
	spawn_objects();
	set_wario_screen_pos(gb_);

	if (mem_.wario_state() == WST_ENTERING_DOOR) { // he comes out of it
		mem_.frame_duration() = 0;
		mem_.animation_frame() = 0;
		mem_.wario_frameset_ptr() = ADDR_Frameset_14d18;
		routines_.in_bank(BANK_Frameset_14d18, ADDR_UpdateWarioAnimation, [&] { home::update_wario_animation_regs(gb_, BANK_Frameset_14d18); });
	}

	home::update_level_music(gb_);
	mem_.block_func_wario_flag() = FALSE;
	mem_.is_floor_transition() = FALSE;
	in_objects_wram([&] {
		run_objects();
		run_objects();
	});
	draw_sprites();
	mem_.is_intangible() = FALSE;
	mem_.sub_state() = 2;
	mem_[rLCDC] = LCDC_DEFAULT;
}

// ---- From the level's start ----

void RoomStart::reset_level()
{
	clear({wLevelRoomID, wUnused_ca6c, wTempLevelRoomID, wLevelEndScreen, wNumMusicalCoins, wFloorTransitionDir,
		wFloorTransitionTimer, wCameraYDelta, wCameraXDelta, wScrollUpEdge, wScrollDownEdge, wIsIntangible,
		wInvincibleCounter, wIsMinigameCleared, wIsRolling, wIsGettingOffLadder, wWarioAttributes,
		wSwitchStateUpdated, wLevelTime + 0, wLevelTime + 1, wLevelTime + 2, wBossState, wSwimVelIndex,
		wWaterSurfaceFloatingCounter});
	home::clear_transformation_values(gb_);
	clear({wInvisibleFrame, wCameraRoomYScrollLimit, wIsOnSteppableObject, wGroundShakeCounter, wSCYShake,
		wSwimmingDirectionInput, wAnimatedTilesFrameDuration, wRoomPalCycleDuration, wRoomAnimatedTilesEnabled,
		wRoomAnimatedPalsEnabled, wWaterCurrent, wLastWaterCurrent, wCurWaterCurrent});
	in_objects_wram([&] {
		routines_.in_bank(BANK_InitObjectVars_FromLevelStart, ADDR_InitObjectVars_FromLevelStart, [&] { init_objects_for_level(gb_); });
	});
}

// Wario's, and the ones the common objects use. The rest are the room's,
// or were saved with the level.
void RoomStart::load_palettes()
{
	routines_.copy_short(RomPtr(gb_, BANK_WarioDefaultPal, mem_.wario_pals_ptr()), wTempPals2, 2 * PAL_SIZE, BANK_WarioDefaultPal);
	if (resuming())
		home::copy(gb_, wcaa1, wTempPals2 + 4 * PAL_SIZE, 4 * PAL_SIZE);
	routines_.copy_short(ROM(gb_, Pals_d1fe), wTempPals2 + 2 * PAL_SIZE, 1 * PAL_SIZE, BANK_Pals_d1fe);
}

// In the temple the window's the Hidden Figure, and the level scrolls by
// itself
void RoomStart::start_hidden_figure_screen()
{
	for (uint16_t var : {wc08a, wHiddenFigureSCYShake, wSCY, rSCY})
		mem_[var] = mem_.camera_scy().lo();
	for (uint16_t var : {wc08c, wc08b, wSCX, rSCX})
		mem_[var] = mem_.camera_scx().lo();
}

void RoomStart::from_level_start()
{
	mem_.is_boss_battle() = FALSE;
	if (resuming()) {
		mem_.level_room_id() = mem_.temp_level_room_id();
		home::load_wario_gfx(gb_);
	} else {
		reset_level();
	}

	MapLoader(gb_).load();
	load_room();
	if (!resuming()) {
		place_wario();
		mem_.direction() = DIRECTION_RIGHT;
		wario::go(gb_, wario::STAND);
		mem_.wario_pals_ptr() = ADDR_WarioDefaultPal;
	}
	load_palettes();
	place_camera();
	TileQueue(gb_).install_vblank();
	set_tile_queue_processing_functions(gb_);
	draw_room();
	if (!resuming())
		spawn_objects();
	if (mem_.level() == THE_TEMPLE)
		start_hidden_figure_screen();
	set_wario_screen_pos(gb_);

	// (once more, as they were, for a level saved part way)
	mem_.block_func_wario_flag() = FALSE;
	mem_.is_floor_transition() = resuming() ? TRUE : FALSE;
	in_objects_wram([&] {
		run_objects();
		if (!resuming())
			run_objects();
	});
	mem_.is_floor_transition() = FALSE;
	draw_sprites();
}

} // namespace wl3::level

using wl3::level::RoomStart;

// No caller reads a register these leave
PORT_EX(StartRoom_FromTransition, 0, ALL_REGISTERS) { RoomStart(gb).from_transition(); }
PORT_EX(StartRoom_FromLevelStart, 0, ALL_REGISTERS) { RoomStart(gb).from_level_start(); }
PORT_EX(SetWarioPositionToSpawn, 0, ALL_REGISTERS) { RoomStart(gb).place_wario(); }
// hl = a position (big-endian y, then x)
PORT_EX(GetNextLevelRoomID, 0, ALL_REGISTERS)
{
	const wl3::Memory mem(gb);
	const uint16_t pos = REG_HL(gb);
	RoomStart(gb).set_room_id(mem[pos], mem[static_cast<uint16_t>(pos + 2)]);
}
