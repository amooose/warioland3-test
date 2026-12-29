#include "crouching.hpp"

#include "attacking.hpp"
#include "in_air.hpp"
#include "on_foot.hpp"
#include "rolling.hpp"
#include "swimming.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation CROUCHED{ADDR_Frameset_14a38, ADDR_Frameset_14a3b};
constexpr Animation WALKING{ADDR_Frameset_14a26, ADDR_Frameset_14a2f};

// How long the slide out of an attack lasts at each speed, in frames from
// the start
struct Slide {
	uint8_t fast;     // 2 pixels a frame until here
	uint8_t slow;     // then 1
	uint8_t crawling; // then 1 every other frame
};
constexpr Slide SLIDE{0x14, 0x24, 0x28};
constexpr Slide SLIDE_WITH_GARLIC{0x1e, 0x36, 0x3c};

} // namespace

// -- Still ------------------------------------------------------------------

void Crouching::enter()
{
	if (wario_.slope_interaction()) {
		Rolling(gb_).enter_sliding();
		return;
	}
	wario_.state() = WST_CROUCHING;
	wario_.is_crouching() = TRUE;
	zero(wario_.grab_state(), wario_.attack_counter(), wario_.walk_vel_index());
	reset_state_counters();
	reset_jump();
	crouch_collision_box();
	if (held(PAD_RIGHT | PAD_LEFT))
		enter_walking();
	else
		animate_crouched(CROUCHED);
}

// (facing right is exactly DIRECTION_RIGHT here, elsewhere anything but left)
void Crouching::animate_crouched(Animation animation)
{
	animate(WALKING_LOOK, Animation{wario_.direction() == DIRECTION_RIGHT ? animation.right : animation.left});
}

void Crouching::update()
{
	look_at_ankles();
	if (!still_in(WST_CROUCHING))
		return;
	if (blocks_state_.water_interaction()) {
		Swimming(gb_).fall_in();
		return;
	}
	handle_input();
	if (still_in(WST_CROUCHING) && !centre_collision())
		fall();
}

void Crouching::handle_input()
{
	if (leaves_crouch() || stands_up(WST_CROUCHING))
		return;
	set_collision_top(CROUCHING_TOP);
	if (!held(PAD_RIGHT | PAD_LEFT))
		return;
	face(held(PAD_RIGHT));
	enter_walking();
}

// -- Walking ----------------------------------------------------------------

void Crouching::enter_walking()
{
	wario_.state() = WST_CROUCH_WALKING;
	wario_.is_crouching() = TRUE;
	zero(sound_.sfx_loop_counter(), wario_.attack_counter(), wario_.grab_state());
	reset_state_counters();
	crouch_collision_box();
	animate_crouched(WALKING);
}

void Crouching::update_walking()
{
	sfx_loop(21, SFX_CROUCH_WALK);
	anim(OAM1);
	if (room_transition_check() || !still_in(WST_CROUCH_WALKING))
		return;
	if (blocks_state_.water_interaction()) {
		Swimming(gb_).fall_in();
		return;
	}
	handle_walking_input();
	if (!still_in(WST_CROUCH_WALKING))
		return;
	if (!centre_collision()) {
		fall();
		return;
	}
	update_pos_y();
	if (wario_.slope_interaction())
		Rolling(gb_).enter_sliding();
}

void Crouching::handle_walking_input()
{
	if (leaves_crouch() || stands_up(WST_CROUCH_WALKING))
		return;
	set_collision_top(CROUCHING_TOP);
	if (!held(PAD_RIGHT | PAD_LEFT)) {
		enter();
		return;
	}
	const bool right = held(PAD_RIGHT);
	if (facing_right() != right) {
		face(right);
		reset_anim();
		change_animation(WALKING);
	}
	if (against_wall())
		return;
	walk_with_velocity(right);
	cap_walk(0x04, 0x00);
}

// -- Out of the crouch ------------------------------------------------------

bool Crouching::leaves_crouch()
{
	if (pressed(PAD_A))
		jump_if_room();
	else if (pressed(PAD_B))
		attack_if_room();
	else
		return false;
	return true;
}

