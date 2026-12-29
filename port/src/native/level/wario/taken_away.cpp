#include "taken_away.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation DRAGGED_DOWN{ADDR_Frameset_15f70, ADDR_Frameset_15f7f};
constexpr uint8_t TELEPORT_FRAMES = 180;

} // namespace

void TakenAway::enter_dragged_down()
{
	wario_.state() = WST_DRAGGED_DOWN;
	zero(sound_.sfx_loop_counter(), wario_.state_counter(), wario_.state_cycles(), wario_.attack_counter(),
		wario_.grab_state(), wario_.jump_vel_table(), wario_.jump_vel_index(), wario_.is_smash_attacking(),
		wario_.is_crouching(), wario_.is_rolling());
	wario_.auto_move_state() = 1;
	stand_collision_box();
	animate(AIRBORNE_LOOK, DRAGGED_DOWN);
}

void TakenAway::update_dragged_down()
{
	anim(OAM1);
	if (wario_.auto_move_state())
		return;
	if (progress_.level() == THE_TEMPLE)
		progress_.level_end_screen() = LVLEND_GAME_OVER;
	else
		go(FALL);
}

// He vanishes, then arrives through a room transition
void TakenAway::teleport(uint8_t sound_frame, uint8_t next_state)
{
	wario_.is_intangible() = TRUE;
	anim(OAM1);
	const uint8_t frame = inc_counter();
	if (frame == sound_frame)
		play_sfx(SFX_082);
	if (frame < TELEPORT_FRAMES)
		return;
	wario_.state_counter() = 0;
	wario_.state() = next_state;
	wario_.invincible_counter() = 1;
	room_.transition_param() &= static_cast<uint8_t>(~(1 << ROOMTRANSITIONF_DELAY_F));
	home::trigger_room_transition(gb_);
}

} // namespace wl3::level::wario
