// Wario's states, the fourth group (src/engine/level/wario_states_4.asm):
// which class updates each state, and the original's routines by name, for
// the callers elsewhere and for the tests.
#include "../frame.hpp"
#include "ball.hpp"
#include "blind.hpp"
#include "ice_skating.hpp"
#include "magic.hpp"
#include "on_fan.hpp"
#include "on_rail.hpp"
#include "owl.hpp"
#include "snowman.hpp"
#include "split.hpp"
#include "swallowed.hpp"

namespace wl3::level {

using namespace wario;

void update_wario_states_group4(GB *gb)
{
	const uint8_t state = Memory(gb).wario_state();
	switch (state) {
	case WST_ICE_SKATIN_START: IceSkating(gb).update_start(); return;
	case WST_ICE_SKATIN: IceSkating(gb).update_skating(); return;
	case WST_ICE_SKATIN_AIRBORNE: IceSkating(gb).update_airborne(); return;
	case WST_ICE_SKATIN_CRASH: IceSkating(gb).update_crash(); return;

	case WST_GRABBING_OWL: WithOwl(gb).update_grabbing(); return;
	case WST_OWL_SLOW: WithOwl(gb).update_slow(); return;
	case WST_OWL_FAST: WithOwl(gb).update_fast(); return;
	case WST_RELEASING_OWL: WithOwl(gb).update_releasing(); return;
	case WST_FALLING_FROM_OWL: WithOwl(gb).update_falling(); return;

	case WST_HANGING_RAIL: OnRail(gb).update(); return;

	case WST_SNOWMAN_START: Snowman(gb).update_start(); return;
	case WST_SNOWMAN_IDLE: Snowman(gb).update_standing(); return;
	case WST_SNOWMAN_WALKING: Snowman(gb).update_walking(); return;
	case WST_SNOWMAN_TURNING: Snowman(gb).update_turning(); return;
	case WST_SNOWMAN_AIRBORNE: Snowman(gb).update_airborne(); return;
	case WST_SNOWMAN_LANDING: Snowman(gb).update_landing(); return;
	case WST_SNOWMAN_BUMPED: Snowman(gb).update_bumped(); return;
	case WST_SNOWBALL_ROLLING: Snowman(gb).update_rolling(); return;
	case WST_SNOWBALL_AIRBORNE: Snowman(gb).update_rolling_airborne(); return;
	case WST_SNOWBALL_CRASH: Snowman(gb).update_crash(); return;

	case WST_SPLIT_HIT: Split(gb).update_hit(); return;
	case WST_SPLIT_KNOCKED_BACK: Split(gb).update_knocked_back(); return;
	case WST_SPLITTING: Split(gb).update_falling_apart(); return;
	case WST_SPLITTING_AIRBORNE: Split(gb).update_falling_apart_airborne(); return;

	case WST_FAN_START: OnFan(gb).update_start(); return;
	case WST_FAN_LIFTING: OnFan(gb).update_lifting(); return;
	case WST_FAN_TURNING: OnFan(gb).update_turning(); return;
	case WST_FAN_SPINNING: OnFan(gb).update_spinning(); return;
	case WST_FAN_RECOVERING: OnFan(gb).update_recovering(); return;

	case WST_BLIND_IDLING: Blind(gb).update_standing(); return;
	case WST_BLIND_WALKING: Blind(gb).update_walking(); return;
	case WST_BLIND_TURNING: Blind(gb).update_turning(); return;
	case WST_BLIND_AIRBORNE: Blind(gb).update_airborne(); return;

	case WST_SWALLOWED: Swallowed(gb).update(); return;
	case WST_LAUNCHED: Swallowed(gb).update_launched(); return;
	case WST_LAUCH_CRASH: Swallowed(gb).update_crash(); return;

	case WST_MAGIC_RISING: Magic(gb).update_rising(); return;
	case WST_MAGIC_STOPPING: Magic(gb).update_stopping(); return;
	case WST_MAGIC_RECOVERING: Magic(gb).update_recovering(); return;

	case WST_BALL_START: Ball(gb).update_start(); return;
	case WST_BALL_BOUNCING: Ball(gb).update_bouncing(); return;
	case WST_BALL_AIRBORNE: Ball(gb).update_airborne(); return;
	case WST_BALL_SHOT: Ball(gb).update_shot(); return;
	case WST_BALL_THROWN: Ball(gb).update_thrown(); return;
	case WST_BALL_SENT_UPWARDS: Ball(gb).update_sent_up(); return;
	case WST_BALL_TURNING: Ball(gb).update_turning(); return;
	}
	if (state >= WST_ICE_SKATIN_START && state < WST_ICE_SKATIN_START + 0x43) // the unused states
		home::reset(gb);
	else if (gb->test.active) // the asm jumps through whatever follows its table
		gb->test.unrealistic = true;
}

} // namespace wl3::level
