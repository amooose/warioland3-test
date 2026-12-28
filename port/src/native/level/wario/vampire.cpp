#include "vampire.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look VAMPIRE_LOOK{BANK_WarioVampireGfx, ADDR_WarioVampireGfx, BANK_OAM_1fd498, ADDR_OAM_1fd498, OAM2};
constexpr Animation TRANSFORM{ADDR_Frameset_1fd439};
constexpr Animation STAND_STILL{ADDR_Frameset_1fd81c};
constexpr Animation WALK{ADDR_Frameset_1fd825, ADDR_Frameset_1fd82e};
constexpr Animation TURN{ADDR_Frameset_1fd841, ADDR_Frameset_1fd83a};

constexpr Look BAT_LOOK{BANK_WarioBatGfx, ADDR_WarioBatGfx, BANK_OAM_1fd031, ADDR_OAM_1fd031, OAM2};
constexpr Animation BAT_TRANSFORM{ADDR_Frameset_1fd40a, ADDR_Frameset_1fd479};
constexpr Animation BAT_STAND{ADDR_Frameset_1fd45f, ADDR_Frameset_1fd46c};
constexpr Animation BAT_FLY{ADDR_Frameset_1fd42c, ADDR_Frameset_1fd434};

constexpr uint8_t VAMPIRE_TOP = static_cast<uint8_t>(-27);
constexpr uint8_t BAT_TOP = static_cast<uint8_t>(-15);

} // namespace

// ---------------------------------------------------------------------------
// The vampire

void Vampire::enter_transforming()
{
	play_sfx(SFX_045);
	mem_.wario_state() = WST_VAMPIRE_TRANSFORMING;
	touch_states(TOUCH_VANISH, 0x02);
	stand_collision_box();
	stop_everything();
	reset_jump();
	home::update_level_music(gb_);
	set_pal(ADDR_WarioVampirePal);
	animate(BAT_LOOK, TRANSFORM);
}

void Vampire::update_transforming()
{
	if (anim_and_ended(OAM2))
		enter_standing();
}

void Vampire::enter_standing()
{
	mem_.wario_state() = WST_VAMPIRE_IDLING;
	change_look(VAMPIRE_LOOK);
	animate(STAND_STILL, OAM2);
}

void Vampire::update_standing()
{
	const bool ground = centre_collision();
	if (!still_in(WST_VAMPIRE_IDLING))
		return;
	if (!ground) {
		fall();
		return;
	}
	anim(OAM2);
	stand_by_input();
}

void Vampire::stand_by_input()
{
	if (pressed(PAD_B))
		enter_bat_transforming();
	else if (pressed(PAD_A))
		jump();
	else if (held(PAD_RIGHT | PAD_LEFT))
		enter_walking();
}

void Vampire::enter_walking()
{
	mem_.wario_state() = WST_VAMPIRE_WALKING;
	mem_.walk_vel_index() = 0;
	reset_state_counters();
	reset_jump();
	mem_.direction() = sets_off_right() ? DIRECTION_RIGHT : DIRECTION_LEFT;
	animate(WALK, OAM2);
}

void Vampire::update_walking()
{
	if (room_transition_check() || !still_in(WST_VAMPIRE_WALKING))
		return;
	anim(OAM2);
	walk_by_input();
	if (!still_in(WST_VAMPIRE_WALKING))
		return;
	const bool ground = centre_collision();
	if (still_in(WST_VAMPIRE_WALKING) && !ground)
		fall();
}

void Vampire::walk_by_input()
{
	if (held(PAD_B)) {
		enter_bat_transforming();
	} else if (held(PAD_A)) {
		jump();
	} else if (!held(PAD_RIGHT | PAD_LEFT)) {
		enter_standing();
	} else if (facing_right() != held(PAD_RIGHT)) {
		enter_turning();
	} else {
		go(facing_right() ? WALK_IF_POSSIBLE_RIGHT : WALK_IF_POSSIBLE_LEFT);
		cap_walk(0x10, 0x0c);
	}
}

void Vampire::enter_turning()
{
	mem_.wario_state() = WST_VAMPIRE_TURNING;
	flip_dir();
	animate(TURN, OAM2);
}

void Vampire::update_turning()
{
	if (anim_and_ended(OAM2))
		enter_walking();
}

void Vampire::jump()
{
	play_sfx(SFX_01D);
	mem_.jump_vel_index() = 0;
	enter_airborne();
}

void Vampire::fall()
{
	mem_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	enter_airborne();
}

