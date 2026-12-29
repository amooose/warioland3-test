#include "hurt.hpp"

#include "crouching.hpp"
#include "in_air.hpp"
#include "on_foot.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation BUMPING{ADDR_Frameset_15219, ADDR_Frameset_15216};
constexpr Animation BUMPING_OUT_OF_ROLL{ADDR_Frameset_15f7f, ADDR_Frameset_15f70};
constexpr Animation STUNG = BUMPING_OUT_OF_ROLL;
constexpr Animation BUMPING_ENEMY{ADDR_Frameset_14a71, ADDR_Frameset_14a6c};
constexpr Animation BUMPING_ENEMY_CROUCHED{ADDR_Frameset_14a3b, ADDR_Frameset_14a38};
constexpr Animation STUNNED{ADDR_Frameset_15f70, ADDR_Frameset_15f7f};
constexpr Animation SLIDING_DOWN_LADDER{ADDR_Frameset_15948};

// Where in the jump velocities a bump starts, and where the d-pad takes over
constexpr uint8_t BUMP_VEL_INDEX = 10;
constexpr uint8_t BUMP_CONTROL_VEL_INDEX = 28;

// wJumpVelTable counts a sting's bounces, from 1
constexpr uint8_t SECOND_BOUNCE = 2;
constexpr uint8_t THIRD_BOUNCE = 3;

// wInvincibleCounter: hurt below the first, then it runs, flickering, to
// the last, slower at first
constexpr uint8_t INVINCIBLE = 0x10;
constexpr uint8_t INVINCIBLE_FASTER = 0x16;
constexpr uint8_t INVINCIBLE_END = 0x28;

constexpr uint8_t SHAKE_STUN_FRAMES = 0x10; // left of the shake, or more

} // namespace

// -- Bumping ----------------------------------------------------------------

void Hurt::bump()
{
	play_sfx(SFX_BUMP);
	wario_.jump_vel_index() = wario_.jump_vel_table() ? FALLING_JUMP_VEL_INDEX : BUMP_VEL_INDEX;
	enter_bumping();
}

void Hurt::bump_up()
{
	play_sfx(SFX_BUMP);
	bump_up_silently();
}

void Hurt::bump_up_silently()
{
	wario_.jump_vel_index() = BUMP_VEL_INDEX;
	enter_bumping();
}

// He faces away from it until he lands
void Hurt::enter_bumping()
{
	wario_.state() = WST_BUMPING;
	flip_dir();
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	stand_collision_box();
	reset_state_counters();
	wario_.attack_counter() = 0;
	if (!wario_.is_rolling()) {
		animate(BUMPING);
		return;
	}
	wario_.is_rolling() = 0;
	animate(AIRBORNE_LOOK, BUMPING_OUT_OF_ROLL);
	if (low_ceiling())
		wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
}

void Hurt::move_in_bump()
{
	if (wario_.jump_vel_index() >= BUMP_CONTROL_VEL_INDEX && held(PAD_RIGHT | PAD_LEFT)) {
		// a pixel off the wall behind him, and he falls
		const bool right = held(PAD_RIGHT);
		face(right);
		if (!side_collision(!right))
			move_by_dir(-1);
		wario_.walk_vel_index() = 0;
		InAir(gb_).fall();
		return;
	}
	const bool right = wario_.direction() == DIRECTION_RIGHT;
	move_x(right ? 1 : -1);
	if (side_collision(right))
		move_x(right ? -1 : 1);
	jump_vel_move();
}

void Hurt::update_bumping()
{
	if (left_the_air() || !still_in(WST_BUMPING))
		return;
	move_in_bump();
	if (!still_in(WST_BUMPING))
		return;
	if (rising()) {
		if (hit_ceiling(WST_BUMPING))
			wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
		return;
	}
	if (!airborne_collision()) {
		down_floor_transition();
		return;
	}
	update_pos_y();
	flip_dir();
	if (still_in(WST_BUMPING))
		InAir(gb_).land_softly();
}

void Hurt::enter_bumping_enemy()
{
	play_sfx(SFX_BUMP);
	wario_.state() = WST_ENEMY_BUMPING;
	wario_.jump_vel_index() = 14;
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	zero(wario_.is_smash_attacking(), wario_.grab_state());
	reset_state_counters();
	animate(WALKING_LOOK, wario_.is_crouching() ? BUMPING_ENEMY_CROUCHED : BUMPING_ENEMY);
}

