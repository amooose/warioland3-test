// What transforms Wario, and what a transformed Wario sets off.
//
// A lasting transformation keeps others away (is_lasting).
#include "../wario/ball_of_string.hpp"
#include "../wario/electric.hpp"
#include "../wario/fat.hpp"
#include "../wario/flat.hpp"
#include "../wario/hurt.hpp"
#include "../wario/on_fire.hpp"
#include "../wario/on_rail.hpp"
#include "../wario/owl.hpp"
#include "interactions.hpp"
#include "transitions.hpp"

namespace wl3::level {

// If he resists it, the object is just an enemy to him
bool Interactions::can_become(uint8_t transformation)
{
	if (mem_.invincible_counter())
		return false;
	if (resists(transformation)) {
		touch_enemy();
		return false;
	}
	return true;
}

void Interactions::transform(uint8_t transformation, uint8_t touch, uint8_t spike_reaction)
{
	mem_.transformation() = transformation;
	touch_states(touch, spike_reaction);
}

// A sting ends it
void Interactions::transform_vulnerable(uint8_t transformation)
{
	transform(transformation, TOUCH_BUMP, 0x01);
	mem_.sting_touch_state() = TOUCH_VULNERABLE;
}

// -- Fire and electricity ---------------------------------------------------

void Interactions::set_on_fire()
{
	set_action(OBJACTION_06);
	if (mem_.invincible_counter())
		return;
	if (is_lasting()) {
		touch_enemy();
		return;
	}
	transform(TRANSFORMATION_HOT_WARIO, TOUCH_BUMP, 0x02);
	mem_.transformation_progress() = 1;
	mem_.transformation_duration() = HOT_WARIO_DURATION;
	home::update_level_music(gb_);
	wario::OnFire(gb_).catch_fire();
}

void Interactions::touch_fire_bot()
{
	if (from_above_or_below())
		step_on();
	else if (at_front())
		set_on_fire();
	else
		touch_enemy();
}

void Interactions::light_torch()
{
	if (mem_.transformation() == TRANSFORMATION_HOT_WARIO)
		set_action(OBJACTION_0E);
}

void Interactions::electrify()
{
	add_side();
	set_action(OBJACTION_06);
	if (mem_.invincible_counter() || resists(TRANSFORMATION_ELECTRIC))
		return;
	mem_.direction() = from(INTERACTION_RIGHT) ? DIRECTION_LEFT : DIRECTION_RIGHT;
	transform(TRANSFORMATION_ELECTRIC, TOUCH_VANISH, 0x01);
	wario::Electric(gb_).enter_start();
}

// Water puts any of them out
void Interactions::wash_off()
{
	set_action(OBJACTION_06);
	if (mem_.transformation())
		home::recover_from_transformation(gb_);
	else
		keep_looking();
}

// -- Eaten and drunk --------------------------------------------------------

void Interactions::make_fat()
{
	const bool crouching = mem_.is_crouching();
	if (mem_.invincible_counter() && !crouching)
		return;
	if (crouching || resists(TRANSFORMATION_FAT_WARIO)) {
		set_action(OBJACTION_0D);
		return;
	}
	set_action(OBJACTION_07);
	transform(TRANSFORMATION_FAT_WARIO, TOUCH_BUMP, 0x02);
	mem_.transformation_duration() = FAT_WARIO_DURATION;
	wario::Fat(gb_).enter_eating();
}

void Interactions::make_invisible()
{
	set_action(OBJACTION_07);
	if (!mem_.invincible_counter() && !resists(TRANSFORMATION_INVISIBLE_WARIO))
		go(TURN_INVISIBLE);
}

// -- Undead -----------------------------------------------------------------

void Interactions::make_zombie()
{
	if (!mem_.invincible_counter() && mem_.transformation() == TRANSFORMATION_ZOMBIE_WARIO) {
		vanish_object();
		return;
	}
	if (mem_.invincible_counter() || is_lasting()) {
		set_action(OBJACTION_0D);
		return;
	}
	set_action(OBJACTION_06);
	play_sfx(SFX_028);
	transform(TRANSFORMATION_ZOMBIE_WARIO, TOUCH_VANISH, 0x02);
	go(BECOME_ZOMBIE);
}

void Interactions::make_vampire()
{
	if (mem_.invincible_counter() || is_lasting())
		return;
	set_action(OBJACTION_06);
	mem_.transformation() = TRANSFORMATION_VAMPIRE_WARIO;
	look_at_ankles(); // light would end it at once
	if (mem_.transformation() == TRANSFORMATION_VAMPIRE_WARIO)
		go(BECOME_VAMPIRE);
}

// -- Bubbles, ice and snow --------------------------------------------------

void Interactions::put_in_bubble()
{
	if (mem_.invincible_counter() || is_lasting())
		return;
	set_action(OBJACTION_07);
	transform(TRANSFORMATION_BUBBLE, TOUCH_BUMP, 0x01);
	go(ENTER_BUBBLE);
}

void Interactions::freeze()
{
	if (mem_.invincible_counter() || is_lasting() || !room_to_stand())
		return;
	set_action(OBJACTION_07);
	play_sfx(SFX_028);
	transform(TRANSFORMATION_ICE_SKATIN, TOUCH_ATTACK, 0x02);
	go(START_SKATING);
}

void Interactions::make_snowman()
{
	if (mem_.invincible_counter() || is_lasting()) {
		set_action(OBJACTION_0D);
		return;
	}
	set_action(OBJACTION_07);
	transform(TRANSFORMATION_SNOWMAN_WARIO, TOUCH_ATTACK, 0x02);
	mem_.transformation_progress() = 0;
	go(BECOME_SNOWMAN);
}

// -- String -----------------------------------------------------------------

void Interactions::wrap_in_string()
{
	if (!room_to_stand()) {
		touch_enemy();
		return;
	}
	set_action(OBJACTION_06);
	if (mem_.invincible_counter())
		return;
	if (is_lasting()) {
		touch_side();
		return;
	}
	face_away();
	transform(TRANSFORMATION_BALL_O_STRING_WARIO, TOUCH_ATTACK, 0x01);
	mem_.transformation_progress() = 0;
	wario::BallOfString(gb_).enter_wrapping();
}

void Interactions::touch_silky()
{
	if (from_above_or_below())
		step_on();
	else if (at_front())
		wrap_in_string();
	else
		touch_enemy();
}

void Interactions::touch_silk()
{
	if (from_above())
		step_on();
	else
		wrap_in_string();
}

// -- Stung out of shape -----------------------------------------------------

void Interactions::blow_up()
{
	if (!can_become(TRANSFORMATION_PUFFY_WARIO))
		return;
	if (mem_.transformation() == TRANSFORMATION_OWL_WARIO)
		home::release_owl(gb_);
	set_action(OBJACTION_06);
	go(PUFF_UP);
}

void Interactions::touch_pneumo()
{
	if (from_below())
		blow_up();
	else
		touch_enemy();
}

void Interactions::make_bouncy()
{
	if (mem_.invincible_counter())
		return;
	set_action(OBJACTION_06);
	if (!can_become(TRANSFORMATION_BOUNCY_WARIO))
		return;
	transform(TRANSFORMATION_BOUNCY_WARIO, TOUCH_BUMP, 0x01);
	mem_.transformation_duration() = BOUNCY_WARIO_DURATION;
	go(BECOME_BOUNCY);
}

void Interactions::touch_bouncy()
{
	if (from_above_or_below())
		step_on();
	else if (at_front())
		make_bouncy();
	else
		touch_enemy();
}

void Interactions::make_crazy()
{
	if (!can_become(TRANSFORMATION_CRAZY_WARIO))
		return;
	set_action(OBJACTION_06);
	transform(TRANSFORMATION_CRAZY_WARIO, TOUCH_ATTACK, 0x01);
	go(GO_CRAZY);
}

void Interactions::touch_orange_bird()
{
	if (from_above_or_below())
		step_on();
	else if (at_front())
		make_crazy();
	else
		touch_enemy();
}

// Everything but him goes dark
void Interactions::make_blind()
{
	if (!from_below()) {
		touch_enemy();
		return;
	}
	if (!can_become(TRANSFORMATION_BLIND))
		return;
	set_action(OBJACTION_06);
	transform_vulnerable(TRANSFORMATION_BLIND);
	go(GO_BLIND);

	const auto black_out = [this](uint16_t index, uint8_t first, int pals, uint16_t data) {
		mem_[index] = static_cast<uint8_t>(BGPI_AUTOINC | first * PAL_SIZE);
		for (int i = 0; i < pals * PAL_SIZE; i++)
			mem_[data] = 0;
	};
	black_out(rBGPI, 0, 8, rBGPD);
	black_out(rOBPI, 3, 4, rOBPD);
}

void Interactions::split()
{
	if (!can_become(TRANSFORMATION_SPLIT))
		return;
	set_action(OBJACTION_06);
	transform(TRANSFORMATION_SPLIT, TOUCH_PASS_THROUGH, 0x02);
	go(SPLIT_UP);
}

// -- Flat -------------------------------------------------------------------

void Interactions::flatten()
{
	set_action(OBJACTION_FLATTEN);
	go(SQUASH);
}

void Interactions::touch_omodon()
{
	if (!touch_top_or_sides() && !mem_.invincible_counter() && !is_lasting())
		flatten();
}

void Interactions::touch_richtertoffen()
{
	if (from_above()) {
		if (mem_.is_smash_attacking() == TRUE)
			smash();
		else
			step_on();
		return;
	}
	if (!from_below()) {
		attack_or_bump_off();
		return;
	}
	if (!can_become(TRANSFORMATION_FLAT_WARIO))
		return;
	// flat, he's wider
	mem_.collision_box_left() = static_cast<uint8_t>(-11);
	mem_.collision_box_right() = 11;
	if (mem_.ladder_interaction() != LADDER_UNDERNEATH && !side_collision(false) && !side_collision(true)) {
		flatten();
		return;
	}
	mem_.collision_box_left() = static_cast<uint8_t>(-9);
	mem_.collision_box_right() = 9;
	step_on();
}

// An omodonmeka picks him up; flat, he's stretched
void Interactions::hold_up()
{
	if (mem_.jump_vel_table()) {
		touch_enemy();
		return;
	}
	set_action(OBJACTION_0C);
	if (mem_.transformation() == TRANSFORMATION_FLAT_WARIO)
		wario::Flat(gb_).enter_stretching();
	else if (mem_.transformation())
		touch_enemy();
	else
		wario::Hurt(gb_).enter_picked_up();
}

// -- A ball, for the boss games ---------------------------------------------

void Interactions::shoot_ball()
{
	go(SHOOT_BALL);
	set_action(OBJACTION_13);
}

void Interactions::touch_shooter()
{
	if (mem_.transformation() == TRANSFORMATION_BALL) {
		shoot_ball();
	} else if (from_below()) {
		if (!can_become(TRANSFORMATION_BALL))
			return;
		set_action(OBJACTION_06);
		transform(TRANSFORMATION_BALL, TOUCH_PASS_THROUGH, 0x02);
		go(BECOME_BALL);
	} else if (from_above()) {
		step_on();
	} else {
		attack_or_bump_off_loudly();
	}
}

void Interactions::touch_tortoise()
{
	if (mem_.transformation() == TRANSFORMATION_BALL)
		shoot_ball();
	else
		bump_off();
}

// -- Carried off ------------------------------------------------------------

void Interactions::carry_by_magic()
{
	if (!can_become(TRANSFORMATION_MAGIC))
		return;
	set_action(OBJACTION_06);
	transform(TRANSFORMATION_MAGIC, TOUCH_PASS_THROUGH, 0x02);
	go(RISE_BY_MAGIC);
}

void Interactions::launch()
{
	if (!can_become(TRANSFORMATION_LAUNCHED))
		return;
	mem_.direction() = mem_.obj_direction();
	go(BE_LAUNCHED);
	set_action(OBJACTION_06);
}

void Interactions::hang_on_rail()
{
	if (resists(TRANSFORMATION_RAIL))
		return;
	set_action(OBJACTION_06);
	play_sfx(SFX_HANG_GRAB);
	transform_vulnerable(TRANSFORMATION_RAIL);
	wario::OnRail(gb_).enter();
}

void Interactions::hang_on_owl()
{
	if (!from_below()) {
		bump_off();
		return;
	}
	if (resists(TRANSFORMATION_OWL_WARIO))
		return;
	set_action(OBJACTION_07);
	play_sfx(SFX_HANG_GRAB);
	transform_vulnerable(TRANSFORMATION_OWL_WARIO);
	wario::WithOwl(gb_).enter_grabbing();
}

} // namespace wl3::level
