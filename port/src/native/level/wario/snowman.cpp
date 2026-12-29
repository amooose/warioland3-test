#include "snowman.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioSnowmanGfx, ADDR_WarioSnowmanGfx, BANK_OAM_1feec7, ADDR_OAM_1feec7, OAM2};
constexpr Look SNOWBALL_LOOK{BANK_WarioSnowballGfx, ADDR_WarioSnowballGfx, BANK_OAM_1ff64a, ADDR_OAM_1ff64a, OAM2};

constexpr Animation FREEZE{ADDR_Frameset_1ff560, ADDR_Frameset_1ff5a3};
constexpr Animation STAND_STILL{ADDR_Frameset_1ff5f8, ADDR_Frameset_1ff5fb};
constexpr Animation WALK{ADDR_Frameset_1ff5e6, ADDR_Frameset_1ff5ef};
constexpr Animation TURN{ADDR_Frameset_1ff605, ADDR_Frameset_1ff5fe};
constexpr Animation HOP{ADDR_Frameset_1ff60c, ADDR_Frameset_1ff617};
constexpr Animation DROP{ADDR_Frameset_1ff622, ADDR_Frameset_1ff625};
constexpr Animation LAND{ADDR_Frameset_1ff60c, ADDR_Frameset_1ff617};
constexpr Animation BUMP{ADDR_Frameset_1ff628, ADDR_Frameset_1ff639};

constexpr Animation ROLL_SMALL{ADDR_Frameset_1ff956, ADDR_Frameset_1ff92b};
constexpr Animation ROLL_MEDIUM{ADDR_Frameset_1ff963, ADDR_Frameset_1ff938};
constexpr Animation ROLL_BIG{ADDR_Frameset_1ff970, ADDR_Frameset_1ff945};
constexpr Animation BREAK{ADDR_Frameset_1ff981};

// How far a snowball has rolled (wWarioStateCounter, in pixels) at each size
constexpr uint8_t MEDIUM_DISTANCE = 0x70;
constexpr uint8_t BIG_DISTANCE = 0xe0;
constexpr uint8_t COUNTED_DISTANCE = 0xf8;

} // namespace

// ---------------------------------------------------------------------------
// The snowman

void Snowman::enter_start()
{
	play_sfx(SFX_047);
	wario_.state() = WST_SNOWMAN_START;
	stand_collision_box();
	stop_everything();
	wario_.jump_vel_index() = wario_.jump_vel_table() ? FALLING_JUMP_VEL_INDEX : 0;
	home::update_level_music(gb_);
	set_pal(rom::WARIO_SNOWMAN_PAL);
	animate(LOOK, FREEZE);
}

void Snowman::update_start()
{
	if (transition_or_water())
		return;
	if (on_ground() && anim_and_ended(OAM2))
		enter_standing();
}

void Snowman::enter_standing()
{
	wario_.walk_vel_index() = 0;
	wario_.state() = WST_SNOWMAN_IDLE;
	sound_.sfx_loop_counter() = 0;
	animate(STAND_STILL, OAM2);
}

void Snowman::update_standing()
{
	if (transition_or_water())
		return;
	if (pressed(PAD_A))
		jump();
	else if (held(PAD_RIGHT | PAD_LEFT))
		enter_walking();
	if (still_in(WST_SNOWMAN_IDLE) && !centre_collision())
		fall();
}

void Snowman::enter_walking()
{
	wario_.walk_vel_index() = 0;
	wario_.state() = WST_SNOWMAN_WALKING;
	sound_.sfx_loop_counter() = 0;
	wario_.jump_vel_index() = 0;
	animate(Animation(sets_off_right() ? WALK.right : WALK.left), OAM2);
}

void Snowman::update_walking()
{
	if (room_transition_check())
		return;
	sfx_loop(28, SFX_FAT_WALK);
	anim(OAM2);
	walk_by_input();
	if (!still_in(WST_SNOWMAN_WALKING))
		return;
	if (!centre_collision()) {
		fall();
		return;
	}
	if (!wario_.slope_interaction())
		return;
	update_pos_y();
	become_snowball();
}

void Snowman::walk_by_input()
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

void Snowman::enter_turning()
{
	wario_.state() = WST_SNOWMAN_TURNING;
	animate(TURN, OAM2);
}

void Snowman::update_turning()
{
	if (transition_or_water())
		return;
	anim(OAM2);
	if (pressed(PAD_A))
		jump();
	else if (anim_ended())
		enter_walking();
}

void Snowman::jump()
{
	play_sfx(SFX_JUMP);
	zero(wario_.jump_vel_index(), wario_.is_smash_attacking(), wario_.state_counter());
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	enter_airborne(HOP);
}

