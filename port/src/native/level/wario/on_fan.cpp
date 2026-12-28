#include "on_fan.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look FAN_LOOK = {BANK_WarioFanGfx, ADDR_WarioFanGfx, BANK_OAM_1dc000, ADDR_OAM_1dc000, OAM3};
constexpr Animation START{ADDR_Frameset_1dc37f, ADDR_Frameset_1dc3c3};
constexpr Animation LIFT{ADDR_Frameset_1dc374, ADDR_Frameset_1dc3b8};
constexpr Animation TURN{ADDR_Frameset_1dc38e, ADDR_Frameset_1dc389};
constexpr Animation SPIN{ADDR_Frameset_1dc393};
constexpr Animation RECOVER{ADDR_Frameset_1dc384, ADDR_Frameset_1dc3c8};

} // namespace

void OnFan::enter_start()
{
	mem_.wario_state() = WST_FAN_START;
	stand_collision_box();
	stop_moves();
	mem_.sfx_loop_counter() = 0;
	mem_.jump_vel_index() = 0;
	mem_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	home::update_level_music(gb_);
	animate(FAN_LOOK, START);
}

void OnFan::update_start()
{
	look_at_ankles();
	hum();
	if (anim_and_ended(OAM3))
		enter_lifting();
}

void OnFan::enter_lifting()
{
	mem_.walk_vel_index() = 0;
	mem_.wario_state() = WST_FAN_LIFTING;
	mem_.sfx_loop_counter() = 0;
	animate(LIFT, OAM3);
}

void OnFan::update_lifting()
{
	look_at_ankles();
	if (!mem_.is_in_air_current()) {
		enter_recovering();
		return;
	}
	hum();
	anim(OAM3);
	rise();
	if (still_in(WST_FAN_LIFTING) && drift())
		enter_turning();
}

void OnFan::rise()
{
	look_at_middle();
	if (mem_.is_in_air_current())
		move_y(-1);
	else
		enter_spinning(); // at the top of the current
}

void OnFan::enter_turning()
{
	flip_dir();
	mem_.wario_state() = WST_FAN_TURNING;
	animate(TURN, OAM3);
}

void OnFan::update_turning()
{
	rise();
	if (!still_in(WST_FAN_TURNING))
		return;
	hum();
	if (anim_and_ended(OAM3))
		enter_lifting();
}

void OnFan::enter_spinning()
{
	mem_.wario_state() = WST_FAN_SPINNING;
	animate(SPIN, OAM3);
}

void OnFan::update_spinning()
{
	look_at_ankles();
	if (!mem_.is_in_air_current()) {
		enter_recovering();
		return;
	}
	hum();
	anim(OAM3);
	if (drift())
		enter_turning();
}

void OnFan::enter_recovering()
{
	mem_.wario_state() = WST_FAN_RECOVERING;
	animate(RECOVER, OAM3);
}

void OnFan::update_recovering()
{
	if (anim_and_ended(OAM3))
		recover_vulnerable();
}

} // namespace wl3::level::wario
