#include "on_fire.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioHotGfx, ADDR_WarioHotGfx, BANK_OAM_1673c, ADDR_OAM_1673c, OAM1};
constexpr Animation CATCH{ADDR_Frameset_16b38, ADDR_Frameset_16b49};
constexpr Animation RUN{ADDR_Frameset_16b14, ADDR_Frameset_16b1d}; // after it
constexpr Animation HOT{ADDR_Frameset_16b26, ADDR_Frameset_16b2f};

constexpr Look BURNT_LOOK{BANK_WarioBurntGfx, ADDR_WarioBurntGfx, BANK_OAM_16b6c, ADDR_OAM_16b6c, OAM1};
constexpr Animation BURNT{ADDR_Frameset_16e47, ADDR_Frameset_16e72};

} // namespace

// ---------------------------------------------------------------------------
// On fire

void OnFire::catch_fire()
{
	wario_.state_counter() = 0;
	enter_running();
}

// (landing from a jump, he's in the running animation already)
void OnFire::enter_running()
{
	wario_.state() = WST_ON_FIRE;
	zero(wario_.invisible_frame(), sound_.sfx_loop_counter(), wario_.state_cycles(), wario_.grab_state(),
		wario_.attack_counter(), wario_.is_crouching(), wario_.is_rolling(), wario_.is_smash_attacking());
	reset_jump();
	stand_collision_box();
	if (wario_.state_counter())
		return;
	set_pal(rom::WARIO_ON_FIRE_PAL);
	animate(LOOK, CATCH);
}

void OnFire::update_running()
{
	if (room_transition_check())
		return;
	sfx_loop(14, SFX_01E);
	keep_running_animation();
	anim(OAM1);
	if (tick_duration() == HOT_WARIO_TRANSITION_DURATION) {
		enter_hot();
		return;
	}
	run();
	if (!still_in(WST_ON_FIRE))
		return;
	if (centre_collision())
		update_pos_y();
	else
		fall();
}

void OnFire::keep_running_animation()
{
	if (!first_animation_ended())
		return;
	wario_.state_counter() = 1;
	change_animation(RUN);
}

void OnFire::run()
{
	if (pressed(PAD_A) && !up_collision()) {
		jump();
		return;
	}
	if (!front_collision()) {
		walk_with_velocity(facing_right());
		cap_walk(0x14, 0x10);
		return;
	}
	wario_.direction() = facing_right() ? DIRECTION_LEFT : DIRECTION_RIGHT;
	back_away(2);
	if (centre_collision() && front_collision()) { // stuck between two walls
		wario_.transformation_duration() = HOT_WARIO_TRANSITION_DURATION;
		enter_hot();
	}
}

void OnFire::bounce_off()
{
	flip_dir();
	back_away(3);
}

// Turned round already
void OnFire::back_away(int distance)
{
	move_by_dir(distance);
	change_animation(wario_.state_counter() ? RUN : CATCH);
	anim(OAM1);
}

void OnFire::jump()
{
	play_sfx(SFX_JUMP);
	wario_.jump_vel_index() = 0;
	wario_.jump_vel_table() = JUMP_VEL_NORMAL;
	enter_running_airborne();
}

void OnFire::fall()
{
	start_falling(JUMP_VEL_HIGH_JUMP);
	enter_running_airborne();
}

void OnFire::enter_running_airborne()
{
	wario_.state_cycles() = 0;
	wario_.state() = WST_ON_FIRE_AIRBORNE;
}

void OnFire::update_running_airborne()
{
	if (room_transition_check())
		return;
	if (blocks_state_.water_interaction()) {
		put_out();
		return;
	}
	keep_running_animation();
	anim(OAM1);
	home::apply_jump_velocity(gb_);
	coast();
	cap_walk(0x14, 0x10);
	if (front_collision()) {
		wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
		bounce_off();
	}
	if (!still_in(WST_ON_FIRE_AIRBORNE))
		return;
	if (rising()) {
		if (hit_ceiling(WST_ON_FIRE_AIRBORNE))
			fall();
	} else if (landed(WST_ON_FIRE_AIRBORNE)) {
		go(CATCH_FIRE);
	}
}

// ---------------------------------------------------------------------------
// Hot Wario

void OnFire::enter_hot()
{
	wario_.transformation_progress() = 2;
	wario_.state() = WST_HOT;
	sound_.sfx_loop_counter() = 0;
	reset_state_counters();
	touch_states(TOUCH_VANISH, 0x02);
	if (held(PAD_RIGHT | PAD_LEFT))
		wario_.direction() = held(PAD_RIGHT) ? DIRECTION_RIGHT : DIRECTION_LEFT;
	animate(HOT);
}

void OnFire::update_hot()
{
	if (room_transition_check())
		return;
	sfx_loop(16, SFX_01F);
	anim(OAM1);
	const uint16_t left = tick_duration();
	if (left == 1) {
		enter_burnt();
		return;
	}
	heat_up(left);
	steer_hot();
	if (!still_in(WST_HOT))
		return;
	if (centre_collision()) {
		update_pos_y();
		return;
	}
	center_on_ladder(); // the block he drops through
	fall_hot();
}

// Redder as his time runs out
void OnFire::heat_up(uint16_t frames_left)
{
	switch (frames_left) {
	case 224: set_pal(rom::WARIO_HOT1_PAL); break;
	case 164: set_pal(rom::WARIO_HOT2_PAL); break;
	case 60: set_pal(rom::WARIO_HOT3_PAL); break;
	}
}

void OnFire::steer_hot()
{
	if (!held(PAD_RIGHT | PAD_LEFT))
		return;
	const bool right = held(PAD_RIGHT);
	if (facing_right() != right) {
		wario_.direction() = right ? DIRECTION_RIGHT : DIRECTION_LEFT;
		animate(HOT);
	}
	if (!front_collision())
		move_by_dir(1);
}

void OnFire::fall_hot()
{
	start_falling(JUMP_VEL_NORMAL);
	wario_.state() = WST_HOT_AIRBORNE;
	wario_.state_counter() = 8; // frames straight down
}

void OnFire::update_hot_airborne()
{
	if (room_transition_check())
		return;
	if (blocks_state_.water_interaction()) {
		put_out();
		return;
	}
	anim(OAM1);
	home::apply_jump_velocity(gb_);
	if (const uint8_t wait = wario_.state_counter()) {
		wario_.state_counter() = wait - 1;
	} else {
		steer();
		cap_walk(0x08, 0x04);
		if (wario_.is_turning())
			animate(HOT);
	}
	if (!still_in(WST_HOT_AIRBORNE))
		return;
	if (rising()) {
		if (hit_ceiling(WST_HOT_AIRBORNE))
			fall_hot();
	} else if (landed(WST_HOT_AIRBORNE)) {
		enter_hot();
	}
}

void OnFire::enter_burnt()
{
	play_sfx(SFX_022);
	wario_.state() = WST_BURNT;
	reset_state_counters();
	set_pal(rom::WARIO_ON_FIRE_PAL);
	animate(BURNT_LOOK, BURNT);
}

void OnFire::put_out()
{
	home::clear_transformation_values(gb_);
	wario_.invincible_counter() = 16;
	home::update_level_music(gb_);
	particle_on_surface(PARTICLE_SMOKE_LARGE);
	play_sfx(SFX_SPLASH);
	go(DIVE);
}

} // namespace wl3::level::wario