void Snowman::fall()
{
	start_falling(JUMP_VEL_NORMAL);
	wario_.is_smash_attacking() = TRUE;
	wario_.state_counter() = 1;
	enter_airborne(DROP);
}

void Snowman::enter_airborne(Animation animation)
{
	wario_.state() = WST_SNOWMAN_AIRBORNE;
	wario_.state_cycles() = 0;
	animate(animation, OAM2);
}

void Snowman::update_airborne()
{
	if (transition_or_water())
		return;
	anim(OAM2);
	if (first_animation_ended()) {
		wario_.state_counter() = 1;
		animate(DROP, OAM2);
	}
	drop_heavily();
	if (!still_in(WST_SNOWMAN_AIRBORNE))
		return;
	if (rising()) {
		if (hit_ceiling(WST_SNOWMAN_AIRBORNE))
			fall();
	} else if (landed()) {
		land();
	}
}

void Snowman::land()
{
	centre_collision();
	if (wario_.slope_interaction()) {
		become_snowball();
		return;
	}
	shake_ground(SFX_024);
	wario_.state() = WST_SNOWMAN_LANDING;
	zero(wario_.jump_vel_table(), wario_.jump_vel_index(), wario_.is_smash_attacking(), wario_.state_counter());
	animate(LAND, OAM2);
}

void Snowman::update_landing()
{
	anim(OAM2);
	if (!camera_.ground_shake_counter())
		enter_standing();
}

void Snowman::enter_bumped()
{
	wario_.state() = WST_SNOWMAN_BUMPED;
	reset_jump();
	animate(BUMP, OAM2);
}

void Snowman::update_bumped()
{
	if (anim_and_ended(OAM2))
		enter_standing();
}

// ---------------------------------------------------------------------------
// The snowball

// Down the slope
void Snowman::become_snowball()
{
	wario_.transformation_progress() = SMALL;
	wario_.state_counter() = 0;
	wario_.direction() = static_cast<uint8_t>((wario_.slope_interaction() & 0x0f) - 1);
	animate(SNOWBALL_LOOK, ROLL_SMALL);
	enter_rolling();
}

void Snowman::enter_rolling()
{
	wario_.state() = WST_SNOWBALL_ROLLING;
	zero(sound_.sfx_loop_counter(), wario_.jump_vel_table(), wario_.jump_vel_index(), wario_.is_smash_attacking());
}

void Snowman::update_rolling()
{
	if (room_transition_check())
		return;
	grow();
	sfx_loop(12, SFX_ROLL);
	anim(OAM2);
	const uint8_t moved = walk_with_velocity(facing_right());
	if (wario_.transformation_progress() < BIG && wario_.state_counter() < COUNTED_DISTANCE)
		wario_.state_counter() += moved;
	limit_roll();
	if (against_wall()) {
		enter_crash();
		return;
	}
	if (centre_collision()) {
		update_pos_y();
		return;
	}
	wario_.state() = WST_SNOWBALL_AIRBORNE;
	start_falling(JUMP_VEL_HIGH_JUMP);
}

void Snowman::grow()
{
	const uint8_t size = wario_.transformation_progress();
	const uint8_t distance = wario_.state_counter();
	Animation animation = ROLL_MEDIUM;
	if (size == BIG)
		return;
	if (size == MEDIUM) {
		if (distance < BIG_DISTANCE)
			return;
		wario_.transformation_progress() = BIG;
		wario_.animation_frame() += 2;
		animation = ROLL_BIG;
	} else {
		if (distance < MEDIUM_DISTANCE)
			return;
		wario_.transformation_progress() = MEDIUM;
	}
	// on from the frame it's at
	wario_.frame_duration() = 0;
	change_animation(animation);
}

void Snowman::update_rolling_airborne()
{
	if (transition_or_water())
		return;
	anim(OAM2);
	if (against_wall()) {
		enter_crash();
		return;
	}
	home::apply_jump_velocity(gb_);
	coast();
	limit_roll();
	if (landed())
		enter_rolling();
}

void Snowman::enter_crash()
{
	wario_.transformation_progress() = NO_SNOWBALL;
	wario_.state() = WST_SNOWBALL_CRASH;
	flip_dir();
	move_by_dir(2);
	reset_state_counters();
	animate(BREAK, OAM2);
}

void Snowman::update_crash()
{
	if (!anim_and_ended(OAM2))
		return;
	particle_at_wario(PARTICLE_SNOW);
	recover();
}

} // namespace wl3::level::wario
