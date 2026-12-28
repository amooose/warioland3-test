#include "blind.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation STAND_STILL{ADDR_Frameset_14252, ADDR_Frameset_1425f};
constexpr Animation WALK{ADDR_Frameset_149b4, ADDR_Frameset_149c5};
constexpr Animation TURN{ADDR_Frameset_14cbe, ADDR_Frameset_14cc5};
constexpr Animation AIRBORNE{ADDR_Frameset_15f94, ADDR_Frameset_15f97};

} // namespace

void Blind::enter_standing()
{
	mem_.wario_state() = WST_BLIND_IDLING;
	stop_everything();
	zero(mem_.sfx_loop_counter(), mem_.walk_vel_index(), mem_.jump_vel_table(), mem_.jump_vel_index(),
		mem_.invisible_frame());
	stand_collision_box();
	home::update_level_music(gb_);
	set_pal(ADDR_WarioDefaultPal);
	animate(IDLE_LOOK, STAND_STILL);
}

void Blind::update_standing()
{
	anim(OAM1);
	if (pressed(PAD_A))
		jump();
	else if (held(PAD_RIGHT | PAD_LEFT))
		enter_walking();
	if (still_in(WST_BLIND_IDLING) && !centre_collision())
		fall();
}

void Blind::enter_walking()
{
	mem_.walk_vel_index() = 0;
	mem_.wario_state() = WST_BLIND_WALKING;
	mem_.sfx_loop_counter() = 0;
	mem_.jump_vel_index() = 0;
	animate(WALKING_LOOK, Animation(sets_off_right() ? WALK.right : WALK.left));
}

void Blind::update_walking()
{
	if (room_transition_check())
		return;
	anim(OAM1);
	if (bumped(WST_BLIND_WALKING))
		return;
	walk_by_input();
	if (!still_in(WST_BLIND_WALKING))
		return;
	if (centre_collision())
		update_pos_y();
	else
		fall();
}

bool Blind::bumped(uint8_t state)
{
	const bool hit = front_collision();
	if (!still_in(state))
		return true;
	if (hit)
		recover();
	return hit;
}

void Blind::walk_by_input()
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
		cap_walk(0x10, 0x0c);
}

void Blind::enter_turning()
{
	mem_.wario_state() = WST_BLIND_TURNING;
	animate(TURNING_LOOK, TURN);
}

void Blind::update_turning()
{
	anim(OAM1);
	if (pressed(PAD_A))
		jump();
	else if (anim_ended())
		enter_walking();
}

void Blind::jump()
{
	play_sfx(SFX_JUMP);
	mem_.jump_vel_index() = 0;
	mem_.is_smash_attacking() = FALSE;
	mem_.jumping_upwards() = TRUE;
	mem_.jump_vel_table() = JUMP_VEL_NORMAL;
	enter_airborne();
}

void Blind::fall()
{
	mem_.jumping_upwards() = FALSE;
	start_falling(JUMP_VEL_HIGH_JUMP);
	enter_airborne();
}

void Blind::enter_airborne()
{
	mem_.wario_slope_interaction() = 0;
	mem_.wario_state() = WST_BLIND_AIRBORNE;
	zero(mem_.wario_state_counter(), mem_.wario_state_cycles(), mem_.is_crouching(), mem_.attack_counter());
	animate(AIRBORNE_LOOK, AIRBORNE);
	if (mem_.is_on_steppable_object())
		update_airborne();
}

void Blind::update_airborne()
{
	if (transition_or_water() || bumped(WST_BLIND_AIRBORNE))
		return;
	home::apply_jump_velocity(gb_);
	steer();
	cap_walk(0x10, 0x0c);
	if (!still_in(WST_BLIND_AIRBORNE))
		return;
	if (rising()) {
		if (hit_ceiling(WST_BLIND_AIRBORNE))
			fall();
	} else if (landed()) {
		enter_standing();
	}
}

} // namespace wl3::level::wario
