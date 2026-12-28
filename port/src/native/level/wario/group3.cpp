// Wario's states, the third group (src/engine/level/wario_states_3.asm):
// which class updates each state, and the original's routines by name, for
// the callers elsewhere and for the tests.
#include "../frame.hpp"
#include "ball_of_string.hpp"
#include "bouncy.hpp"
#include "crazy.hpp"
#include "electric.hpp"
#include "fat.hpp"
#include "flat.hpp"
#include "in_bubble.hpp"
#include "on_fire.hpp"
#include "puffy.hpp"
#include "turning_invisible.hpp"
#include "vampire.hpp"
#include "zombie.hpp"

namespace wl3::level {

using namespace wario;

void update_wario_states_group3(GB *gb)
{
	const uint8_t state = Memory(gb).wario_state();
	switch (state) {
	case WST_ON_FIRE: OnFire(gb).update_running(); return;
	case WST_ON_FIRE_AIRBORNE: OnFire(gb).update_running_airborne(); return;
	case WST_HOT: OnFire(gb).update_hot(); return;
	case WST_HOT_AIRBORNE: OnFire(gb).update_hot_airborne(); return;
	case WST_BURNT: OnFire(gb).update_burnt(); return;

	case WST_GETTING_FLAT_AIRBORNE: Flat(gb).update_squashed_down(); return;
	case WST_GETTING_FLAT: Flat(gb).update_flattening(); return;
	case WST_FLAT_IDLING: Flat(gb).update_standing(); return;
	case WST_FLAT_WALKING: Flat(gb).update_walking(); return;
	case WST_FLAT_JUMPING: Flat(gb).update_jumping(); return;
	case WST_FLAT_FALLING: Flat(gb).update_falling(); return;
	case WST_FLAT_STRETCHING: Flat(gb).update_stretching(); return;
	case WST_FLAT_SINKING: Flat(gb).update_sinking(); return;
	case WST_FLAT_STRETCHING_UNDERWATER: Flat(gb).update_stretching_underwater(); return;
	case WST_FLAT_SQUISHED: Flat(gb).update_held_down(); return;
	case WST_FLAT_SQUISHED_LIFTING: Flat(gb).update_lifted(); return;

	case WST_GETTING_WRAPPED_IN_STRING: BallOfString(gb).update_wrapping(); return;
	case WST_BALL_O_STRING: BallOfString(gb).update_rolling(); return;
	case WST_BALL_O_STRING_AIRBORNE: BallOfString(gb).update_airborne(); return;
	case WST_BALL_O_STRING_KNOCK_BACK: BallOfString(gb).update_knocked_back(); return;
	case WST_GETTING_UNWRAPPED_IN_STRING: BallOfString(gb).update_unwrapping(); return;
	case WST_BALL_O_STRING_DIZZY: BallOfString(gb).update_dizzy(); return;

	case WST_FAT_BUMPING: Fat(gb).update_bumped(); return;
	case WST_FAT_EATING: Fat(gb).update_eating(); return;
	case WST_FAT_IDLING: Fat(gb).update_standing(); return;
	case WST_FAT_WALKING: Fat(gb).update_walking(); return;
	case WST_FAT_TURNING: Fat(gb).update_turning(); return;
	case WST_FAT_AIRBORNE: Fat(gb).update_airborne(); return;
	case WST_FAT_LANDING: Fat(gb).update_landing(); return;
	case WST_FAT_SINKING: Fat(gb).update_sinking(); return;
	case WST_FAT_RECOVERING: Fat(gb).update_recovering(); return;

	case WST_ELECTRIC_START: Electric(gb).update_start(); return;
	case WST_ELECTRIC: Electric(gb).update_bouncing(); return;
	case WST_ELECTRIC_DIZZY: Electric(gb).update_dizzy(); return;

	case WST_TURNING_INVISIBLE: TurningInvisible(gb).update(); return;

	case WST_PUFFY_INFLATING: Puffy(gb).update_inflating(); return;
	case WST_PUFFY_RISING: Puffy(gb).update_rising(); return;
	case WST_PUFFY_TURNING: Puffy(gb).update_turning(); return;
	case WST_PUFFY_DEFLATING: Puffy(gb).update_deflating(); return;

	case WST_ZOMBIE_IDLING: Zombie(gb).update_standing(); return;
	case WST_ZOMBIE_WALKING: Zombie(gb).update_walking(); return;
	case WST_ZOMBIE_TURNING: Zombie(gb).update_turning(); return;
	case WST_ZOMBIE_AIRBORNE: Zombie(gb).update_airborne(); return;
	case WST_ZOMBIE_LANDING: Zombie(gb).update_landing(); return;
	case WST_ZOMBIE_SLIPPING_THROUGH_FLOOR: Zombie(gb).update_slipping_through_floor(); return;
	case WST_ZOMBIE_RECOVERING: Zombie(gb).update_recovering(); return;
	case WST_ZOMBIE_KNOCK_BACK: Zombie(gb).update_knocked_back(); return;
	case WST_ZOMBIE_WRITHING: Zombie(gb).update_writhing(); return;

	case WST_BOUNCY_START: Bouncy(gb).update_start(); return;
	case WST_BOUNCY_FLOOR: Bouncy(gb).update_on_floor(); return;
	case WST_BOUNCY_AIRBORNE: Bouncy(gb).update_airborne(); return;
	case WST_BOUNCY_CEILING: Bouncy(gb).update_on_ceiling(); return;
	case WST_BOUNCY_UPSIDE_DOWN: Bouncy(gb).update_upside_down(); return;
	case WST_BOUNCY_UPSIDE_DOWN_LANDING: Bouncy(gb).update_upside_down_landing(); return;
	case WST_BOUNCY_LAST_BOUNCE: Bouncy(gb).update_last_bounce(); return;

	case WST_CRAZY_SPINNING: Crazy(gb).update_spinning(); return;
	case WST_CRAZY_DIZZY: Crazy(gb).update_dizzy(); return;
	case WST_CRAZY: Crazy(gb).update_staggering(); return;
	case WST_CRAZY_TURNING: Crazy(gb).update_turning(); return;
	case WST_CRAZY_AIRBORNE: Crazy(gb).update_airborne(); return;

	case WST_VAMPIRE_TRANSFORMING: Vampire(gb).update_transforming(); return;
	case WST_VAMPIRE_IDLING: Vampire(gb).update_standing(); return;
	case WST_VAMPIRE_WALKING: Vampire(gb).update_walking(); return;
	case WST_VAMPIRE_TURNING: Vampire(gb).update_turning(); return;
	case WST_VAMPIRE_AIRBORNE: Vampire(gb).update_airborne(); return;
	case WST_BAT_TRANSFORMING: Vampire(gb).update_bat_transforming(); return;
	case WST_BAT_IDLING: Vampire(gb).update_bat_standing(); return;
	case WST_BAT_FLYING: Vampire(gb).update_bat_flying(); return;
	case WST_BAT_FALLING: Vampire(gb).update_bat_falling(); return;

	case WST_IN_BUBBLE: InBubble(gb).update(); return;
	}
	if (state >= WST_UNUSED_A6 && state <= WST_UNUSED_AF)
		home::reset(gb);
	else if (gb->test.active) // the asm jumps through whatever follows its table
		gb->test.unrealistic = true;
}

namespace {

// The transformations' shared steps, for callers in other banks
struct Walk : Transformed {
	explicit Walk(GB *gb) : Transformed(gb, BANK_Func_2b17a) {}
	using Transformed::coast;
	using Transformed::steer;
};
struct Recovery : Transformed {
	explicit Recovery(GB *gb) : Transformed(gb, BANK_Func_2ad6a) {}
	using Transformed::recover_in_water;
};

} // namespace

} // namespace wl3::level
