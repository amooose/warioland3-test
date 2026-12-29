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
#include "../data/level/start_room.hpp"

namespace wl3::level {

// ---- The steps ----

void RoomStart::load_room()
{
	RoomLoader(gb_).load();
}

void RoomStart::place_wario()
{
	ObjectMap(gb_).find_wario_spawn();
	wario_.y() = blocks_state_.pos_y();
	wario_.x() = blocks_state_.pos_x();
	if ((camera_.config_flags() & CAM_SCROLLING_MASK) >= CAM_TRANSITIONS && !resuming())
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
	animation_.temp_animated_tiles_frame_duration() = animation_.tiles_frame_duration();
	animation_.temp_animated_tiles_group() = animation_.tiles_gfx();
	game_.pending_sub_state() = game_.sub_state();
	game_.state() = ST_GOLF;
	game_.sub_state() = 0;
}

void RoomStart::from_transition()
{
	if (way_in() == ROOMTRANSITION_GOLF) {
		start_golf();
		return;
	}

	routines_.disable_lcd();
	despawn_all_objects(gb_);
	init_objects_for_room(gb_);

	// The room his feet are in, wherever he went in
	map_sram(0);
	if (way_in() == ROOMTRANSITION_TELEPORT) {
		wario_.y().hi() = 1;
		wario_.x().hi() = 0;
	}
	wario_.y() = static_cast<uint16_t>(wario_.y() - 0x10);
	const uint8_t y_screen = wario_.y().hi(), x_screen = wario_.x().hi();
	room_.unused_ca6c() = static_cast<uint8_t>(x_screen | y_screen << 4 | y_screen >> 4);
	set_room_id(y_screen, x_screen);

	zero(room_.floor_transition_dir(), room_.floor_transition_timer(), camera_.y_delta(), camera_.x_delta(),
		camera_.scroll_up_edge(), camera_.scroll_down_edge(), camera_.ground_shake_counter(), camera_.scy_shake());
	room_.temp_level_room_id() = room_.level_room_id();

	load_room();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	home::clear_particles(gb_);
	place_wario();
	place_camera();
	if (room_.transition_param() & ROOMTRANSITIONF_RELOAD_OBJECTS)
		MapLoader(gb_).restore_objects();
	room_.transition_param() = ROOMTRANSITION_NONE;
	SwitchBlocks(gb_).update();
	draw_room();
	spawn_objects();
	set_wario_screen_pos(gb_);

	if (wario_.state() == WST_ENTERING_DOOR) { // he comes out of it
		wario_.frame_duration() = 0;
		wario_.animation_frame() = 0;
		wario_.frameset_ptr() = frames::FROM_TRANSITION.addr;
		home::update_wario_animation(gb_, frames::FROM_TRANSITION.bank);
	}

	home::update_level_music(gb_);
	blocks_state_.block_func_wario_flag() = FALSE;
	room_.is_floor_transition() = FALSE;
	update_objects(gb_);
	update_objects(gb_);
	draw_sprites();
	wario_.is_intangible() = FALSE;
	game_.sub_state() = 2;
	display_.show(LCDC_DEFAULT);
}

// ---- From the level's start ----

void RoomStart::reset_level()
{
	zero(room_.level_room_id(), room_.unused_ca6c(), room_.temp_level_room_id(), progress_.level_end_screen(),
		progress_.num_musical_coins(), room_.floor_transition_dir(), room_.floor_transition_timer(), camera_.y_delta(),
		camera_.x_delta(), camera_.scroll_up_edge(), camera_.scroll_down_edge(), wario_.is_intangible(),
		wario_.invincible_counter(), progress_.is_minigame_cleared(), wario_.is_rolling(), wario_.is_getting_off_ladder(),
		wario_.attributes(), bosses_.switch_state_updated(), progress_.level_time(0), progress_.level_time(1),
		progress_.level_time(2), bosses_.boss_state(), wario_.swim_vel_index(), wario_.water_surface_floating_counter());
	home::clear_transformation_values(gb_);
	zero(wario_.invisible_frame(), camera_.room_y_scroll_limit(), wario_.is_on_steppable_object(),
		camera_.ground_shake_counter(), camera_.scy_shake(), wario_.swimming_direction_input(),
		animation_.tiles_frame_duration(), animation_.pal_cycle_duration(), animation_.animated_tiles_enabled(),
		animation_.animated_pals_enabled(), blocks_state_.water_current(), blocks_state_.last_water_current(), blocks_state_.cur_water_current());
	init_objects_for_level(gb_);
}

// Wario's, and the ones the common objects use. The rest are the room's,
// or were saved with the level.
void RoomStart::load_palettes()
{
	routines_.copy_short(RomPtr(gb_, rom::WARIO_DEFAULT_PAL.bank, wario_.pals_ptr()), screen_.ob_pals(), 2 * PAL_SIZE, rom::WARIO_DEFAULT_PAL.bank);
	if (resuming())
		home::copy(gb_, &room_.level_ob_pals(), screen_.ob_pals(4), 4 * PAL_SIZE);
	routines_.copy_short(pals::LOAD_PALETTES.at(gb_), screen_.ob_pals(2), 1 * PAL_SIZE, pals::LOAD_PALETTES.bank);
}

// In the temple the window's the Hidden Figure, and the level scrolls by
// itself
void RoomStart::start_hidden_figure_screen()
{
	const uint8_t scy = camera_.scy().lo(), scx = camera_.scx().lo();
	battle_.scy() = battle_.scy_shake() = screen_.scy() = scy;
	display_.set_scroll_y(scy);
	battle_.scx() = battle_.shown_scx() = screen_.scx() = scx;
	display_.set_scroll_x(scx);
}

void RoomStart::from_level_start()
{
	room_.is_boss_battle() = FALSE;
	if (resuming()) {
		room_.level_room_id() = room_.temp_level_room_id();
		home::load_wario_gfx(gb_);
	} else {
		reset_level();
	}

	MapLoader(gb_).load();
	load_room();
	if (!resuming()) {
		place_wario();
		wario_.direction() = DIRECTION_RIGHT;
		wario::go(gb_, wario::STAND);
		wario_.pals_ptr() = rom::WARIO_DEFAULT_PAL.addr;
	}
	load_palettes();
	place_camera();
	TileQueue(gb_).install_vblank();
	set_tile_queue_processing_functions(gb_);
	draw_room();
	if (!resuming())
		spawn_objects();
	if (progress_.level() == THE_TEMPLE)
		start_hidden_figure_screen();
	set_wario_screen_pos(gb_);

	// (once more, as they were, for a level saved part way)
	blocks_state_.block_func_wario_flag() = FALSE;
	room_.is_floor_transition() = resuming() ? TRUE : FALSE;
	update_objects(gb_);
	if (!resuming())
		update_objects(gb_);
	room_.is_floor_transition() = FALSE;
	draw_sprites();
}

} // namespace wl3::level
