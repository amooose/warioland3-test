// The tests' entry points into level/wario/group2.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/wario/group2.cpp"
#include "hook.hpp"

using namespace wl3::level::wario;

// Every caller reads no register after these (the asm liveness check):
// they clobber them all.
PORT_EX(UpdateWarioStates_Group2, 0, ALL_REGISTERS) { wl3::level::update_wario_states_group2(gb); }
PORT_EX(SetState_Slipping, 0, ALL_REGISTERS) { Slipping(gb).enter(); }
PORT_COVERED(UpdateState_Slipping);
PORT_EX(SetState_CrouchSlipping, 0, ALL_REGISTERS) { Slipping(gb).enter_crouched(); }
PORT_COVERED(Func_19e89);
PORT_COVERED(UpdateState_CrouchSlipping);
PORT_EX(SetState_DraggedDown, 0, ALL_REGISTERS) { TakenAway(gb).enter_dragged_down(); }
PORT_COVERED(UpdateState_DraggedDown);
PORT_COVERED(UpdateState_Teleporting);
PORT_COVERED(PlayTeleportingSFX);
PORT_COVERED(UpdateState_WaterTeleporting);
PORT_EX(SetState_SandFalling, 0, ALL_REGISTERS) { InSand(gb).enter_sinking(); }
PORT_COVERED(Func_1a12a);
PORT_COVERED(Func_1a14b);
PORT_COVERED(UpdateState_SandFalling);
PORT_COVERED(SetState_SandJumping);
PORT_COVERED(UpdateState_SandJumping);
PORT_COVERED(SetState_SandIdling);
PORT_COVERED(UpdateState_SandIdling);
PORT_COVERED(SetState_SandWalking);
PORT_COVERED(UpdateState_SandWalking);
PORT_COVERED(SetState_SandTurning);
PORT_COVERED(UpdateState_SandTurning);
PORT_EX(SetState_LadderClimbing, 0, ALL_REGISTERS) { OnLadder(gb).enter_climbing(); }
PORT_COVERED(UpdateState_LadderClimbing);
PORT_COVERED(SetState_LadderIdling);
PORT_COVERED(UpdateState_LadderIdling);
PORT_COVERED(UpdateState_LadderShakeSlipping);
PORT_COVERED(SetState_GettingOffLadder);
PORT_COVERED(UpdateState_GettingOffLadder);
PORT_COVERED(SetState_LadderSliding);
PORT_COVERED(UpdateState_LadderSliding);
PORT_EX(SetState_GrabSlipping, 0, ALL_REGISTERS) { Slipping(gb).enter_holding(); }
PORT_COVERED(UpdateState_GrabSlipping);
PORT_COVERED(UpdateState_GetTreasureStart);
PORT_COVERED(SetNextGetTreasureState);
PORT_COVERED(UpdateState_GetTreasureWalk);
PORT_COVERED(UpdateState_GetTreasureTurnFront);
PORT_COVERED(UpdateState_GetTreasureLaugh);
PORT_COVERED(UpdateState_GetTreasureTurnBack);
PORT_COVERED(UpdateState_GetTreasureOpen);
PORT_COVERED(UpdateState_GetTreasureTurnWalk);
PORT_COVERED(SetState_GetTreasureLookFront);
PORT_COVERED(UpdateState_GetTreasureLookFront);
PORT_COVERED(UpdateState_GetTreasureClear);
// its callers (all in the Wario states and interactions) read no a, f or b after it
PORT_EX(SetState_Sleeping, 0, ALL_REGISTERS) { Sleeping(gb).enter(); }
PORT_COVERED(UpdateState_Sleeping);
PORT_COVERED(SetState_LadderScratching);
PORT_COVERED(UpdateState_LadderScratching);
PORT_EX(SetState_FenceShakeSliding, 0, ALL_REGISTERS) { OnFence(gb).enter_shaken_off(); }
PORT_COVERED(UpdateState_FenceShakeSliding);
PORT_EX(SetState_FenceMovingVertical, 0, ALL_REGISTERS) { OnFence(gb).enter_climbing(); }
PORT_COVERED(UpdateState_FenceMovingVertical);
PORT_COVERED(SetState_FenceIdling);
PORT_COVERED(UpdateState_FenceIdling);
PORT_COVERED(SetState_FenceMovingHorizontal);
PORT_COVERED(UpdateState_FenceMovingHorizontal);
PORT_COVERED(SetState_FenceSliding);
PORT_COVERED(UpdateState_FenceSliding);
PORT_COVERED(Func_1b168);
PORT_COVERED(Func_1b21a);
PORT_COVERED(Func_1b24f);
PORT_COVERED(Func_1b2c0);
PORT_COVERED(Func_1b302);
PORT_COVERED(Func_1b322);
PORT_COVERED(Func_1b333);
PORT_COVERED(HandleLadderInput);
PORT_COVERED(Func_1b480);
