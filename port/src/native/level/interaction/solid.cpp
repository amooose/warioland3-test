// Things he can stand on, and that stand in his way.
#include "interactions.hpp"
#include "transitions.hpp"

namespace wl3::level {

// -- On top -----------------------------------------------------------------

void Interactions::stand_on()
{
	if (wario_.state() == WST_ATTACKING_AIRBORNE)
		wario_.attack_counter() = 0;
	if (blocks_state_.water_interaction() || wario_.state() == WST_DIVING)
		return;
	wario_.is_on_steppable_object() = TRUE;
	const uint8_t depth = depth_above();
	if (depth)
		move_y(-(depth >= 3 ? 2 : depth));
	set_action(OBJACTION_STEP_ON);
	if (!wario_.jump_vel_table() || wario_.attack_counter() || wario_.is_rolling()) {
		keep_looking();
		return;
	}
	// landing on it
	home::trigger_floor_transition(gb_, false);
	if (being_stung()) {
		keep_looking();
		return;
	}
	if (wario_.transformation())
		return;
	if (wario_.grab_state()) {
		go(wario::HOLD_IDLE);
	} else {
		blocks_state_.water_interaction() = 0;
		go(wario_.is_crouching() ? wario::CROUCH_OR_SLIDE : wario::STAND);
	}
	keep_looking();
}

void Interactions::stand_on_or_smash()
{
	if (wario_.is_smash_attacking() != TRUE) {
		stand_on();
		return;
	}
	smash();
	set_action(OBJACTION_SMASH_ATTACK_WALKABLE);
}

// -- From the side ----------------------------------------------------------

// Out of it, back the way he came, unless a wall is there
void Interactions::push_out()
{
	for (bool left = object_on_left();; left = !left) {
		if (facing_right() == left) {
			keep_looking();
			return;
		}
		interaction_.interaction_side() = left ? INTERACTION_LEFT : INTERACTION_RIGHT;
		if (side_collision(left))
			break;
		const uint8_t depth = left ? depth_on_left() : depth_on_right();
		if (depth != 0xff) {
			move_x(left ? depth : -depth);
			break;
		}
	}
	run_into();
}

void Interactions::run_into()
{
	switch (wario_.transformation()) {
	case TRANSFORMATION_BALL_O_STRING_WARIO:
		if (wario_.transformation_progress() == 1)
			go(BUMP_BALL_OF_STRING);
		return;
	case TRANSFORMATION_HOT_WARIO:
		if (wario_.transformation_progress() == 1)
			go(BUMP_BURNING);
		return;
	case TRANSFORMATION_ICE_SKATIN:
		if (wario_.state() != WST_ICE_SKATIN_CRASH)
			go(BUMP_SKATER);
		return;
	}
	wario_.walk_vel_index() = 0;
	if (wario_.is_rolling() || wario_.attack_counter())
		go(BUMP_UP);
	else
		keep_looking();
}

// -- From below -------------------------------------------------------------

// It pushes him down, as far as the ground
void Interactions::push_down()
{
	if (wario_.state() == WST_FLAT_SQUISHED) {
		go(LIFT_FLAT);
		return;
	}
	const uint8_t depth = depth_below();
	move_y(depth >= 16 ? 12 : depth);
	look_at_ankles();
	if (blocks_state_.water_interaction()) {
		go(wario::DIVE);
		return;
	}
	const bool on_ground = centre_collision();
	if (on_ground)
		update_pos_y();
	if (being_stung())
		return;
	if (wario_.transformation() == TRANSFORMATION_FLAT_WARIO) {
		if (!on_ground)
			go(FALL_FLAT);
		else if (wario_.state() != WST_FLAT_SQUISHED)
			go(STAND_FLAT);
		return;
	}
	if (wario_.transformation())
		return;
	if (!on_ground && wario_.is_crouching()) {
		go(wario::CROUCH_FALL);
		return;
	}
	wario_.grab_state() = 0;
	go(on_ground ? wario::STAND : wario::FALL);
}

// -- What does which --------------------------------------------------------

// False from below
bool Interactions::touch_top_or_sides()
{
	if (from_above())
		stand_on();
	else if (from_below())
		return false;
	else if (wario_.attack_counter())
		go(BUMP_UP);
	else
		push_out();
	return true;
}

void Interactions::touch_solid()
{
	if (!touch_top_or_sides())
		push_down();
}

void Interactions::touch_solid_or_step_on()
{
	if (!touch_top_or_sides())
		step_on();
}

void Interactions::touch_walkable()
{
	if (from_above())
		stand_on_or_smash();
	else
		attack_or_bump_off();
}

void Interactions::touch_stove()
{
	if (from_above()) {
		stand_on_or_smash();
	} else if (from_below()) {
		push_down();
	} else {
		if (wario_.attack_counter())
			set_action(OBJACTION_ATTACK);
		push_out();
	}
}

void Interactions::stand_on_or_pick_up()
{
	if (from_above())
		stand_on_or_smash();
	else
		pick_up_or_step_on();
}

void Interactions::touch_froggy()
{
	if (from_above())
		stand_on();
	else if (from_below())
		push_down();
	else
		touch_froggy_side();
}

void Interactions::touch_froggy_side()
{
	switch (wario_.touch_state()) {
	case TOUCH_NONE:
		bump_off();
		set_action(OBJACTION_12);
		return;
	case TOUCH_ATTACK: attack(); return;
	case TOUCH_VANISH: vanish_object(); return;
	}
	push_out();
}

// It rolls him along
void Interactions::hit_by_rock()
{
	set_action(OBJACTION_06);
	if (wario_.is_rolling())
		return;
	wario_.direction() = interaction_.direction();
	go(wario::FALL_ROLLING);
}

void Interactions::touch_tadpole()
{
	if (from_above_or_below())
		step_on();
	else if (at_front())
		hit_by_rock();
	else
		bump_off_loudly();
}

} // namespace wl3::level