void Hurt::update_bumping_enemy()
{
	if (left_the_air() || !still_in(WST_ENEMY_BUMPING))
		return;
	anim(OAM1);
	move_in_bump();
	if (!still_in(WST_ENEMY_BUMPING))
		return;
	if (rising()) {
		if (up_collision())
			wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
		return;
	}
	if (!airborne_collision()) {
		down_floor_transition();
		return;
	}
	flip_dir();
	update_pos_y();
	InAir(gb_).land_softly();
}

// -- Stung ------------------------------------------------------------------

void Hurt::lose_transformation_to_sting()
{
	if (wario_.transformation() == TRANSFORMATION_OWL_WARIO)
		home::release_owl(gb_);
	home::clear_transformation_values(gb_);
	home::update_level_music(gb_);
	enter_stung();
}

// Knocked up into the air, but under a low ceiling along the ground
void Hurt::enter_stung()
{
	play_sfx(SFX_STING);
	wario_.invincible_counter() = 1;
	wario_.state() = WST_STUNG;
	zero(wario_.grab_state(), wario_.attack_counter(), wario_.is_rolling(), wario_.is_smash_attacking());
	reset_state_counters();
	wario_.jump_vel_index() = 6;
	stand_collision_box();
	bool low = false;
	if (wario_.is_crouching()) {
		back_up_pos();
		low = up_collision();
		restore_pos();
		if (!low)
			wario_.is_crouching() = FALSE;
	}
	set_collision_top(low ? CROUCHING_TOP : STANDING_TOP);
	wario_.jump_vel_table() = low ? JUMP_VEL_NONE : JUMP_VEL_KNOCK_BACK;
	animate(AIRBORNE_LOOK, STUNG);
}

void Hurt::update_stung()
{
	if (left_the_air())
		return;
	flash();
	anim(OAM1);
	if (front_collision())
		move_by_dir(-1);
	else
		move_by_dir(rising() ? 2 : 1);
	if (bounces_on())
		return;
	reset_state_counters();
	wario_.state() = WST_STUNG_RECOVERY;
}

// Three bounces, or the same time on the ground
bool Hurt::bounces_on()
{
	if (!wario_.jump_vel_table()) {
		const uint8_t frame = static_cast<uint8_t>(wario_.jump_vel_index() + 1);
		wario_.jump_vel_index() = frame;
		if (frame >= MAX_JUMP_VEL_INDEX)
			return false;
		if (!(centre_collision() & 0x0f))
			start_falling(JUMP_VEL_KNOCK_BACK);
		return true;
	}
	while (jump_vel_move()) { // under a ceiling, he falls at once
		if (!up_collision())
			return true;
		wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	}
	if (!landed())
		return true;
	const uint8_t bounce = static_cast<uint8_t>(wario_.jump_vel_table() + 1);
	wario_.jump_vel_table() = bounce;
	if (bounce != SECOND_BOUNCE && bounce != THIRD_BOUNCE)
		return false;
	wario_.jump_vel_index() = bounce == SECOND_BOUNCE ? 0x0a : 0x0e;
	return true;
}

void Hurt::flash()
{
	const uint8_t frame = game_.global_counter() & 7;
	if (frame == 0)
		set_pal(rom::WARIO_INVISIBLE_PAL);
	else if (frame == 3)
		set_pal(rom::WARIO_DEFAULT_PAL.addr);
}

void Hurt::update_recovering_from_sting()
{
	flash();
	anim(OAM1);
	if (inc_counter() < 0x14)
		return;
	flip_dir();
	wario_.invincible_counter() = INVINCIBLE;
	set_pal(rom::WARIO_DEFAULT_PAL.addr);
	const bool low = low_ceiling();
	if (!still_in(WST_STUNG_RECOVERY))
		return;
	if (!low && !held(PAD_DOWN)) {
		OnFoot(gb_).enter_standing();
		return;
	}
	set_collision_top(CROUCHING_TOP);
	Crouching(gb_).enter();
}

void Hurt::update_invincibility()
{
	const uint8_t counter = wario_.invincible_counter();
	if (!counter)
		return;
	if (counter < INVINCIBLE) {
		if (still_in(WST_STUNG) || still_in(WST_STUNG_RECOVERY))
			return;
		wario_.invincible_counter() = INVINCIBLE;
		if (wario_.pals_ptr() == rom::WARIO_INVISIBLE_PAL)
			set_pal(rom::WARIO_DEFAULT_PAL.addr);
		return;
	}
	if (game_.global_counter() & (counter < INVINCIBLE_FASTER ? 3 : 1))
		return;
	const uint8_t next = static_cast<uint8_t>(counter + 1);
	wario_.invincible_counter() = next;
	if (next < INVINCIBLE_END) {
		wario_.invisible_frame() = wario_.invisible_frame() ^ 1;
		return;
	}
	wario_.invincible_counter() = 0;
	wario_.invisible_frame() = FALSE;
	if (!held(PAD_RIGHT | PAD_LEFT | PAD_DOWN))
		up_collision(); // the block he may be in
}

