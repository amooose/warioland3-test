#include "taken_away.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation DRAGGED_DOWN{ADDR_Frameset_15f70, ADDR_Frameset_15f7f};
constexpr uint8_t TELEPORT_FRAMES = 180;

} // namespace

void TakenAway::enter_dragged_down()
{
	mem_.wario_state() = WST_DRAGGED_DOWN;
	zero(mem_.sfx_loop_counter(), mem_.wario_state_counter(), mem_.wario_state_cycles(), mem_.attack_counter(),
		mem_.grab_state(), mem_.jump_vel_table(), mem_.jump_vel_index(), mem_.is_smash_attacking(),
		mem_.is_crouching(), mem_.is_rolling());
	mem_.auto_move_state() = 1;
	stand_collision_box();
	animate(AIRBORNE_LOOK, DRAGGED_DOWN);
}

void TakenAway::update_dragged_down()
{
	anim(OAM1);
	if (mem_.auto_move_state())
		return;
	if (mem_.level() == THE_TEMPLE)
		mem_.level_end_screen() = LVLEND_GAME_OVER;
	else
		go(FALL);
}

// He vanishes, then arrives through a room transition
void TakenAway::teleport(uint8_t sound_frame, uint8_t next_state)
{
	mem_.is_intangible() = TRUE;
	anim(OAM1);
	const uint8_t frame = inc_counter();
	if (frame == sound_frame)
		play_sfx(SFX_082);
	if (frame < TELEPORT_FRAMES)
		return;
	mem_.wario_state_counter() = 0;
	mem_.wario_state() = next_state;
	mem_.invincible_counter() = 1;
	mem_.room_transition_param() &= static_cast<uint8_t>(~(1 << ROOMTRANSITIONF_DELAY_F));
	home::trigger_room_transition(gb_);
}

} // namespace wl3::level::wario
