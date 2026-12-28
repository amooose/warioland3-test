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
		Routines(gb).call_in(BANK_InvalidWarioStateReset, ADDR_InvalidWarioStateReset);
	else if (gb->test.active) // the asm jumps through whatever follows its table
		gb->test.unrealistic = true;
}

} // namespace wl3::level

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
