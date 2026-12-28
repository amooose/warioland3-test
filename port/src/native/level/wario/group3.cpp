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
		Routines(gb).call_in(BANK_InvalidWarioStateReset, ADDR_InvalidWarioStateReset);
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

using namespace wl3::level;
using namespace wl3::level::wario;

// Every caller of these reads no register after them (the asm liveness
// check): they clobber them all, but for SetState_ZombieRecovering.
PORT_COVERED(DecrementTransformationDuration);
PORT_COVERED(Func_28c15);
PORT_COVERED(SetState_Hot);
PORT_COVERED(SetState_FatIdling);
PORT_COVERED(SetState_FatWalking);
PORT_COVERED(SetState_FatTurning);
PORT_EX(SetState_FatBumping, 0, ALL_REGISTERS) { Fat(gb).enter_bumped(); }
PORT_COVERED(SetState_FatAirborne);
PORT_COVERED(SetState_FatLanding);
PORT_COVERED(SetState_FatRecovering);
PORT_COVERED(SetState_BallOString);
PORT_COVERED(SetState_BallOStringKnockBack);
PORT_EX(SetState_ZombieIdling, 0, ALL_REGISTERS) { Zombie(gb).enter_standing(); }
PORT_COVERED(SetState_ZombieWalking);
PORT_COVERED(SetState_ZombieTurning);
PORT_COVERED(SetState_ZombieAirborne);
PORT_EX(SetState_ZombieKnockBack, 0, ALL_REGISTERS) { Zombie(gb).enter_knocked_back(); }
// BlockFunc_LightSource farcalls it from inside a collision check, and the
// check's register-level callers may read what the block function leaves:
// it leaves b to l alone, and a and f as its xor a
PORT_EX(SetState_ZombieRecovering, 0, ALL_REGISTERS)
{
	Zombie(gb).enter_recovering();
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z;
}
PORT_COVERED(SetState_BouncyAirborne);
PORT_COVERED(SetState_BouncyUpsideDown);
PORT_COVERED(SetState_BouncyFloor);
PORT_COVERED(SetState_BouncyLastBounce);
PORT_COVERED(UpdateState_BouncyUpsideLanding);
PORT_COVERED(SetState_OnFireAirborne);
PORT_EX(Func_2afc5, 0, ALL_REGISTERS) { OnFire(gb).bounce_off(); }
PORT_COVERED(Func_2ae5c);
PORT_COVERED(Func_2ae3b);
PORT_COVERED(Func_29bb9);
PORT_COVERED(Func_29be1);
PORT_COVERED(Func_290d6);
PORT_COVERED(Func_290a1);
PORT_EX(Func_28bd5, 0, ALL_REGISTERS) { BallOfString(gb).bounce_off(); }
PORT_COVERED(Func_2a0c7);
PORT_COVERED(Func_2af75);
PORT_COVERED(Func_2af81);
PORT_COVERED(Func_2a0bb);
PORT_COVERED(Func_2a0c2);
PORT_COVERED(UpdateState_FlatSquished);
PORT_COVERED(SetState_FlatSquished);
PORT_COVERED(SetState_Hot_ResetDuration);
PORT_COVERED(Func_2b4d0);
PORT_COVERED(Func_2b342);
PORT_COVERED(Func_28f6d);
PORT_COVERED(SetState_BatFalling);
PORT_COVERED(UpdateState_ZombieWrithing);
PORT_COVERED(UpdateState_ZombieTurning);
PORT_COVERED(Func_2838a);
PORT_COVERED(SetState_VampireAirborne);
PORT_COVERED(UpdateState_GettingWrappedInString);
PORT_COVERED(Func_2ade4);
PORT_COVERED(UpdateState_FatTurning);
PORT_COVERED(UpdateState_BouncyCeiling);
PORT_EX(SetState_FlatSquishedLifting, 0, ALL_REGISTERS) { Flat(gb).enter_lifted(); }
PORT_COVERED(UpdateState_GettingUnwrappedInString);
PORT_EX(Func_2ac7d, 0, ALL_REGISTERS) { InBubble(gb).enter(); }
PORT_EX(SetState_VampireTransforming, 0, ALL_REGISTERS) { Vampire(gb).enter_transforming(); }
PORT_COVERED(SetState_VampireIdling);
PORT_EX(SetState_FlatIdling, 0, ALL_REGISTERS) { Flat(gb).enter_standing(); }
PORT_COVERED(SetState_FlatSinking);
PORT_COVERED(Func_289c5);
PORT_COVERED(Func_2abc1);
PORT_COVERED(SetState_ZombieWrithing);
PORT_COVERED(UpdateState_ZombieKnockBack);
PORT_COVERED(UpdateState_ZombieLanding);
PORT_COVERED(Func_2a2e7);
PORT_COVERED(UpdateState_BouncyFloor);
PORT_COVERED(Func_2926a);
PORT_COVERED(UpdateState_FatLanding);
PORT_COVERED(SetState_FlatWalking);
PORT_EX(SetState_FlatFalling, 0, ALL_REGISTERS) { Flat(gb).fall(); }
PORT_COVERED(Func_29317);
PORT_EX(SetState_TurningInvisible, 0, ALL_REGISTERS) { TurningInvisible(gb).enter(); }
PORT_COVERED(SetState_CrazyTurning);
PORT_COVERED(SetState_VampireTurning);
PORT_COVERED(SetState_CrazyAirborne);
PORT_COVERED(SetState_PuffyTurning);
PORT_COVERED(SetState_BatIdling);
PORT_COVERED(SetState_PuffyDeflating);
PORT_COVERED(SetState_PuffyRising);
PORT_COVERED(SetState_BatTransforming);
PORT_COVERED(SetState_VampireWalking);
PORT_COVERED(Func_2a675);
PORT_COVERED(Func_2a67b);
PORT_COVERED(Func_2a8a7);
PORT_EX(Func_2a0b2, 0, ALL_REGISTERS) { Bouncy(gb).bounce(); }
PORT_COVERED(Func_2a8ae);
PORT_COVERED(Func_28380);
PORT_COVERED(UpdateState_BatTransforming);
PORT_COVERED(UpdateState_PuffyInflating);
PORT_COVERED(UpdateState_GettingFlat);
PORT_COVERED(UpdateState_FatIdling);
PORT_COVERED(UpdateState_FlatSquishedLifting);
PORT_COVERED(Func_2b63b);
PORT_COVERED(Func_2b34e);
PORT_COVERED(UpdateState_FatEating);
PORT_COVERED(UpdateState_FlatSinking);
PORT_EX(Func_2ad6a, 0, ALL_REGISTERS) { Recovery(gb).recover_in_water(); }
PORT_COVERED(SetState_Crazy);
PORT_EX(SetState_CrazySpinning, 0, ALL_REGISTERS) { Crazy(gb).enter_spinning(); }
PORT_EX(SetState_PuffyInflating, 0, ALL_REGISTERS) { Puffy(gb).enter_inflating(); }
PORT_COVERED(UpdateState_GettingFlatAirborne);
PORT_EX(SetState_FlatAirborne, 0, ALL_REGISTERS) { Flat(gb).enter_squashed_down(); }
PORT_COVERED(UpdateState_FatBumping);
PORT_COVERED(UpdateState_ZombieIdling);
PORT_COVERED(Func_2b1cc);
PORT_COVERED(UpdateState_BallOString);
PORT_COVERED(HandleHotWarioInput);
PORT_COVERED(SetState_ZombieLanding);
PORT_EX(SetState_BouncyStart, 0, ALL_REGISTERS) { Bouncy(gb).enter_start(); }
PORT_COVERED(UpdateState_TurningInvisible);
PORT_EX(Func_2b17a, 0, ALL_REGISTERS) { Walk(gb).steer(); }
PORT_EX(HandleWalk, 0, ALL_REGISTERS) { Walk(gb).coast(); }
PORT_COVERED(Func_2b239);
PORT_COVERED(Func_2b381);
PORT_COVERED(Func_2ae8a);
PORT_COVERED(UpdateState_Hot);
PORT_COVERED(SetState_BatFlying);
PORT_COVERED(SetState_FlatJumping);
PORT_COVERED(Func_2b42b);
PORT_COVERED(Func_2b4f3);
PORT_COVERED(Func_2b509);
PORT_COVERED(Func_2b2c2);
PORT_COVERED(UpdateState_CrazyDizzy);
PORT_COVERED(UpdateState_VampireTurning);
PORT_COVERED(UpdateState_VampireTransforming);
PORT_COVERED(UpdateState_FlatStretchingUnderwater);
PORT_COVERED(UpdateState_CrazyTurning);
PORT_COVERED(UpdateState_FatSinking);
PORT_COVERED(UpdateState_PuffyTurning);
PORT_COVERED(Func_2af9c);
PORT_COVERED(Func_2b2a4);
PORT_COVERED(Func_2b3dd);
PORT_COVERED(UpdateState_OnFire);
PORT_COVERED(UpdateState_FatWalking);
PORT_COVERED(UpdateState_ZombieWalking);
PORT_COVERED(UpdateState_FlatJumping);
PORT_COVERED(UpdateState_FlatFalling);
PORT_COVERED(UpdateState_PuffyRising);
PORT_COVERED(UpdateState_VampireIdling);
PORT_COVERED(UpdateState_VampireWalking);
PORT_COVERED(UpdateState_BatIdling);
PORT_COVERED(Func_2b027);
PORT_COVERED(Func_2b10a);
PORT_COVERED(Func_2b11b);
PORT_COVERED(Func_2b55c);
PORT_COVERED(Func_2b3f9);
PORT_COVERED(UpdateState_OnFireAirborne);
PORT_COVERED(UpdateState_HotAirborne);
PORT_COVERED(UpdateState_FlatIdling);
PORT_COVERED(UpdateState_FlatWalking);
PORT_COVERED(UpdateState_Crazy);
PORT_COVERED(UpdateState_FatAirborne);
PORT_COVERED(UpdateState_FatRecovering);
PORT_COVERED(UpdateState_Burnt);
PORT_COVERED(UpdateState_BallOStringDizzy);
PORT_COVERED(UpdateState_ElectricDizzy);
PORT_COVERED(UpdateState_FlatStretching);
PORT_COVERED(UpdateState_ZombieRecovering);
PORT_COVERED(UpdateState_BallOStringAirborne);
PORT_COVERED(UpdateState_BouncyStart);
PORT_COVERED(UpdateState_BouncyUpsideDown);
PORT_COVERED(UpdateState_BouncyLastBounce);
PORT_COVERED(UpdateState_BallOStringKnockBack);
PORT_COVERED(UpdateState_ZombieSlippingThroughFloor);
PORT_COVERED(Func_2b56f);
PORT_COVERED(UpdateState_ZombieAirborne);
PORT_COVERED(UpdateState_BouncyAirborne);
PORT_COVERED(UpdateState_ElectricStart);
PORT_COVERED(UpdateState_Electric);
PORT_COVERED(UpdateState_PuffyDeflating);
PORT_COVERED(UpdateState_CrazyAirborne);
PORT_COVERED(UpdateState_BatFalling);
PORT_COVERED(UpdateState_VampireAirborne);
PORT_COVERED(UpdateState_BatFlying);
PORT_COVERED(UpdateState_CrazySpinning);
PORT_COVERED(UpdateState_InBubble);
PORT_EX(UpdateWarioStates_Group3, 0, ALL_REGISTERS) { wl3::level::update_wario_states_group3(gb); }
