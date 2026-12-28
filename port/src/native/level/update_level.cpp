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
	routines_.in_bank(BANK_UpdateParticles, ADDR_UpdateParticles, [&] { update_particles(gb_); });
}

void LevelFrame::run_wario()
{
	for_wario(true);
	routines_.in_bank(BANK_UpdateWarioStates, ADDR_UpdateWarioStates, [&] { update_wario_states(gb_); });
}

void LevelFrame::run_objects_and_place_wario()
{
	for_wario(false);
	in_objects_wram([&] { run_objects(); });
	set_wario_screen_pos(gb_);
}

void LevelFrame::run_interactions()
{
	for_wario(true);
	routines_.in_bank(BANK_ProcessInteractions, ADDR_ProcessInteractions, [&] { process_interactions(gb_); });
	for_wario(false);
}

void LevelFrame::show_camera()
{
	mem_.scy() = mem_.camera_scy().lo();
	mem_.scx() = mem_.camera_scx().lo();
}

// Its window shakes with the ground
void LevelFrame::show_hidden_figure()
{
	const uint8_t shake = mem_.scy_shake();
	mem_.scy() = static_cast<uint8_t>(mem_.hidden_figure_scy_shake() + shake);
	mem_.scx() = mem_.unk_c08b();
	mem_[rWY] = static_cast<uint8_t>(mem_.unk_c08d() + shake);
}

void LevelFrame::scroll_vertically()
{
	mem_.scroll_up_edge() = 0;
	mem_.scroll_down_edge() = 0;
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
	mem_.room_animated_pals_enabled() = TRUE;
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
	if (!mem_.floor_transition_dir())
		run_wario();
	if (against_hidden_figure())
		show_hidden_figure();
	else
		show_camera();
	run_objects_and_place_wario();
	if (mem_.level() == THE_TEMPLE && mem_.auto_move_state() == 2) // shaken off the fence
		wario::go(gb_, wario::SHAKEN_OFF_FENCE);
	in_objects_wram([&] { run_interactions(); });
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
	return (mem_.floor_transition_dir() & (FLOOR_TRANSITION_DOWN | FLOOR_TRANSITION_UP)) && !mem_.is_dma_transfer_pending();
}

// (FLOOR_TRANSITION_UP scrolls the camera down, and the other up)
void LevelFrame::change_floors()
{
	const bool scrolls_down = mem_.floor_transition_dir() & FLOOR_TRANSITION_UP;
	mem_.prev_wario_screen_y_pos() = mem_.wario_screen_y_pos();
	mem_.camera_y_delta() = static_cast<uint8_t>(scrolls_down ? FLOOR_SPEED : -FLOOR_SPEED);
	mem_.floor_transition_timer() -= FLOOR_SPEED;
	if (scrolls_down && mem_.floor_transition_timer() && mem_.scroll_down_edge() == 1)
		mem_.floor_transition_timer() = 0; // the room's bottom
	if (!mem_.floor_transition_timer())
		end_floor_change(scrolls_down ? FLOOR_TRANSITION_UP : FLOOR_TRANSITION_DOWN);
}

void LevelFrame::end_floor_change(uint8_t dir)
{
	mem_.floor_transition_dir() &= ~dir;
	mem_.is_floor_transition() = FALSE;
}

// ---- What comes next ----

void LevelFrame::finish()
{
	if (mem_.state() != ST_LEVEL)
		return;
	if (const uint8_t end = mem_.level_end_screen()) {
		if (!(end & 0x80))
			end_level();
		return;
	}
	if (mem_.multi_block_param()) {
		mem_.pending_sub_state() = mem_.sub_state();
		mem_.sub_state() = SST_LEVEL_MULTI_BLOCK;
		return;
	}
	tick_level_time(gb_);
	if (mem_.floor_transition_dir() || mem_.room_transition_param())
		return;
	if (mem_.joypad_pressed() & (PAD_SELECT | PAD_START))
		press_pause();
}

