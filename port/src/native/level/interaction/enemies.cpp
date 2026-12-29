// Enemies: bumping into them, stepping on them, attacking, picking up, and
// being stung.
//
// Transformed, wTouchState (and wStingTouchState, for what stings) says
// what touching him does to them: TOUCH_*.
#include "../wario/holding.hpp"
#include "../wario/hurt.hpp"
#include "interactions.hpp"
#include "transitions.hpp"

namespace wl3::level {

namespace {

constexpr wario::Animation BUMPED_OFF{ADDR_Frameset_14a79, ADDR_Frameset_14a76};

} // namespace

// -- Touching ---------------------------------------------------------------

void Interactions::touch_enemy()
{
	if (wario_.is_rolling())
		attack();
	else if (from_above_or_below())
		step_on();
	else
		touch_side();
}

void Interactions::touch_side()
{
	switch (wario_.touch_state()) {
	case TOUCH_NONE:
	case TOUCH_BUMP: bump(); return;
	case TOUCH_VULNERABLE: bump_off(); return; // (never set: they'd call each other forever)
	case TOUCH_ATTACK: attack(); return;
	case TOUCH_VANISH: vanish_object(); return;
	}
	keep_looking(); // passing through it
}

// Both are pushed back
void Interactions::bump()
{
	if (wario_.attack_counter()) {
		attack();
		return;
	}
	set_action(OBJACTION_BUMP);
	if (being_stung())
		return;
	if (wario_.transformation() == TRANSFORMATION_FLAT_WARIO) {
		drop_flat();
	} else if (!wario_.transformation()) {
		face_away();
		wario::Hurt(gb_).enter_bumping_enemy();
	}
}

// Only he is
void Interactions::bump_off()
{
	if (wario_.touch_state()) {
		touch_side();
		return;
	}
	set_action(OBJACTION_06);
	if (being_stung())
		return;
	go(BUMP_UP);
	wario_.grab_state() = 0;
	interaction_.interaction_side() = side_of_object();
	face_away();
	animate(wario::WALKING_LOOK, BUMPED_OFF);
}

void Interactions::bump_off_loudly()
{
	bump_off();
	if (!wario_.touch_state())
		set_action(OBJACTION_0A);
}

void Interactions::bump_off_unnoticed()
{
	bump_off();
	set_action(OBJACTION_NONE);
}

void Interactions::vanish_object()
{
	set_action(OBJACTION_VANISH_TOUCH);
	if (wario_.transformation() == TRANSFORMATION_ZOMBIE_WARIO)
		go(KNOCK_ZOMBIE_BACK);
}

// -- Attacking --------------------------------------------------------------

// By his charge, a roll, or a transformation that does
void Interactions::attack()
{
	play_sfx(SFX_017);
	interaction_.interaction_side() = side_of_object();
	particle_near(PARTICLE_STARS, object_on_left() ? -8 : 8, -8);
	set_action(OBJACTION_ATTACK);
	if (wario_.transformation() == TRANSFORMATION_FAT_WARIO) {
		go(BUMP_FAT);
		return;
	}
	if (wario_.transformation() == TRANSFORMATION_SNOWMAN_WARIO) {
		if (!wario_.transformation_progress())
			go(BUMP_SNOWMAN);
		return;
	}
	if (wario_.transformation())
		return;
	if (wario_.is_rolling()) {
		if (is_heavy() && !has(GARLIC))
			go(BUMP_UP_SILENTLY);
	} else if (is_heavy()) {
		go(BUMP_UP_SILENTLY);
	} else {
		go(wario_.jump_vel_table() ? wario::FALL : wario::STAND);
	}
}

void Interactions::attack_or_bump_off()
{
	if (wario_.attack_counter())
		attack();
	else
		bump_off();
}

void Interactions::attack_or_bump_off_loudly()
{
	if (wario_.attack_counter())
		attack();
	else
		bump_off_loudly();
}

// -- Stepping on them -------------------------------------------------------

void Interactions::step_on()
{
	if (being_stung())
		return;
	if (wario_.is_smash_attacking() == TRUE) {
		if (wario_.transformation() == TRANSFORMATION_FAT_WARIO)
			vanish_object();
		else
			smash();
		return;
	}
	if (wario_.transformation()) {
		step_on_transformed();
		return;
	}
	wario_.attack_counter() = 0;
	if (wario_.is_rolling()) {
		attack();
		return;
	}
	add_side();
	if (from_below() || interaction_.screen_y_pos() < wario_.screen_y_pos())
		drop_from_below();
	else
		bounce_off_top();
	play_sfx(SFX_014);
	set_action(OBJACTION_WOBBLE);
}

void Interactions::step_on_transformed()
{
	const uint8_t transformation = wario_.transformation();
	if (transformation == TRANSFORMATION_HOT_WARIO && wario_.transformation_progress() >= 2) {
		vanish_object();
		return;
	}
	if (transformation == TRANSFORMATION_FAT_WARIO) {
		attack();
		return;
	}
	add_side();
	play_sfx(SFX_014);
	set_action(OBJACTION_WOBBLE);
	if (transformation == TRANSFORMATION_FLAT_WARIO)
		drop_flat();
	else if (transformation == TRANSFORMATION_BOUNCY_WARIO && wario_.touch_state() != TOUCH_PASS_THROUGH)
		go(BOUNCE);
}

void Interactions::drop_flat()
{
	if (!wario_.jump_vel_table())
		return;
	face_away();
	go(FALL_FLAT);
}

void Interactions::bounce_off_top()
{
	if (is_holding()) {
		go(wario::HOLD_JUMP);
	} else {
		wario_.grab_state() = 0;
		if (wario_.is_crouching()) {
			go(wario::CROUCH_JUMP);
		} else if (input_.down()) {
			go(wario::JUMP);
		} else {
			bump_off();
			return;
		}
	}
	bounce_high();
}

// A small jump, or a full one with the high jump boots and A held
void Interactions::bounce_high()
{
	wario_.do_full_jump() = TRUE;
	wario_.jump_vel_index() = held(PAD_A) && has(HIGH_JUMP_BOOTS) ? 0 : 10;
}

// Up into it, he falls again; on the ground he stays
void Interactions::drop_from_below()
{
	const bool in_air = wario_.jump_vel_table();
	if (wario_.is_crouching()) {
		if (in_air)
			go(wario::CROUCH_FALL);
	} else if (is_holding()) {
		if (in_air)
			go(wario::HOLD_FALL);
	} else {
		wario_.grab_state() = 0;
		go(in_air ? wario::FALL : wario::STAND);
	}
}

// Smash attacking it, he bounces off it
void Interactions::smash()
{
	if (wario_.transformation() && wario_.transformation() != TRANSFORMATION_INVISIBLE_WARIO) {
		vanish_object();
		return;
	}
	if (is_holding()) {
		go(wario::HOLD_JUMP);
	} else {
		wario_.grab_state() = 0;
		go(wario::JUMP);
	}
	bounce_high();
	set_action(OBJACTION_VANISH_TOUCH);
}

void Interactions::smash_or_bump_off()
{
	if (from_above() && wario_.is_smash_attacking())
		smash();
	else
		bump_off();
}

void Interactions::smash_or_bump_off_loudly()
{
	if (wario_.is_smash_attacking())
		smash();
	else
		bump_off_loudly();
}

// -- Picking them up --------------------------------------------------------

void Interactions::pick_up_or_step_on()
{
	if (!pick_up())
		step_on();
}

// The first grab glove picks up light ones, the second heavy ones. True if
// something else happened to it, or he can't be bothered with it now.
bool Interactions::pick_up()
{
	if (from_above())
		return false;
	switch (wario_.touch_state()) {
	case TOUCH_NONE: break;
	case TOUCH_ATTACK: attack(); return true;
	case TOUCH_VANISH: vanish_object(); return true;
	case TOUCH_PASS_THROUGH: keep_looking(); return true;
	default: return false;
	}
	const uint8_t state = wario_.state();
	if (state >= WST_DIVING && state <= WST_TRYING_SUBMERGE) {
		step_on_in_water();
		return true;
	}
	if (wario_.attack_counter() || wario_.is_rolling()) {
		attack();
		return true;
	}
	if (wario_.grab_state() || wario_.is_crouching() || !has(GRAB_GLOVE))
		return false;
	if (state == WST_LADDER_SCRATCHING || (state >= WST_LADDER_CLIMBING && state <= WST_LADDER_SLIDING))
		return false;
	interaction_.interaction_side() = side_of_object();
	if (facing_right() == object_on_left())
		return false;
	if (being_stung())
		return true;
	blocks_state_.pos_x() = wario_.x();
	blocks_state_.pos_y() = static_cast<uint16_t>(wario_.y() - 8);
	if (is_heavy() && !has(SUPER_GRAB_GLOVES))
		return false;
	wario_.grab_state() = GRAB_PICK_UP | (is_heavy() ? 1 << GRAB_HEAVY_F : 0);
	set_action(OBJACTION_PICK_UP);
	if (!wario_.jump_vel_table()) {
		wario::Holding(gb_).enter_picking_up();
		return true;
	}
	if (is_heavy())
		return false;
	go(wario::HOLD_FALL); // caught in the air
	return true;
}

// -- Stings -----------------------------------------------------------------

void Interactions::sting()
{
	if (wario_.invincible_counter()) {
		bump_off();
		return;
	}
	if (wario_.is_rolling() && (!is_heavy() || has(GARLIC))) {
		attack();
		return;
	}
	switch (wario_.sting_touch_state()) {
	case TOUCH_NONE:
	case TOUCH_VULNERABLE: break;
	case TOUCH_BUMP: touch_side(); return;
	case TOUCH_ATTACK: attack(); return;
	case TOUCH_VANISH: vanish_object(); return;
	default: keep_looking(); return;
	}
	add_side();
	wario_.direction() = from(INTERACTION_RIGHT) ? DIRECTION_LEFT : DIRECTION_RIGHT;
	set_action(OBJACTION_06);
	if (wario_.sting_touch_state() == TOUCH_VULNERABLE)
		wario::Hurt(gb_).lose_transformation_to_sting();
	else
		wario::Hurt(gb_).enter_stung();
}

void Interactions::touch_sting_front()
{
	if (from_above_or_below())
		step_on();
	else if (at_front())
		sting();
	else
		touch_enemy();
}

void Interactions::touch_sting_back()
{
	if (from_above_or_below())
		step_on();
	else if (at_back())
		sting();
	else
		touch_enemy();
}

void Interactions::touch_sting_top()
{
	if (from_above())
		sting();
	else if (from_below())
		step_on();
	else
		touch_enemy();
}

void Interactions::touch_sting_bottom()
{
	if (from_below())
		sting();
	else if (from_above())
		step_on();
	else
		touch_enemy();
}

void Interactions::touch_hard_front()
{
	if (from_above_or_below())
		step_on();
	else if (at_front())
		bump_off();
	else
		touch_enemy();
}

void Interactions::touch_boss_sting_front()
{
	if (!from_above_or_below() && at_front())
		sting();
	else
		bump_off_loudly();
}

void Interactions::touch_boss_sting_top()
{
	if (from_above())
		sting();
	else
		bump_off_loudly();
}

void Interactions::touch_boss_sting_bottom()
{
	if (from_above())
		smash_or_bump_off_loudly();
	else if (from_below())
		sting();
	else
		bump_off_loudly();
}

void Interactions::touch_boss_sting_front_or_smash()
{
	if (from_above())
		smash_or_bump_off_loudly();
	else if (!from_below() && at_front())
		sting();
	else
		bump_off_loudly();
}

// -- Particular enemies -----------------------------------------------------

void Interactions::touch_hebarii()
{
	if (from_above_or_below())
		bump_off_loudly();
	else
		attack_or_bump_off_loudly();
}

void Interactions::touch_wormwould()
{
	if (from_above_or_below())
		step_on();
	else if (wario_.attack_counter())
		attack();
	else
		bump_off_unnoticed();
}

void Interactions::touch_robo_mouse()
{
	if (from_above())
		smash_or_bump_off_loudly();
	else if (at_front())
		teleport_on_land();
	else
		bump_off_loudly();
}

void Interactions::grab_by_hand()
{
	if (wario_.invincible_counter() || wario_.transformation())
		return;
	play_sfx(SFX_FAT_WALK);
	go(DRAG_DOWN);
	set_action(OBJACTION_13);
}

void Interactions::grab_by_front()
{
	if (!at_front()) {
		bump_off_loudly();
		return;
	}
	play_sfx(SFX_FAT_WALK);
	go(DRAG_DOWN);
	set_action(OBJACTION_13);
}

void Interactions::block_front()
{
	if (!at_front()) {
		bump_off_unnoticed();
		return;
	}
	wario_.direction() = interaction_.direction() ^ 1; // facing it
	push_out();
}

} // namespace wl3::level
