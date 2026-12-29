#include "electric.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioElectricGfx, ADDR_WarioElectricGfx, BANK_OAM_1790e, ADDR_OAM_1790e, OAM1};
constexpr Animation TOUCH_IT{ADDR_Frameset_17b79, ADDR_Frameset_17b76};
constexpr Animation SHOCK{ADDR_Frameset_17b8d, ADDR_Frameset_17b7c};
constexpr Animation DIZZY{ADDR_Frameset_17b9e, ADDR_Frameset_17bad};

} // namespace

void Electric::enter_start()
{
	play_sfx(SFX_040);
	wario_.state() = WST_ELECTRIC_START;
	wario_.invisible_frame() = FALSE;
	stop_moves();
	reset_jump();
	stand_collision_box();
	home::update_level_music(gb_);
	set_pal(rom::WARIO_ELECTRIC_PAL);
	animate(LOOK, TOUCH_IT);
}

void Electric::update_start()
{
	if (transition_or_water() || !anim_and_ended(OAM1))
		return;
	wario_.invincible_counter() = 1;
	wario_.state() = WST_ELECTRIC;
	reset_anim();
	wario_.jump_vel_index() = 0x06;
	stand_collision_box();
	bool crouched = false;
	if (wario_.is_crouching()) { // room to stand up?
		back_up_pos();
		crouched = up_collision();
		if (!still_in(WST_ELECTRIC))
			return;
		wario_.is_crouching() = crouched ? wario_.is_crouching() : FALSE;
		restore_pos();
	}
	set_collision_top(crouched ? CROUCHING_TOP : STANDING_TOP);
	wario_.jump_vel_table() = crouched ? JUMP_VEL_NONE : JUMP_VEL_KNOCK_BACK;
	animate(SHOCK);
}

void Electric::update_bouncing()
{
	if (transition_or_water())
		return;
	anim(OAM1);
	if (front_collision())
		move_by_dir(-1);
	else
		move_by_dir(rising() ? 2 : 1);
	if (wario_.jump_vel_table() == JUMP_VEL_NONE)
		shake_crouched();
	else
		bounce();
}

// Too low to bounce, for as long as there's ground
void Electric::shake_crouched()
{
	const uint8_t frame = wario_.jump_vel_index() + 1;
	wario_.jump_vel_index() = frame;
	if (frame >= MAX_JUMP_VEL_INDEX)
		enter_dizzy();
	else if (!(centre_collision() & 0x0f))
		start_falling(JUMP_VEL_KNOCK_BACK);
}

// Three times, lower and lower
void Electric::bounce()
{
	while (jump_vel_move()) {
		if (!up_collision())
			return;
		wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	}
	if (!landed())
		return;
	const uint8_t bounce = wario_.jump_vel_table() + 1;
	wario_.jump_vel_table() = bounce;
	switch (bounce) {
	case 2: wario_.jump_vel_index() = 0x0a; break;
	case 3: wario_.jump_vel_index() = 0x0e; break;
	default: enter_dizzy(); break;
	}
}

void Electric::enter_dizzy()
{
	play_sfx(SFX_041);
	particle_near(PARTICLE_SMOKE_SMALL, facing_right() ? 8 : -8, -32);
	reset_state_counters();
	flip_dir();
	wario_.state() = WST_ELECTRIC_DIZZY;
	animate(DIZZY);
}

} // namespace wl3::level::wario
