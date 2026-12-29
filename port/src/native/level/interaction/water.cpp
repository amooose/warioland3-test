// Objects in water: they sting him, knock him back, or push him under.
#include "../wario/hurt.hpp"
#include "../wario/swimming.hpp"
#include "interactions.hpp"
#include "transitions.hpp"

namespace wl3::level {

// Transformed: nothing happens to him, maybe to it
bool Interactions::untouchable_in_water()
{
	const uint8_t touch = wario_.sting_touch_state();
	if (touch == TOUCH_VANISH)
		set_action(OBJACTION_VANISH_TOUCH);
	return touch != TOUCH_NONE && touch != TOUCH_BUMP;
}

void Interactions::bump_in_water()
{
	if (untouchable_in_water() || !blocks_state_.water_interaction())
		return;
	set_action(OBJACTION_BUMP);
	if (!being_stung() && !wario_.transformation())
		go(SINK);
}

void Interactions::step_on_in_water()
{
	if (untouchable_in_water() || !blocks_state_.water_interaction())
		return;
	add_side();
	play_sfx(SFX_014);
	set_action(OBJACTION_WOBBLE);
	if (!wario_.transformation() && !from_above())
		go(SINK);
}

void Interactions::sting_in_water()
{
	if (wario_.invincible_counter() || !blocks_state_.water_interaction())
		return;
	if (wario_.sting_touch_state() == TOUCH_BUMP) {
		bump_in_water();
		return;
	}
	if (untouchable_in_water())
		return;
	set_action(OBJACTION_06);
	wario::Swimming(gb_).enter_stung();
}

void Interactions::sting_or_bump_in_water(bool stings)
{
	if (stings)
		sting_in_water();
	else
		bump_in_water();
}

void Interactions::touch_in_water()
{
	if (from_above_or_below())
		step_on_in_water();
	else
		bump_in_water();
}

void Interactions::touch_sting_in_water()
{
	if (from_above_or_below())
		step_on_in_water();
	else
		sting_or_bump_in_water(at_front());
}

void Interactions::touch_haridama()
{
	if (from_below())
		step_on_in_water();
	else
		sting_or_bump_in_water(from_above() || at_front());
}

void Interactions::touch_scowler()
{
	if (from_above())
		step_on_in_water();
	else if (from_below())
		teleport_in_water();
	else
		bump_in_water();
}

// Swallowed by its mouth
void Interactions::touch_pesce()
{
	if (!at_front()) {
		sting_in_water();
		return;
	}
	set_action(OBJACTION_11);
	go(BE_SWALLOWED);
}

void Interactions::touch_launcher_in_water()
{
	if (from_above_or_below())
		step_on_in_water();
	else if (at_front())
		launch();
	else
		bump_in_water();
}

// Stinging on top, and off its sides he goes far
void Interactions::knock_back_in_water()
{
	if (!blocks_state_.water_interaction())
		return;
	if (from_above()) {
		sting_in_water();
		return;
	}
	if (wario_.transformation())
		return;
	if (from_below()) {
		go(SINK);
		return;
	}
	add_side();
	face_away();
	go(KNOCK_SWIMMER_BACK);
}

void Interactions::knock_back_in_water_from_above()
{
	if (!from_above()) {
		knock_back_in_water();
		return;
	}
	interaction_.interaction_side() = interaction_.interaction_side() | INTERACTION_LEFT;
	wario_.direction() = DIRECTION_RIGHT;
	go(KNOCK_SWIMMER_BACK);
}

void Interactions::touch_turtle()
{
	if (from_above())
		stand_on();
	else if (wario_.transformation())
		return;
	else if (blocks_state_.water_interaction())
		go(SINK);
	else
		bump_off_unnoticed();
}

// -- Teleported, looking stung ----------------------------------------------

void Interactions::teleport_in_water()
{
	plan_teleport();
	wario::Swimming(gb_).enter_stung();
	teleport(WST_WATER_TELEPORTING);
}

void Interactions::teleport_on_land()
{
	plan_teleport();
	wario::Hurt(gb_).lose_transformation_to_sting();
	teleport(WST_TELEPORTING);
}

void Interactions::plan_teleport()
{
	room_.transition_param() =
		ROOMTRANSITION_TELEPORT | ROOMTRANSITIONF_DOOR | ROOMTRANSITIONF_RELOAD_OBJECTS | ROOMTRANSITIONF_DELAY;
}

void Interactions::teleport(uint8_t state)
{
	sound_.sfx().hi() = 0xff; // no sting to be heard
	sound_.sfx().lo() = 0;
	wario_.state() = state;
	set_action(OBJACTION_TELEPORT);
}

} // namespace wl3::level
