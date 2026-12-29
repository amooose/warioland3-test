#include "throwable.hpp"
#include "../../data/level/enemies/throwable.hpp"

namespace wl3::level {

void Throwable::init()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(kind_.update);
	set_frameset(kind_.whole);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	object_.coll_box_right() = 6;
	object_.coll_box_left() = static_cast<uint8_t>(-7);
	object_.coll_box_bottom() = 0;
	state() = OBJSTATE_WALK; // it just sits there
}

void Throwable::run(uint8_t which)
{
	const Side side = which & 1 ? RIGHT : LEFT;
	if (which > OBJSTATE_FULL_THROW_RIGHT) {
		impossible(gb_);
		return;
	}
	switch (which) {
	case OBJSTATE_WALK:
	case OBJSTATE_TURN_AROUND_START: return;
	case OBJSTATE_BUMP_LEFT_START:
	case OBJSTATE_BUMP_RIGHT_START:
	case OBJSTATE_WOBBLE_LEFT_START:
	case OBJSTATE_WOBBLE_RIGHT_START: start_bumped(side); return;
	case OBJSTATE_BUMP_LEFT:
	case OBJSTATE_BUMP_RIGHT: bumped(other(side)); return;
	case OBJSTATE_ATTACKED_LEFT_START: knock_away(RIGHT, ATTACKED_RIGHT); return;
	case OBJSTATE_ATTACKED_RIGHT_START: knock_away(LEFT, ATTACKED_LEFT); return;
	case OBJSTATE_28: knock_away(LEFT, KNOCKED_LEFT); return;
	case OBJSTATE_29: knock_away(RIGHT, KNOCKED_RIGHT); return;
	case OBJSTATE_VANISH_TOUCH: vanish_for_good(); return;

	case OBJSTATE_PICKED_UP_LEFT_START:
	case OBJSTATE_PICKED_UP_RIGHT_START: start_picked_up(side); return;
	case OBJSTATE_PICKED_UP_LEFT:
	case OBJSTATE_PICKED_UP_RIGHT: picked_up(other(side)); return;
	case OBJSTATE_18:
	case OBJSTATE_19: start_carried(side); return;
	case OBJSTATE_48:
	case OBJSTATE_49: carried(side); return;
	case OBJSTATE_4A:
	case OBJSTATE_4B: held_for_throw(side); return;
	case OBJSTATE_FULL_THROW_LEFT_START:
	case OBJSTATE_FULL_THROW_RIGHT_START: start_fully_thrown(side); return;
	case OBJSTATE_FULL_THROW_LEFT:
	case OBJSTATE_FULL_THROW_RIGHT: fully_thrown(side); return;
	case OBJSTATE_4E:
	case OBJSTATE_4F: thrown(side); return;

	case OBJSTATE_12: // falls
		no_actions_for(31);
		state() = OBJSTATE_42;
		var3() = 0;
		return;
	case OBJSTATE_42: fall_wobbling(); return;
	case OBJSTATE_14:
	case OBJSTATE_15:
		state() = by_side(side, OBJSTATE_44, OBJSTATE_45);
		var3() = 0;
		var2() = 2;
		return;
	case OBJSTATE_44:
	case OBJSTATE_45: tumble(side); return;

	case OBJSTATE_SPECIAL_3: broken(); return;
	default: smash(); return; // on whatever it hit
	}
}

void Throwable::start_bumped(Side from)
{
	state() = by_side(from, OBJSTATE_BUMP_LEFT, OBJSTATE_BUMP_RIGHT);
	state_duration() = 12;
	var2() = kind_.bump_speed;
}

// Flies off for good: that's its update function from now on
void Throwable::knock_away(Side to, uint16_t update)
{
	show_rolling(to);
	set_update(update);
	var3() = 0;
	var2() = 2;
	no_actions();
}

void Throwable::start_picked_up(Side side)
{
	const uint16_t steps = side == LEFT ? tables::START_PICKED_UP_LEFT : tables::START_PICKED_UP_NOT_LEFT;
	state() = by_side(side, OBJSTATE_PICKED_UP_LEFT, OBJSTATE_PICKED_UP_RIGHT);
	var3() = steps >> 8;
	var2() = steps & 0xff;
	var1() = 1;
	show_whole();
	picked_up(other(side));
}

void Throwable::start_carried(Side side)
{
	state() = by_side(side, OBJSTATE_48, OBJSTATE_49);
	show_whole();
	flags() |= OBJFLAG_GRABBED;
	carried(side);
}

// It faces the way Wario does
void Throwable::carried(Side side)
{
	if ((wario_.direction() ? RIGHT : LEFT) == side) {
		held(side);
		return;
	}
	substate() ^= OBJSUBFLAG_HDIR;
	start_carried(other(side));
}

void Throwable::start_fully_thrown(Side side)
{
	state() = by_side(side, OBJSTATE_FULL_THROW_LEFT, OBJSTATE_FULL_THROW_RIGHT);
	show_rolling(side);
	fully_thrown(side);
}

void Throwable::smash()
{
	state() = OBJSTATE_SPECIAL_3;
	set_frameset(kind_.broken);
	state_duration() = kind_.broken_frames;
	let_go();
	flags() |= OBJFLAG_NO_COLLISION;
	play_sfx(SFX_TEMPLE_ROCK);
	broken();
}

void Throwable::broken()
{
	no_actions();
	state_duration() = state_duration() - 1;
	if (!state_duration())
		despawn();
}

} // namespace wl3::level
