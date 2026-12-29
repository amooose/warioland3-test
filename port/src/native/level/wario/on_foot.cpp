#include "on_foot.hpp"

#include "attacking.hpp"
#include "crouching.hpp"
#include "in_air.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation STANDING{ADDR_Frameset_14252, ADDR_Frameset_1425f};
constexpr Animation WALKING{ADDR_Frameset_149b4, ADDR_Frameset_149c5};
constexpr Animation TURNING{ADDR_Frameset_14cbe, ADDR_Frameset_14cc5};

} // namespace

// -- Standing ---------------------------------------------------------------

void OnFoot::enter_standing()
{
	wario_.state() = WST_IDLING;
	zero(wario_.walk_vel_index(), wario_.frame_duration(), wario_.animation_frame(), wario_.is_smash_attacking(),
		wario_.is_crouching(), wario_.attack_counter(), wario_.grab_state());
	reset_jump();
	reset_state_counters();
	stand_collision_box();
	const bool low = up_collision();
	if (!still_in(WST_IDLING))
		return;
	if (low)
		Crouching(gb_).enter();
	else
		animate(IDLE_LOOK, STANDING);
}

void OnFoot::stand_or_walk()
{
	if (held(PAD_RIGHT | PAD_LEFT))
		start_walking();
	else
		enter_standing();
}

void OnFoot::update_standing()
{
	const bool on_ground = centre_collision();
	if (!still_in(WST_IDLING))
		return;
	if (!on_ground) {
		InAir(gb_).fall();
		return;
	}
	update_pos_y();

	if (held(PAD_DOWN)) {
		look_at_feet();
		if (!still_in(WST_IDLING))
			return;
		if (wario_.ladder_interaction() == LADDER_UNDERNEATH)
			go(CLIMB_LADDER);
		else
			Crouching(gb_).enter();
		return;
	}

	anim(OAM1);
	if (room_transition_check())
		return;
	if (held(PAD_UP)) {
		if (wario_.ladder_interaction()) {
			go(CLIMB_LADDER);
			return;
		}
		if (wario_.is_near_fence()) {
			go(CLIMB_FENCE);
			return;
		}
	}
	if (!still_in(WST_IDLING))
		return;
	handle_standing_input();
	if (!still_in(WST_IDLING) || wario_.is_on_steppable_object())
		return;
	if (inc_long_counter() >= NUM_SLEEPING_IDLE_CYCLES)
		go(FALL_ASLEEP);
}

void OnFoot::handle_standing_input()
{
	if (pressed(PAD_B))
		Attacking(gb_).enter();
	else if (pressed(PAD_A))
		InAir(gb_).jump();
	else if (!held(PAD_RIGHT | PAD_LEFT))
		return;
	else if (facing_right() == held(PAD_RIGHT))
		start_walking();
	else
		enter_turning();
}

// -- Walking ----------------------------------------------------------------

void OnFoot::start_walking()
{
	wario_.walk_vel_index() = 0;
	enter_walking();
}

void OnFoot::enter_walking()
{
	wario_.state() = WST_WALKING;
	if (held(PAD_RIGHT | PAD_LEFT))
		face(held(PAD_RIGHT));
	zero(sound_.sfx_loop_counter(), wario_.is_smash_attacking());
	reset_jump();
	reset_state_counters();
	animate_walking();
}

void OnFoot::animate_walking() { animate(WALKING_LOOK, WALKING); }

void OnFoot::update_walking()
{
	sfx_loop(36, SFX_WALK);
	if (anim_and_ended(OAM1))
		particle_at_wario(PARTICLE_DUST);
	handle_walking_input();
	if (!still_in(WST_WALKING) || room_transition_check() || !still_in(WST_WALKING))
		return;
	const bool on_ground = centre_collision();
	if (!still_in(WST_WALKING))
		return;
	if (on_ground)
		update_pos_y();
	else
		InAir(gb_).fall();
}

void OnFoot::handle_walking_input()
{
	// A still held from before counts if he hasn't jumped with it
	if (held(PAD_A) && !wario_.jumping_upwards()) {
		InAir(gb_).jump();
		return;
	}
	if (pressed(PAD_B)) {
		Attacking(gb_).enter();
		return;
	}
	if (pressed(PAD_A)) {
		InAir(gb_).jump();
		return;
	}
	if (held(PAD_DOWN)) {
		if (on_slippery_ground())
			go(SLIP_CROUCHED);
		else
			Crouching(gb_).enter();
		return;
	}
	if (!held(PAD_RIGHT | PAD_LEFT)) {
		if (on_slippery_ground())
			go(SLIP_STANDING);
		else
			enter_standing();
		return;
	}
	const bool right = held(PAD_RIGHT);
	if (facing_right() != right) {
		enter_turning();
		return;
	}
	face(right);
	if (front_collision())
		return;
	walk_with_velocity(right);
	cap_walk(0x10, 0x0c);
}

// -- Turning round ----------------------------------------------------------

void OnFoot::enter_turning()
{
	wario_.state() = WST_TURNING;
	wario_.attack_counter() = 0;
	reset_jump();
	reset_state_counters();
	flip_dir();
	animate(TURNING_LOOK, TURNING);
}

void OnFoot::update_turning()
{
	if (pressed(PAD_A))
		InAir(gb_).jump();
	else if (pressed(PAD_B))
		Attacking(gb_).enter();
	else if (anim_and_ended(OAM1))
		stand_or_walk();
}

} // namespace wl3::level::wario