// To the clear screen, or, after the Hidden Figure, the epilogue (which
// also has the game over)
void LevelFrame::end_level()
{
	mem_.reset_disabled() = TRUE;
	zero(mem_.ground_shake_counter(), mem_.scy_shake(), mem_.animated_tiles_frame_duration(),
		mem_.room_pal_cycle_duration(), mem_.room_animated_tiles_enabled(), mem_.room_animated_pals_enabled(),
		mem_.water_current(), mem_.last_water_current(), mem_.cur_water_current(), mem_.swimming_direction_input());

	uint8_t &modes = mem_.game_mode_flags();
	const uint8_t end = mem_.level_end_screen();
	if (end != LVLEND_GAME_OVER && end != LVLEND_EPILOGUE) {
		++mem_.state(); // ST_CLEAR
		mem_.sub_state() = modes & (1 << MODE_TIME_ATTACK_F) ? SST_CLEAR_TIME_ATTACK : 0;
		return;
	}

	if (end == LVLEND_GAME_OVER) {
		mem_.transition_param() = TRANSITION_GAME_OVER;
	} else {
		const bool all_treasures = mem_.num_collected_treasures().hi() == 1; // 100, in BCD
		mem_.transition_param() = all_treasures ? TRANSITION_EPILOGUE_PERFECT : TRANSITION_EPILOGUE_NOT_PERFECT;
		if (all_treasures)
			modes |= 1 << MODE_TIME_ATTACK_F;
		modes |= 1 << MODE_GAME_CLEARED_F;
	}
	modes |= 1 << MODE_FOUGHT_A_HIDDEN_FIGURE_F;
	mem_.state() = ST_EPILOGUE;
	mem_.sub_state() = 0;
}

// (not while he can't see, or against a boss)
void LevelFrame::press_pause()
{
	if (mem_.transformation() == TRANSFORMATION_BLIND || mem_.is_boss_battle()) {
		play_sfx(mem_, SFX_0E5);
		return;
	}
	play_sfx(mem_, SFX_0E4);
	stop_music(mem_);
	mem_.room_animated_pals_enabled() = FALSE;
	mem_.unused_is_paused() = TRUE;
	mem_.pending_sub_state() = mem_.sub_state();
	mem_.state() = ST_PAUSE_MENU;
	mem_.sub_state() = 0;
}

// ---- Blocks that change together ----

void LevelFrame::change_blocks()
{
	change_connected_blocks();
	run_particles();
	draw_sprites();
	routines_.clear_unused_virtual_oam();
	in_sram(BANK_sLevelBlockObjectMap, [&] { send_tile_queue(); });
}

// The block next to the last one (wcedb, wcedc), on the side the low 3
// bits of wMultiBlockParam give, into wBlockPtr. The map goes on from one
// SRAM bank to the next.
void LevelFrame::step_to_next_block()
{
	enum : uint8_t { RIGHT = 1, LEFT = 2, ABOVE = 3 }; // else below
	uint8_t bank = mem_.unk_cedb(), row = mem_.multi_block().hi(), column = mem_.multi_block().lo();
	switch (mem_.multi_block_param() & 7) {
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
	mem_.block_ptr_bank() = bank;
	mem_.block_pointer().hi() = row;
	mem_.block_pointer().lo() = column;
}

// Until one doesn't lead to another
void LevelFrame::change_connected_blocks()
{
	mem_.multi_block_param() = static_cast<uint8_t>((mem_.multi_block_param() & 0x0f) + 0x10);
	mem_.unk_cede() = mem_.multi_block_param() & 0x08;
	for (;;) {
		step_to_next_block();
		mem_.multi_block_param() &= ~7;
		routines_.in_bank(BANK_ProcessBlock, ADDR_ProcessBlock, [&] { process_block(gb_, gb_->cpu.b); });
		if (!(mem_.multi_block_param() & 7))
			break;
		queue_changed_block(gb_);
	}
	mem_.multi_block_param() = 0;
	mem_.is_floor_transition() = FALSE;
	mem_.sub_state() = mem_.pending_sub_state();
}

} // namespace wl3::level

using wl3::level::LevelFrame;

// No caller reads a register these leave
PORT_EX(UpdateLevel, 0, ALL_REGISTERS) { LevelFrame(gb).update(); }
PORT_EX(ProcessMultiBlock, 0, ALL_REGISTERS) { LevelFrame(gb).change_blocks(); }
