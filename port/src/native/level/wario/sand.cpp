#include "sand.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation AFLOAT{ADDR_Frameset_15f94, ADDR_Frameset_15f97};
constexpr Animation STANDING{ADDR_Frameset_14252, ADDR_Frameset_1425f};

} // namespace

void InSand::enter_sinking()
{
	mem_.grab_state() = 0;
	mem_.wario_state() = WST_SAND_FALLING;
	stand_collision_box();
	zero(mem_.jump_vel_index(), mem_.jump_vel_table(), mem_.wario_state_counter(), mem_.wario_state_cycles(),
		mem_.is_smash_attacking(), mem_.attack_counter(), mem_.is_rolling(), mem_.swim_vel_index(),
		mem_.is_crouching(), mem_.unused_c0e0());
	set_pal(ADDR_WarioDefaultPal);
	animate(AIRBORNE_LOOK, AFLOAT);
}

void InSand::update_sinking()
{
	sink_or_jump();
	if (!still_in(WST_SAND_FALLING) || !centre_collision())
		return;
	update_pos_y();
	enter_standing();
}

void InSand::sink_or_jump()
{
	if (pressed(PAD_A)) {
		enter_jumping();
		return;
	}
	if (!centre_collision())
		move_y(held(PAD_DOWN) ? 2 : 1);
	if (!front_collision())
		drift();
}

void InSand::enter_jumping()
{
	play_sfx(SFX_JUMP);
	mem_.wario_state() = WST_SAND_JUMPING;
	zero(mem_.jump_vel_index(), mem_.wario_state_counter(), mem_.wario_state_cycles());
	mem_.jump_vel_table() = 1;
	animate(AIRBORNE_LOOK, AFLOAT);
}

void InSand::update_jumping()
{
	look_at_ankles();
	if (!mem_.is_in_sand()) {
		go(JUMP_OUT_OF_SAND);
		return;
	}
	home::apply_jump_velocity(gb_);
	drift();
	if (!held(PAD_A) || mem_.jump_vel_index() >= FALLING_JUMP_VEL_INDEX || up_collision())
		enter_sinking();
}

void InSand::drift()
{
	steer();
	limit_speed();
	if (mem_.is_turning())
		animate_afloat();
}

void InSand::animate_afloat() { animate(AFLOAT); }

void InSand::limit_speed()
{
	if (mem_.walk_vel_index() >= TOP_SPEED)
		mem_.walk_vel_index() = 0;
}

void InSand::enter_standing()
{
	mem_.wario_state() = WST_SAND_IDLING;
	reset_jump();
	animate(IDLE_LOOK, STANDING);
}

void InSand::update_standing()
{
	if (pressed(PAD_A))
		enter_jumping();
	else if (held(PAD_RIGHT | PAD_LEFT))
		enter_walking();
}

void InSand::enter_walking()
{
	mem_.walk_vel_index() = 0;
	mem_.wario_state() = WST_SAND_WALKING;
	if (held(PAD_RIGHT))
		mem_.direction() = DIRECTION_RIGHT;
	else if (held(PAD_LEFT))
		mem_.direction() = DIRECTION_LEFT;
	zero(mem_.sfx_loop_counter(), mem_.jump_vel_index(), mem_.jump_vel_table());
	animate_walking();
}

void InSand::update_walking()
{
	sfx_loop(0x24, SFX_WALK);
	anim(OAM1);
	walk_by_input();
	if (!still_in(WST_SAND_WALKING) || room_transition_check())
		return;
	if (!centre_collision())
		enter_sinking();
}

void InSand::walk_by_input()
{
	if (pressed(PAD_A)) {
		enter_jumping();
		return;
	}
	if (!held(PAD_RIGHT | PAD_LEFT)) {
		enter_standing();
		return;
	}
	const bool right = held(PAD_RIGHT);
	// bug: entering from standing has already turned him, so he only turns
	// here when the other way is pressed without letting go
	if (facing_right() != right) {
		enter_turning();
		return;
	}
	mem_.direction() = right ? DIRECTION_RIGHT : DIRECTION_LEFT;
	if (front_collision())
		return;
	walk_with_velocity(right);
	limit_speed();
}

void InSand::enter_turning()
{
	mem_.wario_state() = WST_SAND_TURNING;
	reset_state_counters();
	flip_dir();
	animate(TURNING_LOOK, Animation(ADDR_Frameset_14cbe, ADDR_Frameset_14cc5));
}

void InSand::update_turning()
{
	if (pressed(PAD_A)) {
		enter_jumping();
		return;
	}
	anim(OAM1);
	if (!anim_ended())
		return;
	if (held(PAD_RIGHT | PAD_LEFT))
		enter_walking();
	else
		enter_standing();
}

} // namespace wl3::level::wario
