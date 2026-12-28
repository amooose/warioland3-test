// The tests' entry points into level/wario/group4.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/wario/group4.cpp"
#include "hook.hpp"

using namespace wl3::level;
using namespace wl3::level::wario;

// Every caller of these reads no register after them (the asm liveness
// check): they clobber them all.
PORT_COVERED(SetState_Splitting);
PORT_COVERED(UpdateState_SplitHit);
PORT_EX(SetState_BlindIdling, 0, ALL_REGISTERS) { Blind(gb).enter_standing(); }
PORT_COVERED(SetState_BlindWalking);
PORT_COVERED(Func_1ede4d);
PORT_COVERED(SetState_SnowballRolling);
PORT_COVERED(SetState_SnowmanAirborne);
PORT_COVERED(Func_1edd24);
PORT_COVERED(SetState_FanSpinning);
PORT_COVERED(UpdateState_ReleasingOwl);
PORT_EX(SetState_BallShot, 0, ALL_REGISTERS) { Ball(gb).enter_shot(); }
PORT_COVERED(SetState_FanRecovering);
PORT_COVERED(SetState_SnowmanTurning);
PORT_COVERED(SetState_IceSkatin);
PORT_COVERED(SetState_BallAirborne);
PORT_COVERED(SetState_FanLifting);
PORT_COVERED(SetState_IceSkatinCrash);
PORT_EX(SetState_SnowmanBumped, 0, ALL_REGISTERS) { Snowman(gb).enter_bumped(); }
PORT_COVERED(SetState_SnowmanIdle);
PORT_COVERED(SetState_BallTurning);
PORT_COVERED(SetState_FanTurning);
PORT_COVERED(SetState_SnowballCrash);
PORT_COVERED(SetState_SnowmanWalking);
PORT_COVERED(SetState_BlindTurning);
PORT_COVERED(SetState_OwlWario);
PORT_COVERED(Func_1ede69);
PORT_COVERED(Func_1edf2b);
PORT_COVERED(UpdateState_BallBouncing);
PORT_COVERED(UpdateState_BallTurning);
PORT_COVERED(UpdateState_SnowmanLanding);
PORT_COVERED(UpdateState_IceSkatinStart);
PORT_COVERED(UpdateWarioOwlDirection);
PORT_COVERED(UpdateState_FanStart);
PORT_COVERED(Func_1ec64d);
PORT_COVERED(Func_1edaca);
PORT_COVERED(Func_1edaf8);
PORT_COVERED(SetState_SnowmanAirborne_Fall);
PORT_COVERED(SetState_SnowmanAirborne_Jump);
PORT_EX(SetState_Swallowed, 0, ALL_REGISTERS) { Swallowed(gb).enter(); }
PORT_EX(SetState_FanStart, 0, ALL_REGISTERS) { OnFan(gb).enter_start(); }
PORT_EX(SetState_IceSkatinStart, 0, ALL_REGISTERS) { IceSkating(gb).enter_start(); }
PORT_COVERED(HandleWarioOwlInput);
PORT_EX(SetState_SplitHit, 0, ALL_REGISTERS) { Split(gb).enter_hit(); }
PORT_EX(SetState_TurningIntoSnowman, 0, ALL_REGISTERS) { Snowman(gb).enter_start(); }
PORT_EX(SetState_Launched, 0, ALL_REGISTERS) { Swallowed(gb).enter_launched(); }
PORT_EX(SetState_MagicRising, 0, ALL_REGISTERS) { Magic(gb).enter_rising(); }
PORT_COVERED(UpdateState_BallShot);
PORT_COVERED(TurnIntoSmallSnowball);
PORT_EX(Func_1ec215, 0, ALL_REGISTERS) { IceSkating(gb).bounce_off(); }
PORT_COVERED(HandleSnowmanInput);
PORT_COVERED(Func_1ede96);
PORT_COVERED(Func_1edf47);
PORT_COVERED(UpdateState_MagicStopping);
PORT_COVERED(UpdateState_SnowmanBumped);
PORT_COVERED(UpdateState_LaunchCrash);
PORT_COVERED(UpdateState_GrabbingOwl);
PORT_COVERED(UpdateState_BallStart);
PORT_COVERED(UpdateStart_FanTurning);
PORT_COVERED(UpdateState_Swallowed);
PORT_COVERED(UpdateState_BallSentUpwards);
PORT_COVERED(UpdateState_MagicRising);
PORT_COVERED(UpdateState_Launched);
PORT_COVERED(UpdateState_BallThrown);
PORT_EX(SetState_BallStart, 0, ALL_REGISTERS) { Ball(gb).enter_start(); }
PORT_COVERED(Func_1ee00f);
PORT_COVERED(Func_1ee02e);
PORT_COVERED(UpdateState_IceSkatin);
PORT_COVERED(UpdateState_IceSkatinAirborne);
PORT_COVERED(UpdateState_OwlSlow);
PORT_COVERED(UpdateState_OwlFast);
PORT_COVERED(UpdateState_SnowmanWalking);
PORT_COVERED(UpdateState_SnowballRolling);
PORT_COVERED(UpdateStart_FanLifting);
PORT_COVERED(UpdateState_FanSpinning);
PORT_COVERED(Func_1edf01);
PORT_COVERED(UpdateState_BallAirborne);
PORT_COVERED(Func_1ed09b);
PORT_COVERED(UpdateState_MagicRecovering);
PORT_COVERED(UpdateStart_FanRecovering);
PORT_COVERED(UpdateState_IceSkatinCrash);
PORT_COVERED(UpdateState_SplitKnockedBack);
PORT_COVERED(UpdateState_SnowmanIdle);
PORT_COVERED(UpdateState_SnowmanTurning);
PORT_COVERED(UpdateState_SnowballCrash);
PORT_COVERED(UpdateState_SnowmanStart);
PORT_COVERED(UpdateState_FallingFromOwl);
PORT_COVERED(UpdateState_HangingRail);
PORT_COVERED(UpdateState_SnowballAirborne);
PORT_COVERED(UpdateState_SnowmanAirborne);
PORT_COVERED(UpdateState_Splitting);
PORT_COVERED(UpdateState_SplittingAirborne);
PORT_EX(UpdateWarioStates_Group4, 0, ALL_REGISTERS) { wl3::level::update_wario_states_group4(gb); }
PORT_COVERED(SetState_BlindAirborne);
PORT_COVERED(Func_1ed548);
PORT_COVERED(Func_1ed558);
PORT_COVERED(UpdateState_BlindAirborne);
PORT_COVERED(UpdateState_BlindIdling);
PORT_COVERED(UpdateState_BlindWalking);
PORT_COVERED(UpdateState_BlindTurning);
PORT_COVERED(Func_1edf93);
PORT_COVERED(Func_1edfa4);