void Vampire::enter_airborne()
{
	mem_.wario_state() = WST_VAMPIRE_AIRBORNE;
	mem_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	reset_anim();
	reset_state_counters();
}

void Vampire::update_airborne()
{
	if (transition_or_water() || !still_in(WST_VAMPIRE_AIRBORNE))
		return;
	anim(OAM2);
	home::apply_jump_velocity(gb_);
	steer();
	cap_walk(0x10, 0x0c);
	if (!still_in(WST_VAMPIRE_AIRBORNE))
		return;
	if (rising()) {
		if (hit_ceiling(WST_VAMPIRE_AIRBORNE))
			fall();
	} else if (landed() && still_in(WST_VAMPIRE_AIRBORNE)) {
		enter_standing();
	}
}

// ---------------------------------------------------------------------------
// The bat

void Vampire::enter_bat_transforming()
{
	play_sfx(SFX_046);
	mem_.wario_state() = WST_BAT_TRANSFORMING;
	mem_.collision_box_top() = BAT_TOP;
	change_look(BAT_LOOK);
	animate(BAT_TRANSFORM, OAM2);
}

void Vampire::update_bat_transforming()
{
	if (anim_and_ended(OAM2))
		enter_bat_standing();
}

void Vampire::enter_bat_standing()
{
	mem_.wario_state() = WST_BAT_IDLING;
	mem_.sfx_loop_counter() = 0;
	reset_jump();
	animate(BAT_STAND, OAM2);
}

void Vampire::update_bat_standing()
{
	const bool ground = centre_collision();
	if (!still_in(WST_BAT_IDLING))
		return;
	if (!ground) {
		enter_bat_falling();
		return;
	}
	sfx_loop(32, SFX_FLAP);
	anim(OAM2);
	if (pressed(PAD_B))
		bat_change_back();
	else if (pressed(PAD_A))
		enter_bat_flying();
}

// Only where there's room for the vampire
void Vampire::bat_change_back()
{
	mem_.collision_box_top() = VAMPIRE_TOP;
	const bool ceiling = up_collision();
	if (!still_in(WST_BAT_IDLING))
		return;
	if (!ceiling) {
		enter_transforming();
		return;
	}
	mem_.collision_box_top() = BAT_TOP;
	play_sfx(SFX_0E5);
}

void Vampire::enter_bat_flying()
{
	mem_.wario_state() = WST_BAT_FLYING;
	mem_.sfx_loop_counter() = 0;
	mem_.jump_vel_index() = 0;
	mem_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	animate(BAT_FLY, OAM2);
}

void Vampire::update_bat_flying()
{
	if (transition_or_water() || !still_in(WST_BAT_FLYING))
		return;
	sfx_loop(16, SFX_FLAP);
	anim(OAM2);
	const bool ceiling = up_collision();
	if (!still_in(WST_BAT_FLYING))
		return;
	if (ceiling) {
		enter_bat_falling();
		return;
	}
	bat_flap_up();
	if (still_in(WST_BAT_FLYING))
		bat_steer();
}

// Up while A is held, for a while
void Vampire::bat_flap_up()
{
	if (!held(PAD_A)) {
		enter_bat_falling();
		return;
	}
	const uint8_t frame = mem_.jump_vel_index() + 1;
	mem_.jump_vel_index() = frame;
	if (frame > MAX_JUMP_VEL_INDEX) {
		enter_bat_falling();
		return;
	}
	routines_.in_bank(BANK_Func_1f863, ADDR_Func_1f863, [&] { move_y(-ROM(gb_, SwimStraightVelTable)[frame]); });
}

void Vampire::bat_steer()
{
	steer();
	cap_walk(0x08, 0x04);
	if (mem_.is_turning())
		animate(BAT_FLY, OAM2);
}

void Vampire::enter_bat_falling()
{
	mem_.wario_state() = WST_BAT_FALLING;
	start_falling(JUMP_VEL_HIGH_JUMP);
}

void Vampire::update_bat_falling()
{
	if (transition_or_water() || !still_in(WST_BAT_FALLING))
		return;
	anim(OAM2);
	if (pressed(PAD_A)) {
		enter_bat_flying();
		return;
	}
	home::apply_jump_velocity(gb_);
	bat_steer();
	const bool ground = airborne_collision();
	if (!still_in(WST_BAT_FALLING) || !ground)
		return;
	update_pos_y();
	enter_bat_standing();
}

} // namespace wl3::level::wario
