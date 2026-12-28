// The tests' entry points into level/wario/group3.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/wario/group3.cpp"
#include "hook.hpp"

using namespace wl3::level;
using namespace wl3::level::wario;

// Every caller of these reads no register after them (the asm liveness
// check): they clobber them all.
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
PORT_EX(SetState_ZombieRecovering, 0, ALL_REGISTERS) { Zombie(gb).enter_recovering(); }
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