// -- Picked up --------------------------------------------------------------

void Hurt::enter_picked_up()
{
	wario_.auto_move_state() = 1;
	wario_.state() = WST_PICKED_UP;
	stand_collision_box();
	zero(wario_.is_smash_attacking(), wario_.attack_counter(), wario_.is_crouching(), wario_.grab_state());
	reset_state_counters();
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	wario_.picked_up_wiggle_counter() = NUM_WIGGLES_TO_ESCAPE;
	animate(AIRBORNE_LOOK, STUNNED);
}

// He gets away by wiggling, a press at a time, without waiting too long
void Hurt::update_picked_up()
{
	if (!pressed(PAD_A | PAD_B | (facing_right() ? PAD_LEFT : PAD_RIGHT))) {
		anim(OAM1);
		const uint8_t left = static_cast<uint8_t>(wario_.picked_up_frame_counter() - 1);
		wario_.picked_up_frame_counter() = left;
		if (!left) {
			wario_.picked_up_frame_counter() = MAX_PICKEB_PAD_UPRAME_COUNTER;
			wario_.picked_up_wiggle_counter() = NUM_WIGGLES_TO_ESCAPE;
		}
		return;
	}
	wario_.picked_up_frame_counter() = MAX_PICKEB_PAD_UPRAME_COUNTER;
	face(!facing_right());
	animate(STUNNED);
	const uint8_t left = static_cast<uint8_t>(wario_.picked_up_wiggle_counter() - 1);
	wario_.picked_up_wiggle_counter() = left;
	if (left)
		return;
	wario_.auto_move_state() = 0;
	InAir(gb_).fall();
}

// -- The ground shaking -----------------------------------------------------

void Hurt::update_ground_shake()
{
	if (progress_.level_end_screen())
		return;
	if (!camera_.ground_shake_counter()) {
		wario_.is_wario_ground_shaking() = FALSE;
		return;
	}
	if (stunned_by_shake()) {
		if (still_in(WST_LADDER_CLIMBING) || still_in(WST_LADDER_IDLING) || still_in(WST_LADDER_SCRATCHING))
			enter_shaken_off_ladder();
		else
			enter_stunned();
		return;
	}
	const uint8_t left = static_cast<uint8_t>(camera_.ground_shake_counter() - 1);
	camera_.ground_shake_counter() = left;
	camera_.scy_shake() = left & 2;
}

// Someone else's, early on, while he's himself with his feet on the ground
bool Hurt::stunned_by_shake() const
{
	return camera_.ground_shake_counter() >= SHAKE_STUN_FRAMES && !still_in(WST_GROUND_SHAKE_STUNNED) &&
		!wario_.is_wario_ground_shaking() && !wario_.is_getting_off_ladder() && !wario_.jump_vel_table() &&
		!blocks_state_.water_interaction() && !wario_.transformation() && !room_.transition_param() &&
		!wario_.is_intangible() && !wario_.is_on_steppable_object();
}

void Hurt::enter_stunned()
{
	wario_.state() = WST_GROUND_SHAKE_STUNNED;
	zero(wario_.attack_counter(), wario_.is_rolling(), wario_.grab_state());
	reset_jump();
	reset_state_counters();
	if (wario_.is_crouching()) {
		crouch_collision_box();
	} else {
		stand_collision_box();
		wario_.jump_vel_index() = BUMP_VEL_INDEX;
		wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	}
	animate(AIRBORNE_LOOK, STUNNED);
}

void Hurt::enter_shaken_off_ladder()
{
	wario_.state() = WST_LADDER_SHAKE_SLIDING;
	play_sfx(SFX_SLIDE);
	zero(sound_.sfx_loop_counter(), wario_.is_getting_off_ladder());
	reset_state_counters();
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	animate(SLIDING_DOWN_LADDER);
}

void Hurt::update_stunned()
{
	anim(OAM1);
	if (!camera_.ground_shake_counter()) {
		if (low_ceiling())
			Crouching(gb_).enter();
		else if (centre_collision())
			OnFoot(gb_).enter_standing();
		else
			InAir(gb_).fall();
		return;
	}
	if (!wario_.jump_vel_table())
		return;
	home::apply_jump_velocity(gb_);
	coast();
	home::cap_walk_vel(gb_);
	if (rising()) {
		if (up_collision())
			wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
		return;
	}
	if (!centre_collision()) {
		down_floor_transition();
		return;
	}
	home::trigger_floor_transition(gb_);
	reset_jump();
}

} // namespace wl3::level::wario
