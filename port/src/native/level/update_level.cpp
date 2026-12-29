// A frame of the level (update_level.asm, and ProcessMultiBlock of
// start_room.asm). See update_level.hpp.
#include "update_level.hpp"
#include "camera.hpp"
#include "block_types.hpp"
#include "wario/transitions.hpp"

namespace wl3::level {

// ---- The steps ----

void LevelFrame::run_particles()
{
	update_particles(gb_);
}

void LevelFrame::run_wario()
{
	for_wario(true);
	update_wario_states(gb_);
}

void LevelFrame::run_objects_and_place_wario()
{
	for_wario(false);
	update_objects(gb_);
	set_wario_screen_pos(gb_);
}

void LevelFrame::run_interactions()
{
	for_wario(true);
	process_interactions(gb_);
	for_wario(false);
}

void LevelFrame::show_camera()
{
	screen_.scy() = camera_.scy().lo();
	screen_.scx() = camera_.scx().lo();
}

// Its window shakes with the ground
void LevelFrame::show_hidden_figure()
{
	const uint8_t shake = camera_.scy_shake();
	screen_.scy() = static_cast<uint8_t>(battle_.scy_shake() + shake);
	screen_.scx() = battle_.shown_scx();
	display_.set_window_y(static_cast<uint8_t>(battle_.wy() + shake));
}

void LevelFrame::scroll_vertically()
{
	camera_.scroll_up_edge() = 0;
	camera_.scroll_down_edge() = 0;
	Camera(gb_).follow_vertically();
}

// What scrolled into view, and a block that changed
void LevelFrame::draw_changes()
{
	in_sram(BANK_sLevelBlockObjectMap, [&] {
		queue_scrolled_edge(gb_);
		queue_changed_block(gb_);
		send_tile_queue();
	});
}

// ---- The frame ----

void LevelFrame::update()
{
	animation_.animated_pals_enabled() = TRUE;
	run_particles();
	if (scrolling() == CAM_FREE || scrolling() == CAM_YSCROLL)
		update_following();
	else
		update_by_floor();
}

// The camera follows him up and down
void LevelFrame::update_following()
{
	const bool sideways = scrolling() == CAM_FREE;
	run_wario();
	show_camera();
	run_objects_and_place_wario();
	run_interactions();
	draw_sprites();
	routines_.clear_unused_virtual_oam();
	scroll_vertically();
	if (sideways)
		Camera(gb_).follow_horizontally();
	draw_changes();
	finish();
}

// The camera stays on his floor, and the level waits while it changes
void LevelFrame::update_by_floor()
{
	if (!room_.floor_transition_dir())
		run_wario();
	if (against_hidden_figure())
		show_hidden_figure();
	else
		show_camera();
	run_objects_and_place_wario();
	if (progress_.level() == THE_TEMPLE && wario_.auto_move_state() == 2) // shaken off the fence
		wario::go(gb_, wario::SHAKEN_OFF_FENCE);
	run_interactions();
	draw_sprites();
	routines_.clear_unused_virtual_oam();

	if (changing_floors()) {
		change_floors();
		scroll_vertically();
	} else if (against_hidden_figure()) {
		finish(); // nothing scrolls
		return;
	} else if (scrolling() != (CAM_XSCROLL2 | CAM_TRANSITIONS)) {
		Camera(gb_).follow_horizontally();
	}
	draw_changes();
	finish();
}

bool LevelFrame::changing_floors() const
{
	return (room_.floor_transition_dir() & (FLOOR_TRANSITION_DOWN | FLOOR_TRANSITION_UP)) && !vblank_.is_dma_transfer_pending();
}

// (FLOOR_TRANSITION_UP scrolls the camera down, and the other up)
void LevelFrame::change_floors()
{
	const bool scrolls_down = room_.floor_transition_dir() & FLOOR_TRANSITION_UP;
	wario_.prev_wario_screen_y_pos() = wario_.screen_y_pos();
	camera_.y_delta() = static_cast<uint8_t>(scrolls_down ? FLOOR_SPEED : -FLOOR_SPEED);
	room_.floor_transition_timer() -= FLOOR_SPEED;
	if (scrolls_down && room_.floor_transition_timer() && camera_.scroll_down_edge() == 1)
		room_.floor_transition_timer() = 0; // the room's bottom
	if (!room_.floor_transition_timer())
		end_floor_change(scrolls_down ? FLOOR_TRANSITION_UP : FLOOR_TRANSITION_DOWN);
}

void LevelFrame::end_floor_change(uint8_t dir)
{
	room_.floor_transition_dir() &= ~dir;
	room_.is_floor_transition() = FALSE;
}

// ---- What comes next ----

void LevelFrame::finish()
{
	if (game_.state() != ST_LEVEL)
		return;
	if (const uint8_t end = progress_.level_end_screen()) {
		if (!(end & 0x80))
			end_level();
		return;
	}
	if (blocks_state_.multi_block_param()) {
		game_.pending_sub_state() = game_.sub_state();
		game_.sub_state() = SST_LEVEL_MULTI_BLOCK;
		return;
	}
	tick_level_time(gb_);
	if (room_.floor_transition_dir() || room_.transition_param())
		return;
	if (input_.pressed() & (PAD_SELECT | PAD_START))
		press_pause();
}

// To the clear screen, or, after the Hidden Figure, the epilogue (which
// also has the game over)
void LevelFrame::end_level()
{
	game_.reset_disabled() = TRUE;
	zero(camera_.ground_shake_counter(), camera_.scy_shake(), animation_.tiles_frame_duration(),
		animation_.pal_cycle_duration(), animation_.animated_tiles_enabled(), animation_.animated_pals_enabled(),
		blocks_state_.water_current(), blocks_state_.last_water_current(), blocks_state_.cur_water_current(), wario_.swimming_direction_input());

	uint8_t &modes = progress_.game_mode_flags();
	const uint8_t end = progress_.level_end_screen();
	if (end != LVLEND_GAME_OVER && end != LVLEND_EPILOGUE) {
		++game_.state(); // ST_CLEAR
		game_.sub_state() = modes & (1 << MODE_TIME_ATTACK_F) ? SST_CLEAR_TIME_ATTACK : 0;
		return;
	}

	if (end == LVLEND_GAME_OVER) {
		game_.transition_param() = TRANSITION_GAME_OVER;
	} else {
		const bool all_treasures = progress_.num_collected_treasures().hi() == 1; // 100, in BCD
		game_.transition_param() = all_treasures ? TRANSITION_EPILOGUE_PERFECT : TRANSITION_EPILOGUE_NOT_PERFECT;
		if (all_treasures)
			modes |= 1 << MODE_TIME_ATTACK_F;
		modes |= 1 << MODE_GAME_CLEARED_F;
	}
	modes |= 1 << MODE_FOUGHT_A_HIDDEN_FIGURE_F;
	game_.state() = ST_EPILOGUE;
	game_.sub_state() = 0;
}

// (not while he can't see, or against a boss)
void LevelFrame::press_pause()
{
	if (wario_.transformation() == TRANSFORMATION_BLIND || room_.is_boss_battle()) {
		play_sfx(gb_, SFX_0E5);
		return;
	}
	play_sfx(gb_, SFX_0E4);
	stop_music(gb_);
	animation_.animated_pals_enabled() = FALSE;
	room_.unused_is_paused() = TRUE;
	game_.pending_sub_state() = game_.sub_state();
	game_.state() = ST_PAUSE_MENU;
	game_.sub_state() = 0;
}

// ---- Blocks that change together ----

void LevelFrame::change_blocks(uint8_t last)
{
	change_connected_blocks(last);
	run_particles();
	draw_sprites();
	routines_.clear_unused_virtual_oam();
	in_sram(BANK_sLevelBlockObjectMap, [&] { send_tile_queue(); });
}

// The block next to the last one (multi_block_sram_bank, wcedc), on the side the low 3
// bits of wMultiBlockParam give, into wBlockPtr. The map goes on from one
// SRAM bank to the next.
void LevelFrame::step_to_next_block()
{
	enum : uint8_t { RIGHT = 1, LEFT = 2, ABOVE = 3 }; // else below
	uint8_t bank = blocks_state_.multi_block_sram_bank(), row = blocks_state_.multi_block().hi(), column = blocks_state_.multi_block().lo();
	switch (blocks_state_.multi_block_param() & 7) {
	case RIGHT:
		column++;
		break;
	case LEFT:
		column--;
		break;
	case ABOVE:
		if (--row == MAP_TOP - 1) {
			row = MAP_END - 1;
			bank--;
		}
		break;
	default:
		if (++row == MAP_END) {
			row = MAP_TOP;
			bank++;
		}
		break;
	}
	blocks_state_.block_ptr_bank() = bank;
	blocks_state_.block_pointer().hi() = row;
	blocks_state_.block_pointer().lo() = column;
}

// Until one doesn't lead to another
void LevelFrame::change_connected_blocks(uint8_t last)
{
	blocks_state_.multi_block_param() = static_cast<uint8_t>((blocks_state_.multi_block_param() & 0x0f) + 0x10);
	blocks_state_.multi_block_flag() = blocks_state_.multi_block_param() & 0x08;
	for (;;) {
		step_to_next_block();
		blocks_state_.multi_block_param() &= ~7;
		last = process_block(gb_, last);
		if (!(blocks_state_.multi_block_param() & 7))
			break;
		last = queue_changed_block(gb_, last);
	}
	blocks_state_.multi_block_param() = 0;
	room_.is_floor_transition() = FALSE;
	game_.sub_state() = game_.pending_sub_state();
}

} // namespace wl3::level
