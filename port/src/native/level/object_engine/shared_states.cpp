// The states every object shares, by number. See shared_states.hpp.
#include "shared_states.hpp"

namespace wl3::level {

bool SharedStates::run_shared(uint8_t which)
{
	const Side side = which & 1 ? RIGHT : LEFT;
	switch (which) {
	case OBJSTATE_20:
	case OBJSTATE_21: start_bouncing_off(side, LOW); return true;
	case OBJSTATE_22:
	case OBJSTATE_23: start_bouncing_off(side, MIDDLE); return true;
	case OBJSTATE_24:
	case OBJSTATE_25: start_bouncing_off(side, HIGH); return true;
	case OBJSTATE_26:
	case OBJSTATE_27: start_tumbling(side); return true;

	case OBJSTATE_FALL: fall(); return true;
	case OBJSTATE_BUMP_LEFT:
	case OBJSTATE_BUMP_RIGHT: bumped(other(side)); return true;
	case OBJSTATE_ATTACKED_LEFT:
	case OBJSTATE_ATTACKED_RIGHT: fly_in_arc(other(side), true); return true;
	case OBJSTATE_PICKED_UP_LEFT:
	case OBJSTATE_PICKED_UP_RIGHT: picked_up(other(side)); return true;
	case OBJSTATE_WOBBLE_LEFT:
	case OBJSTATE_WOBBLE_RIGHT: bounce_off(other(side), MIDDLE); return true;
	case OBJSTATE_STANDING_FALL: fall_standing(); return true;
	case OBJSTATE_42: fall_wobbling(); return true;
	case OBJSTATE_44:
	case OBJSTATE_45: tumble(side); return true;
	case OBJSTATE_4A:
	case OBJSTATE_4B: held_for_throw(side); return true;
	case OBJSTATE_FULL_THROW_LEFT_START:
	case OBJSTATE_FULL_THROW_RIGHT_START: fully_thrown(side); return true;
	case OBJSTATE_4E:
	case OBJSTATE_4F: thrown(side); return true;
	case OBJSTATE_50:
	case OBJSTATE_51: bounce_off(side, LOW); return true;
	case OBJSTATE_52:
	case OBJSTATE_53: bounce_off(side, MIDDLE); return true;
	case OBJSTATE_54:
	case OBJSTATE_55: bounce_off(side, HIGH); return true;
	case OBJSTATE_56:
	case OBJSTATE_57: tumble(side); return true;
	case OBJSTATE_58:
	case OBJSTATE_59: fly_in_arc(side, false); return true;
	default: return false;
	}
}

void SharedStates::enter_tumble(Side side)
{
	state() = by_side(side, OBJSTATE_44, OBJSTATE_45);
	var2() = 2;
	var3() = 0;
}

void SharedStates::enter_fall()
{
	state() = OBJSTATE_FALL;
	var3() = 0;
}

} // namespace wl3::level
