#include "current_object.hpp"

#include <cstdio>

namespace wl3::level {

namespace {

constexpr uint8_t OBJECT_FUNCTIONS_4_BANK = 0x13; // BANK("Object Functions 4"): the temple's

} // namespace

void CurrentObject::update(ObjectSlot slot, Mode mode)
{
	load(slot);
	if (mode == FLOOR_TRANSITION) {
		if (substate() & OBJSUBFLAG_UNINITIALISED)
			run_update_function(code_bank());
		home::update_object_frame(gb_);
	} else {
		react();
		run_update_function(mode == IN_TEMPLE ? OBJECT_FUNCTIONS_4_BANK : code_bank());
		home::update_object_animation(gb_);
	}
	unload_off_screen();
	place_on_screen(mode);
	store(slot);
}

void CurrentObject::place_on_screen(Mode mode)
{
	screen_y() = static_cast<uint8_t>(y() + OAM_Y_OFS - screen_.scy());
	screen_x() = static_cast<uint8_t>(x() + OAM_X_OFS - screen_.scx());
	if (mode == IN_TEMPLE) {
		screen_.scy() = static_cast<uint8_t>(battle_.scy_shake() + camera_.scy_shake());
		screen_.scx() = battle_.shown_scx();
	}
}

// Only where it is on this screen, for one the other player's game updates
void CurrentObject::place(ObjectSlot slot, Mode mode)
{
	load(slot);
	show_on_screen();
	place_on_screen(mode);
	slot.flags() = flags();
	slot.screen_y() = screen_y();
	slot.screen_x() = screen_x();
}

void CurrentObject::load(ObjectSlot slot)
{
	object_.current().copy_from(slot, 0, OBJ_STRUCT_LENGTH - 1);
}

// Not its place in the level map, nor where Wario touched it
void CurrentObject::store(ObjectSlot slot)
{
	slot.flags() = flags() & ~OBJFLAG_STEPPED;
	slot.copy_from(object_.current(), OBJ_Y_POS, OBJ_ACTION);
	slot.update_function() = object_.current().update_function();
}

// -- Its update function ----------------------------------------------------

uint8_t CurrentObject::code_bank() const
{
	return OBJECT_FUNCTIONS_1_BANK | object_.id() >> 4;
}

void CurrentObject::run_update_function(uint8_t bank)
{
	const uint16_t function = object_.current().update_function();
	// (home's code is there whatever the bank)
	if (const ObjectUpdate *update = ObjectUpdates::find(function < 0x4000 ? 0 : bank, function))
		update->run(gb_);
	else
		impossible(gb_);
}

// -- What Wario did to it ---------------------------------------------------

void CurrentObject::set_state(uint8_t new_state, uint8_t no_action_frames)
{
	no_actions_for(no_action_frames);
	state() = new_state;
}

// By the side of it he touched
void CurrentObject::set_state_by_side(uint8_t from_right, uint8_t from_left)
{
	set_state(object_.touched_side() & INTERACTION_RIGHT ? from_right : from_left, 15);
}

void CurrentObject::set_state_by_direction(uint8_t no_action_frames)
{
	const uint8_t side = object_.touched_side();
	set_state(side & INTERACTION_DOWN ? OBJSTATE_0E : side & INTERACTION_UP ? OBJSTATE_0D
		: side & INTERACTION_RIGHT ? OBJSTATE_0B : OBJSTATE_0C, no_action_frames);
}

void CurrentObject::start_wobble()
{
	let_go();
	set_state_by_side(OBJSTATE_WOBBLE_LEFT_START, OBJSTATE_WOBBLE_RIGHT_START);
}

// The interactions left an OBJACTION_* for it; or it counts down the frames
// it takes none for
void CurrentObject::react()
{
	uint8_t &action = object_.action();
	if (action & 1 << NO_ACTIONS_F) {
		action = action - 1;
		if (action == 1 << NO_ACTIONS_F)
			action = OBJACTION_NONE;
		return;
	}
	switch (action) {
	case OBJACTION_NONE: return;
	case OBJACTION_BUMP:
		if (interaction() & INTERACTION_MASK)
			set_state_by_side(OBJSTATE_BUMP_LEFT_START, OBJSTATE_BUMP_RIGHT_START);
		else
			start_wobble();
		return;
	case OBJACTION_ATTACK:
		let_go();
		flags() |= OBJFLAG_NO_COLLISION;
		set_state_by_side(OBJSTATE_ATTACKED_LEFT_START, OBJSTATE_ATTACKED_RIGHT_START);
		return;
	case OBJACTION_PICK_UP:
		let_go();
		set_state(wario_.direction() ? OBJSTATE_PICKED_UP_LEFT_START : OBJSTATE_PICKED_UP_RIGHT_START, 15);
		return;
	case OBJACTION_WOBBLE: start_wobble(); return;
	case OBJACTION_VANISH_TOUCH:
		let_go();
		flags() |= OBJFLAG_NO_COLLISION;
		set_state(OBJSTATE_VANISH_TOUCH, 15);
		return;
	case OBJACTION_06: set_state_by_direction(15); return;
	case OBJACTION_12: set_state_by_direction(7); return;
	case OBJACTION_07:
		action = OBJACTION_NONE;
		state() = OBJSTATE_18;
		return;
	case OBJACTION_VANISH_TREASURE: vanish(false); return;
	case OBJACTION_STEP_ON:
		action = OBJACTION_NONE;
		flags() |= OBJFLAG_STEPPED;
		return;
	case OBJACTION_0A: no_actions_for(15); return;
	case OBJACTION_FLATTEN:
	case OBJACTION_0C:
	case OBJACTION_0E:
	case OBJACTION_TELEPORT:
	case OBJACTION_11: set_state(OBJSTATE_ACTIVATE, 15); return;
	case OBJACTION_0D: set_state(OBJSTATE_19, 15); return;
	case OBJACTION_SMASH_ATTACK_WALKABLE: set_state(OBJSTATE_VANISH_TOUCH, 2); return;
	case OBJACTION_13: set_state(OBJSTATE_SPECIAL_3, 15); return;
	}
	impossible(gb_);
}

// -- On and off screen ------------------------------------------------------

namespace {

// Whether pos is from `before` pixels before the camera to `after` past its
// span. Around the ends of the level it's as the original's sums come out.
bool in_view(uint16_t pos, uint16_t camera, uint8_t span, uint8_t before, uint8_t after, bool wrap_in)
{
	uint32_t from_start = pos + before;
	if (from_start > 0xffff) {
		if (wrap_in)
			return true;
		from_start &= 0xffff;
	} else if (from_start <= camera) {
		return from_start == camera;
	}
	const uint8_t margins = static_cast<uint8_t>(before + after);
	return from_start < margins || from_start - margins < static_cast<uint16_t>(camera + span);
}

} // namespace

void CurrentObject::show_on_screen()
{
	const uint16_t at_y = y(), at_x = x();
	const uint16_t camera_y = camera_.scy(), camera_x = camera_.scx();
	const bool in_rows = in_view(at_y, camera_y, SCREEN_HEIGHT_PX, 24, 32, false);
	const bool held_up = (state() & ~1) == OBJSTATE_48; // above the screen he still has it
	if (in_rows && in_view(at_x, camera_x, SCREEN_WIDTH_PX, 24, 24, true))
		flags() |= OBJFLAG_ON_SCREEN;
	else if (in_rows || !held_up)
		flags() &= ~OBJFLAG_ON_SCREEN;
}

void CurrentObject::unload_off_screen()
{
	show_on_screen();
	const uint16_t at_y = y(), at_x = x();
	const uint16_t camera_y = camera_.scy(), camera_x = camera_.scx();
	const bool in_level = !(at_x & 0x8000) && !(at_y & 0x8000);
	if (in_level && in_view(at_y, camera_y, SCREEN_HEIGHT_PX, 92, 111, true)
		&& in_view(at_x, camera_x, SCREEN_WIDTH_PX, 111, 111, true))
		return;
	const uint8_t stays = substate() & (OBJSUBFLAG_UNK_4 | 0x0f);
	if (stays & OBJSUBFLAG_UNK_4)
		return;
	if (stays)
		despawn(); // it's back when the camera is
	else
		flags() = 0;
}

} // namespace wl3::level