void Crouching::jump_if_room()
{
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	const bool low = low_ceiling();
	if (!still_in(WST_CROUCHING) && !still_in(WST_CROUCH_WALKING))
		return;
	if (!low) {
		jump();
		return;
	}
	wario_.jump_vel_table() = 0;
	set_collision_top(CROUCHING_TOP);
}

void Crouching::attack_if_room()
{
	if (low_ceiling())
		set_collision_top(CROUCHING_TOP);
	else
		Attacking(gb_).enter();
}

// With down let go: true once he has, or left `state`
bool Crouching::stands_up(uint8_t state)
{
	if (held(PAD_DOWN))
		return false;
	const bool low = low_ceiling();
	if (!still_in(state))
		return true;
	if (low)
		return false;
	OnFoot(gb_).enter_standing();
	return true;
}

// -- In the air -------------------------------------------------------------

void Crouching::jump()
{
	play_sfx(SFX_JUMP);
	wario_.jump_vel_index() = 0;
	enter_airborne();
}

void Crouching::fall()
{
	wario_.walk_vel_index() = 0;
	wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	enter_airborne();
}

void Crouching::enter_airborne()
{
	wario_.state() = WST_CROUCH_AIRBORNE;
	zero(wario_.grab_state(), wario_.attack_counter());
	reset_state_counters();
	wario_.jump_vel_table() = JUMP_VEL_NORMAL;
	crouch_collision_box();
	animate(WALKING_LOOK, CROUCHED);
	rise_off_object();
}

void Crouching::update_airborne()
{
	if (left_the_air() || !still_in(WST_CROUCH_AIRBORNE))
		return;
	if (!held(PAD_DOWN)) {
		const bool low = low_ceiling();
		if (!still_in(WST_CROUCH_AIRBORNE))
			return;
		if (!low) {
			InAir(gb_).stand_up();
			return;
		}
	}
	set_collision_top(CROUCHING_TOP);
	steer_jump();
	if (!still_in(WST_CROUCH_AIRBORNE))
		return;
	if (wario_.is_turning())
		animate(CROUCHED);
	if (rising()) {
		if (hit_ceiling(WST_CROUCH_AIRBORNE))
			wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
		return;
	}
	if (!airborne_collision()) {
		if (still_in(WST_CROUCH_AIRBORNE))
			down_floor_transition();
		return;
	}
	update_pos_y();
	if (!still_in(WST_CROUCH_AIRBORNE))
		return;
	InAir(gb_).land_softly();
	if (held(PAD_DOWN))
		enter();
}

// -- Sliding out of an attack -----------------------------------------------

void Crouching::enter_sliding()
{
	play_sfx(SFX_SLIDE);
	wario_.state() = WST_CROUCH_SLIDING;
	wario_.is_crouching() = TRUE;
	zero(sound_.sfx_loop_counter(), wario_.attack_counter());
	reset_state_counters();
	crouch_collision_box();
	animate_crouched(CROUCHED);
}

void Crouching::update_sliding()
{
	if (room_transition_check() || !still_in(WST_CROUCH_SLIDING))
		return;
	if (pressed(PAD_A)) {
		const bool low = low_ceiling();
		if (!still_in(WST_CROUCH_SLIDING))
			return;
		set_collision_top(CROUCHING_TOP);
		if (!low)
			jump();
		return;
	}
	const bool on_ground = centre_collision();
	if (!still_in(WST_CROUCH_SLIDING))
		return;
	if (!on_ground) {
		fall();
		return;
	}
	if (wario_.slope_interaction()) {
		update_pos_y();
		Rolling(gb_).enter_sliding();
		return;
	}
	const bool blocked = front_collision();
	if (!still_in(WST_CROUCH_SLIDING))
		return;
	if (blocked) {
		end_slide();
		return;
	}

	const Slide &slide = has(GARLIC) ? SLIDE_WITH_GARLIC : SLIDE;
	const uint8_t frame = inc_counter();
	if (frame < slide.fast)
		move_by_dir(2);
	else if (frame < slide.slow)
		move_by_dir(1);
	else if (frame < slide.crawling) {
		if (game_.global_counter() & 1)
			move_by_dir(1);
	} else if (frame == slide.crawling)
		end_slide();
}

void Crouching::end_slide()
{
	if (stands_up(WST_CROUCH_SLIDING))
		return;
	set_collision_top(CROUCHING_TOP);
	enter();
}

} // namespace wl3::level::wario
