#include "fat.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioFatGfx, ADDR_WarioFatGfx, BANK_OAM_1742d, ADDR_OAM_1742d, OAM1};
constexpr Animation EAT{ADDR_Frameset_1789c, ADDR_Frameset_178c3};
constexpr Animation STAND_STILL{ADDR_Frameset_1781c, ADDR_Frameset_1781f};
constexpr Animation WALK{ADDR_Frameset_17822, ADDR_Frameset_1782b};
constexpr Animation TURN{ADDR_Frameset_178f3, ADDR_Frameset_178ea};
constexpr Animation BUMP{ADDR_Frameset_178fc, ADDR_Frameset_17905};
constexpr Animation HOP{ADDR_Frameset_17834, ADDR_Frameset_17839};
constexpr Animation DROP{ADDR_Frameset_1783e, ADDR_Frameset_17841};
constexpr Animation LAND{ADDR_Frameset_17872, ADDR_Frameset_17887};
constexpr Animation GET_THIN{ADDR_Frameset_17844, ADDR_Frameset_1785b};

} // namespace

void Fat::enter_eating()
{
	play_sfx(SFX_03A);
	zero(wario_.invisible_frame(), sound_.sfx_loop_counter());
	stop_moves();
	if (wario_.jump_vel_table())
		wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	home::update_level_music(gb_);
	wario_.state() = WST_FAT_EATING;
	stand_collision_box();
	animate(LOOK, EAT);
}

void Fat::update_eating()
{
	if (room_transition_check())
		return;
	if (blocks_state_.water_interaction()) {
		enter_sinking();
		return;
	}
	if (!on_ground() || !anim_and_ended(OAM1))
		return;
	wario_.collision_box_left() = static_cast<uint8_t>(-9);
	wario_.collision_box_right() = 9;
	enter_standing();
}

void Fat::enter_standing()
{
	wario_.state() = WST_FAT_IDLING;
	touch_states(TOUCH_ATTACK, 0x01);
	reset_jump();
	animate(STAND_STILL);
}

void Fat::update_standing()
{
	if (room_transition_check())
		return;
	if (pressed(PAD_A))
		jump();
	else if (held(PAD_RIGHT | PAD_LEFT))
		enter_walking();
	if (still_in(WST_FAT_IDLING) && !centre_collision())
		fall();
}

void Fat::enter_walking()
{
	wario_.walk_vel_index() = 0;
	wario_.state() = WST_FAT_WALKING;
	sound_.sfx_loop_counter() = 0;
	wario_.jump_vel_index() = 0;
	animate(WALK);
}

void Fat::update_walking()
{
	if (room_transition_check())
		return;
	sfx_loop(28, SFX_FAT_WALK);
	anim(OAM1);
	if (digested()) {
		enter_recovering();
		return;
	}
	walk_by_input();
	if (!still_in(WST_FAT_WALKING))
		return;
	if (centre_collision())
		update_pos_y();
	else
		fall();
}

bool Fat::digested()
{
	const uint16_t left = tick_duration();
	return !left || left >= 0x200; // it went below 0
}

void Fat::walk_by_input()
{
	if (pressed(PAD_A)) {
		jump();
		return;
	}
	bool turned;
	if (!walk_or_turn(&turned))
		enter_standing();
	else if (turned)
		enter_turning();
	else
		cap_walk(0x08, 0x04);
}

void Fat::enter_turning()
{
	wario_.state() = WST_FAT_TURNING;
	animate(TURN);
}

void Fat::update_turning()
{
	if (room_transition_check())
		return;
	anim(OAM1);
	if (pressed(PAD_A))
		jump();
	else if (anim_ended())
		enter_walking();
}

void Fat::enter_bumped()
{
	wario_.state() = WST_FAT_BUMPING;
	reset_jump();
	animate(BUMP);
}

void Fat::update_bumped()
{
	if (anim_and_ended(OAM1))
		enter_standing();
}

void Fat::jump()
{
	play_sfx(SFX_JUMP);
	zero(wario_.jump_vel_index(), wario_.is_smash_attacking(), wario_.state_counter());
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	enter_airborne(HOP);
}

void Fat::fall()
{
	start_falling(JUMP_VEL_NORMAL);
	wario_.is_smash_attacking() = TRUE;
	wario_.state_counter() = 1;
	enter_airborne(DROP);
}

void Fat::enter_airborne(Animation animation)
{
	wario_.state_cycles() = 0;
	animate(animation);
	wario_.state() = WST_FAT_AIRBORNE;
}

void Fat::update_airborne()
{
	if (room_transition_check())
		return;
	if (blocks_state_.water_interaction()) {
		enter_sinking();
		return;
	}
	if (!tick_duration())
		wario_.transformation_duration() = 1; // it ends once he has landed
	anim(OAM1);
	if (first_animation_ended()) {
		wario_.state_counter() = 1;
		animate(DROP);
	}
	drop_heavily();
	if (!still_in(WST_FAT_AIRBORNE))
		return;
	if (rising()) {
		if (hit_ceiling(WST_FAT_AIRBORNE))
			fall();
	} else if (landed()) {
		shake_ground(SFX_024);
		enter_landing();
	}
}

void Fat::enter_landing()
{
	wario_.state() = WST_FAT_LANDING;
	zero(wario_.jump_vel_table(), wario_.jump_vel_index(), wario_.is_smash_attacking(), wario_.state_counter());
	animate(LAND);
}

void Fat::update_landing()
{
	if (digested()) {
		enter_recovering();
		return;
	}
	anim(OAM1);
	if (!camera_.ground_shake_counter())
		enter_standing();
}

void Fat::enter_sinking()
{
	particle_on_surface(PARTICLE_SPLASH);
	play_sfx(SFX_SPLASH);
	wario_.state() = WST_FAT_SINKING;
	reset_jump();
	wario_.is_smash_attacking() = FALSE;
	reset_state_counters();
	wario_.is_intangible() = TRUE;
	animate(LAND);
}

void Fat::update_sinking()
{
	anim(OAM1);
	if (game_.global_counter() % 16 == 0)
		particle_near(PARTICLE_BUBBLES, facing_right() ? 4 : -4, -16);
	move_y(1);
	if (centre_collision())
		recover_in_water();
}

void Fat::enter_recovering()
{
	wario_.state() = WST_FAT_RECOVERING;
	touch_states(TOUCH_BUMP, 0x02);
	reset_jump();
	wario_.is_smash_attacking() = FALSE;
	reset_state_counters();
	animate(GET_THIN);
}

} // namespace wl3::level::wario
