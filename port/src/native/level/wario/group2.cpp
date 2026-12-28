// Wario's states, the second group (src/engine/level/wario_states_2.asm):
// which class updates each state, and the original's routines by name, for
// the callers still in the other groups and for the tests.
#include "../frame.hpp"
#include "climbing.hpp"
#include "sand.hpp"
#include "sleeping.hpp"
#include "slipping.hpp"
#include "taken_away.hpp"
#include "treasure.hpp"

namespace wl3::level {

using namespace wario;

void update_wario_states_group2(GB *gb)
{
	const uint8_t state = Memory(gb).wario_state();
	switch (state) {
	case WST_SLIPPING: Slipping(gb).update(); return;
	case WST_CROUCH_SLIPPING: Slipping(gb).update_crouched(); return;
	case WST_GRAB_SLIPPING: Slipping(gb).update_holding(); return;

	case WST_DRAGGED_DOWN: TakenAway(gb).update_dragged_down(); return;
	case WST_TELEPORTING: TakenAway(gb).update_teleporting(); return;
	case WST_WATER_TELEPORTING: TakenAway(gb).update_water_teleporting(); return;

	case WST_SAND_FALLING: InSand(gb).update_sinking(); return;
	case WST_SAND_JUMPING: InSand(gb).update_jumping(); return;
	case WST_SAND_IDLING: InSand(gb).update_standing(); return;
	case WST_SAND_WALKING: InSand(gb).update_walking(); return;
	case WST_SAND_TURNING: InSand(gb).update_turning(); return;

	case WST_LADDER_CLIMBING: OnLadder(gb).update_climbing(); return;
	case WST_LADDER_IDLING: OnLadder(gb).update_holding(); return;
	case WST_LADDER_SHAKE_SLIDING: OnLadder(gb).update_shaken(); return;
	case WST_GETTING_OFF_LADDER: OnLadder(gb).update_getting_off(); return;
	case WST_LADDER_SLIDING: OnLadder(gb).update_sliding(); return;
	case WST_LADDER_SCRATCHING: OnLadder(gb).update_scratching(); return;

	case WST_FENCE_SHAKE_SLIDING: OnFence(gb).update_shaken_off(); return;
	case WST_FENCE_MOVING_VERTICAL: OnFence(gb).update_climbing(); return;
	case WST_FENCE_IDLING: OnFence(gb).update_holding(); return;
	case WST_FENCE_MOVING_HORIZONTAL: OnFence(gb).update_crossing(); return;
	case WST_FENCE_SLIDING: OnFence(gb).update_sliding(); return;

	case WST_GET_TREASURE_START: TakingTreasure(gb).update_start(); return;
	case WST_GET_TREASURE_WALK_1: case WST_GET_TREASURE_WALK_2: TakingTreasure(gb).update_walk(); return;
	case WST_GET_TREASURE_TURN_FRONT_1: case WST_GET_TREASURE_TURN_FRONT_2: TakingTreasure(gb).update_turn_front(); return;
	case WST_GET_TREASURE_LAUGH: TakingTreasure(gb).update_laugh(); return;
	case WST_GET_TREASURE_TURN_BACK: TakingTreasure(gb).update_turn_back(); return;
	case WST_GET_TREASURE_OPEN: TakingTreasure(gb).update_open(); return;
	case WST_GET_TREASURE_TURN_WALK: TakingTreasure(gb).update_turn_away(); return;
	case WST_GET_TREASURE_LOOK_FRONT: TakingTreasure(gb).update_look_front(); return;
	case WST_GET_TREASURE_CLEAR: TakingTreasure(gb).update_show(); return;

	case WST_SLEEPING: Sleeping(gb).update(); return;
	}
	if (state >= WST_UNUSED_52 && state <= WST_UNUSED_5F)
		home::reset(gb);
	else if (gb->test.active) // the asm jumps through whatever follows its table
		gb->test.unrealistic = true;
}

} // namespace wl3::level
