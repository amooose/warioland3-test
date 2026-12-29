// Objects Wario holds and throws. While he does, wGrabState says how far he
// is: GRAB_*.
#include "shared_states.hpp"
#include "../../data/level/object_engine/throwing.hpp"

namespace wl3::level {

// -- Picked up and held -----------------------------------------------------

// Over his head, to the side he faces
void SharedStates::hold_above_wario(Side facing)
{
	const uint8_t up = static_cast<uint8_t>(30 - wario_.is_smash_attacking() * 4);
	y() = static_cast<uint16_t>(wario_.y() - up);
	x() = static_cast<uint16_t>(wario_.x() + (facing == RIGHT ? 7 : -7));
}

// Knocked out of his hands
void SharedStates::drop_held(Side facing)
{
	wario_.grab_state() = 0;
	play_sfx(SFX_01A);
	var2() = 2;
	no_actions_for(31);
	state() = by_side(other(facing), OBJSTATE_14, OBJSTATE_15);
}

// Lifted over his head, in steps from the table at wCurObjVar2 / 3
void SharedStates::picked_up(Side facing)
{
	const uint8_t holding = by_side(facing, OBJSTATE_18, OBJSTATE_19);
	no_actions();
	const uint8_t grab = wario_.grab_state() & GRAB_STATE_MASK;
	if (grab == GRAB_IDLE) {
		hold_above_wario(facing);
		look_at(y(), x());
		wario_.touched_floor() = FALSE;
		if (landing_floor() && !wario_.touched_floor()) { // no room up there
			y() = static_cast<uint16_t>(y() + 16);
			drop_held(facing);
		} else {
			state() = holding;
		}
		return;
	}
	if (grab != GRAB_PICK_UP) {
		state() = OBJSTATE_12;
		return;
	}

	var1() = var1() - 1;
	if (var1())
		return;
	uint16_t at = static_cast<uint16_t>(var3() << 8 | var2());
	Step step;
	step.frames = table_byte(at++);
	if (!step.frames) { // the last one goes on
		at = static_cast<uint16_t>((at & 0xff00) | static_cast<uint8_t>(at - 4));
		step.frames = table_byte(at++);
	}
	step.dy = table_byte(at++);
	step.dx = table_byte(at++);
	var1() = step.frames;
	var2() = static_cast<uint8_t>(at);
	var3() = static_cast<uint8_t>(at >> 8);

	const uint16_t to_y = static_cast<uint16_t>(wario_.y() + static_cast<int8_t>(step.dy));
	const uint16_t to_x = static_cast<uint16_t>(wario_.x() + static_cast<int8_t>(step.dx));
	hold_at(to_y, to_x);
	look_at(static_cast<uint16_t>(to_y - 4), edge(facing, to_x));
	bool blocked = wall();
	if (!blocked) {
		look_at(static_cast<uint16_t>(to_y - static_cast<uint8_t>(-object_.coll_box_top())), to_x);
		blocked = ceiling() & 0x0f;
	}
	if (!blocked) {
		y() = to_y;
		x() = to_x;
	} else if (is_heavy()) {
		drop_held(facing);
	} else {
		wario_.grab_state() = GRAB_UNK_02;
		state() = holding;
	}
}

// Where it's to be held, if nothing is in the way
void SharedStates::hold_at(uint16_t at_y, uint16_t at_x)
{
	wario_.picked_up_obj_pos() = at_y;
	wario_.picked_up_obj_x() = at_x;
}

void SharedStates::held(Side facing)
{
	no_actions();
	switch (wario_.grab_state() & GRAB_STATE_MASK) {
	case GRAB_IDLE: break;
	case GRAB_CHARGE_THROW: state() = by_side(facing, OBJSTATE_4A, OBJSTATE_4B); return;
	case GRAB_THROW: throw_it(facing); return;
	default: // he let go of it
		let_go();
		if (wario_.is_crouching()) {
			var2() = 1;
			state() = by_side(facing, OBJSTATE_14, OBJSTATE_15);
		} else {
			state() = OBJSTATE_12;
		}
		return;
	}

	hold_above_wario(facing);
	look_at(top(), x());
	// (which bits count differs by side in the original too)
	bool blocked = ceiling() & (facing == RIGHT ? 0x0f : 0xff);
	if (!blocked) {
		look_at(y() - 8, edge(facing));
		blocked = hpos_block_unk4() & (facing == RIGHT ? 0xff : 0x0f);
	}
	if (blocked) {
		drop_held(facing);
		let_go();
	}
}

void SharedStates::held_for_throw(Side facing)
{
	no_actions();
	switch (wario_.grab_state() & GRAB_STATE_MASK) {
	case GRAB_CHARGE_THROW:
	case GRAB_THROW_FULLY_CHARGED: hold_above_wario(facing); return;
	case GRAB_THROW: throw_it(facing); return;
	case GRAB_HOLD_FULL_CHARGE: { // behind him, if there's room
		const uint16_t to_y = static_cast<uint16_t>(wario_.y() - 30);
		const uint16_t to_x = static_cast<uint16_t>(wario_.x() + (facing == RIGHT ? -5 : 5));
		hold_at(to_y, to_x);
		look_at(static_cast<uint16_t>(to_y - 4), to_x);
		if (!wall()) {
			y() = to_y;
			x() = to_x;
			return;
		}
		wario_.grab_state() = 0;
		play_sfx(SFX_01A);
		break;
	}
	}
	let_go();
	state() = OBJSTATE_12;
}

// -- Thrown -----------------------------------------------------------------

void SharedStates::throw_it(Side side)
{
	play_sfx(SFX_THROW);
	interaction() = (interaction() & HEAVY_OBJ) | OBJ_INTERACTION_00;
	state_duration() = 0;
	const bool fully = wario_.grab_state() & 1 << GRAB_FULL_CHARGE_F;
	if (input_.down() & PAD_UP)
		var2() = 1; // steeply up
	else
		var2() = fully ? 4 : is_heavy() ? 2 : 3;
	var3() = 0;
	state() = fully ? by_side(side, OBJSTATE_FULL_THROW_LEFT_START, OBJSTATE_FULL_THROW_RIGHT_START)
		: by_side(side, OBJSTATE_4E, OBJSTATE_4F);
	no_actions_for(31);
}

void SharedStates::thrown(Side side) { fly_thrown(side, false); }
void SharedStates::fully_thrown(Side side) { fly_thrown(side, true); }

// wCurObjStateDuration is set on its way down
void SharedStates::fly_thrown(Side side, bool fully)
{
	const auto next_block = [this] { blocks_state_.block_func_special_collision() = COLLISION_THROWN_OBJ; };
	blocks_state_.pos_x() = x();
	if (state_duration()) {
		blocks_state_.pos_y() = y();
		wario_.touched_floor() = FALSE;
		next_block();
		const bool landed = landing_floor();
		object_.fall_speed() = 3;
		if (landed) {
			land_tumbling(side);
			return;
		}
		if (wario_.is_in_water_or_sand()) {
			state() = OBJSTATE_VANISH_TOUCH;
			return;
		}
	}
	blocks_state_.pos_y() = top();
	next_block();
	if (ceiling()) {
		state() = fully ? OBJSTATE_VANISH_TOUCH : by_side(side, OBJSTATE_14, OBJSTATE_15);
		return;
	}
	look_at(y() - 8, edge(side));
	next_block();
	if (wall()) {
		state() = fully ? OBJSTATE_VANISH_TOUCH : by_side(other(side), OBJSTATE_14, OBJSTATE_15);
		return;
	}
	move_by_var2(side);
	if (fully) {
		let_go_off_screen(side);
		move_y_thrown(moves::FLY_THROWN, moves::FLY_THROWN_2);
	} else {
		move_y_thrown(moves::FLY_THROWN_3, moves::FLY_THROWN_4);
	}
}

// Thrown steeply up, it goes by another table
void SharedStates::move_y_thrown(uint16_t steep, uint16_t flat)
{
	const uint16_t table = var2() == 1 ? steep : flat;
	const uint8_t speed = next_y_speed({table, static_cast<uint16_t>(table + 0x20)});
	object_.fall_speed() = speed;
	if (!speed)
		return;
	move_y(speed);
	state_duration() = speed < 0x80;
}

// -- Bouncing off what it hit -----------------------------------------------

namespace {

struct Bounce {
	uint16_t speeds; // the heavy ones 16 on
	uint8_t frames, heavy_frames;
};

constexpr Bounce BOUNCES[] = {
	{ADDR_Data_602c0, 4, 1},
	{ADDR_Data_602e0, 5, 2},
	{ADDR_Data_60300, 6, 2},
};

} // namespace

void SharedStates::start_bouncing_off(Side side, Height height)
{
	state() = static_cast<uint8_t>(OBJSTATE_50 + height * 2 + side);
	var3() = 0;
	state_duration() = is_heavy() ? BOUNCES[height].heavy_frames : BOUNCES[height].frames;
	bounce_off(side, height);
}

void SharedStates::bounce_off(Side side, Height height)
{
	bounce_off_by(side, BOUNCES[height].speeds);
}

void SharedStates::bounce_off_by(Side side, uint16_t speeds)
{
	const uint8_t speed = next_y_speed({speeds, static_cast<uint16_t>(speeds + 0x10)});
	if (speed)
		y() = static_cast<uint16_t>(y() + speed - 0x100);
	move_by_var2(side);
	let_go_off_screen(side);

	look_at(top(), x());
	bool blocked = ceiling() & 0x0f;
	if (!blocked) {
		look_at(y() - 8, edge(side));
		blocked = wall();
	}
	if (!blocked) {
		state_duration() = state_duration() - 1;
		if (state_duration())
			return;
	}
	const Side falls = blocked ? other(side) : side;
	state() = by_side(falls, OBJSTATE_26, OBJSTATE_27);
	flags() &= ~OBJFLAG_NO_COLLISION;
}

} // namespace wl3::level
