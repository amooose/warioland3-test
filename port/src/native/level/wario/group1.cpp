// Wario's states, the first group (src/engine/level/wario_states_1.asm),
// as himself: which class updates each state, the update every frame that
// leads to all four groups, and the original's routines by name, for the
// callers elsewhere and for the tests.
#include "../frame.hpp"
#include "attacking.hpp"
#include "crouching.hpp"
#include "entering.hpp"
#include "holding.hpp"
#include "hurt.hpp"
#include "in_air.hpp"
#include "on_foot.hpp"
#include "rolling.hpp"
#include "swimming.hpp"

namespace wl3::level {

using namespace wario;

namespace {

void update_wario_states_group1(GB *gb, uint8_t state)
{
	switch (state) {
	case WST_IDLING: OnFoot(gb).update_standing(); return;
	case WST_WALKING: OnFoot(gb).update_walking(); return;
	case WST_TURNING: OnFoot(gb).update_turning(); return;

	case WST_AIRBORNE: InAir(gb).update(); return;
	case WST_LANDING: InAir(gb).update_landing(); return;
	case WST_SMASH_ATTACKING: InAir(gb).update_smashing(); return;

	case WST_ATTACKING: Attacking(gb).update(); return;
	case WST_ATTACKING_AIRBORNE: Attacking(gb).update_airborne(); return;

	case WST_CROUCHING: Crouching(gb).update(); return;
	case WST_CROUCH_WALKING: Crouching(gb).update_walking(); return;
	case WST_CROUCH_AIRBORNE: Crouching(gb).update_airborne(); return;
	case WST_CROUCH_SLIDING: Crouching(gb).update_sliding(); return;

	case WST_SLIDING: Rolling(gb).update_sliding(); return;
	case WST_ROLLING: Rolling(gb).update(); return;
	case WST_ROLLING_AIRBORNE: Rolling(gb).update_airborne(); return;

	case WST_DIVING: Swimming(gb).update_diving(); return;
	case WST_SUBMERGED: Swimming(gb).update_submerged(); return;
	case WST_WATER_SURFACE_IDLING: Swimming(gb).update_on_surface(); return;
	case WST_WATER_SURFACE_MOVING: Swimming(gb).update_moving_on_surface(); return;
	case WST_TRYING_SUBMERGE: Swimming(gb).update_trying_to_submerge(); return;
	case WST_UNDERWATER_THRUSTING: Swimming(gb).update_thrusting(); return;
	case WST_SWIM_KNOCK_BACK: Swimming(gb).update_knock_back(); return;
	case WST_WATER_STUNG: Swimming(gb).update_stung(); return;

	case WST_PICKING_UP: Holding(gb).update_picking_up(); return;
	case WST_GRAB_IDLING: Holding(gb).update_standing(); return;
	case WST_GRAB_WALKING: Holding(gb).update_walking(); return;
	case WST_GRAB_AIRBORNE: Holding(gb).update_airborne(); return;
	case WST_GRAB_SMASH_ATTACKING: Holding(gb).update_smashing(); return;
	case WST_THROW_CHARGING: Holding(gb).update_charging(); return;
	case WST_THROW_FULLY_CHARGED: Holding(gb).update_charged(); return;
	case WST_THROWING: Holding(gb).update_throwing(); return;
	case WST_THROWING_AIRBORNE: Holding(gb).update_throwing_airborne(); return;

	case WST_BUMPING: Hurt(gb).update_bumping(); return;
	case WST_ENEMY_BUMPING: Hurt(gb).update_bumping_enemy(); return;
	case WST_STUNG: Hurt(gb).update_stung(); return;
	case WST_STUNG_RECOVERY: Hurt(gb).update_recovering_from_sting(); return;
	case WST_PICKED_UP: Hurt(gb).update_picked_up(); return;
	case WST_GROUND_SHAKE_STUNNED: Hurt(gb).update_stunned(); return;

	case WST_ENTERING_DOOR: Entering(gb).update_door(); return;
	case WST_PIPE_GOING_DOWN: Entering(gb).update_pipe_down(); return;
	case WST_PIPE_GOING_UP: Entering(gb).update_pipe_up(); return;
	}
	if (state <= WST_TELEPORTING) // the unused states
		home::reset(gb);
	else if (gb->test.active) // the asm jumps through whatever follows its table
		gb->test.unrealistic = true;
}

} // namespace

void update_wario_states(GB *gb)
{
	Memory mem(gb);
	if (mem.coin_cooldown())
		mem.coin_cooldown() = static_cast<uint8_t>(mem.coin_cooldown() - 1);
	Hurt(gb).update_ground_shake();
	Hurt(gb).update_invincibility();

	const uint8_t state = mem.wario_state();
	Routines routines(gb);
	if (state < WARIO_STATES_GROUP_1)
		update_wario_states_group1(gb, state);
	else if (state < WARIO_STATES_GROUP_2)
		routines.in_bank(BANK_UpdateWarioStates_Group2, ADDR_UpdateWarioStates_Group2,
			[&] { update_wario_states_group2(gb); });
	else if (state < WARIO_STATES_GROUP_3)
		routines.in_bank(BANK_UpdateWarioStates_Group3, ADDR_UpdateWarioStates_Group3,
			[&] { update_wario_states_group3(gb); });
	else
		routines.in_bank(BANK_UpdateWarioStates_Group4, ADDR_UpdateWarioStates_Group4,
			[&] { update_wario_states_group4(gb); });
}

} // namespace wl3::level

using namespace wl3::level;
using namespace wl3::level::wario;

// Every caller of these reads no register after them (the asm liveness
// check): they clobber them all.
PORT_EX(Func_1e6ea, 0, ALL_REGISTERS) { OnFoot(gb).animate_walking(); }
PORT_COVERED(SetState_Turning);
PORT_COVERED(SetState_Attacking);
PORT_COVERED(SetState_Walking);
PORT_COVERED(SetState_Airborne);
PORT_COVERED(SetState_Diving);
PORT_EX(SetState_Submerged, 0, ALL_REGISTERS) { Swimming(gb).enter_submerged(); }
PORT_COVERED(SetState_WaterSurfaceIdling);
PORT_COVERED(SetState_Sliding);
PORT_COVERED(SetState_RollingAirborne);
PORT_COVERED(SetState_CrouchWalking);
PORT_COVERED(SetState_CrouchAirborne);
PORT_COVERED(Func_1f6c2);
PORT_COVERED(HandleWaterSurfaceFloatingMovement);
PORT_COVERED(StartJump);
PORT_COVERED(SetState_Walking_ResetWalkVel);
PORT_EX(CrouchOrSlide, 0, ALL_REGISTERS) { Crouching(gb).enter(); }
PORT_EX(StartCrouchFall, 0, ALL_REGISTERS) { Crouching(gb).fall(); }
PORT_EX(StartCrouchJump, 0, ALL_REGISTERS) { Crouching(gb).jump(); }
PORT_COVERED(StartFall_SkipResetJumpUpwards);
PORT_EX(StartJump_FromInput, 0, ALL_REGISTERS) { InAir(gb).jump(); }
PORT_EX(DiveFromSurface_SkipSplash, 0, ALL_REGISTERS) { Swimming(gb).dive_in(); }
PORT_COVERED(SurfaceFromUnderwater);
PORT_EX(StartFall, 0, ALL_REGISTERS) { InAir(gb).fall(); }
PORT_COVERED(StartJump_FromWaterSurface);
PORT_EX(StartJump_FromSand, 0, ALL_REGISTERS) { InAir(gb).jump_out_of_sand(); }
PORT_COVERED(DiveFromSurface);
PORT_COVERED(SetState_TryingSubmerge);
PORT_COVERED(UpdateState_TryingSubmerge);
PORT_COVERED(Func_1e1e3);
PORT_COVERED(HandleInput_Idling);
PORT_EX(Func_1e174, 0, ALL_REGISTERS) { Rolling(gb).fall(); }
PORT_EX(Func_1f863, 0, ALL_REGISTERS) { Swimming(gb).rise(REG_DE(gb)); } // de = the index
PORT_COVERED(SetState_Throwing);
PORT_COVERED(Func_1f3a7);
PORT_COVERED(SetState_SmashAttacking);
PORT_COVERED(SetState_LadderShakeStunned);
PORT_EX(StartDive, 0, ALL_REGISTERS) { Swimming(gb).sink(); }
PORT_COVERED(UpdateState_Idling);
PORT_COVERED(SetState_ThrowingAirborne);
PORT_COVERED(SetState_WaterSurfaceMoving);
PORT_COVERED(SetState_Rolling);
PORT_EX(SetState_SwimKnockBack, 0, ALL_REGISTERS) { Swimming(gb).enter_knock_back(); }
PORT_COVERED(SetState_ThrowCharging);
PORT_COVERED(SetState_CrouchSliding);
PORT_COVERED(UpdateState_PickedUp);
PORT_COVERED(SetState_UnderwaterThrusting);
PORT_COVERED(StartUpwardsUnderwaterThrusting);
PORT_COVERED(SetState_SwimKnockBack_SwitchDirection);
PORT_COVERED(StartUnderwaterThrusting);
PORT_COVERED(Func_1de3f);
PORT_EX(DoGroundPound, 0, ALL_REGISTERS) { InAir(gb).pound_ground(); }
PORT_EX(DoWarioGroundShake, 0, ALL_REGISTERS) { InAir(gb).shake_the_ground(); }
PORT_COVERED(HandleGroundShake);
PORT_EX(SetState_Idling, 0, ALL_REGISTERS) { OnFoot(gb).enter_standing(); }
PORT_EX(WalkIfPossible_Right, 0, ALL_REGISTERS) { OnFoot(gb).walk_right_if_possible(); }
PORT_EX(WalkIfPossible_Left, 0, ALL_REGISTERS) { OnFoot(gb).walk_left_if_possible(); }
PORT_COVERED(Func_1ec19);
PORT_COVERED(Func_1ec4b);
PORT_COVERED(HandleWaterSurfaceInput);
PORT_COVERED(HandleBumpMovement);
PORT_COVERED(SetState_Bumping);
PORT_COVERED(HandleDivingHorizontalMovement);
PORT_COVERED(DoHardLand);
PORT_COVERED(HandleInvincibility);
PORT_COVERED(DoSoftLand);
PORT_EX(WalkRight, 0, ALL_REGISTERS) { InAir(gb).walk_right(); }
PORT_EX(WalkLeft, 0, ALL_REGISTERS) { InAir(gb).walk_left(); }
PORT_COVERED(DoBumpOrJumpingBump);
PORT_EX(DoJumpingBump_NoSFX, 0, ALL_REGISTERS) { Hurt(gb).bump_up_silently(); }
PORT_COVERED(UpdateState_Turning);
PORT_COVERED(Func_1eb46);
PORT_COVERED(UpdateState_Diving);
PORT_COVERED(Func_1f825);
PORT_COVERED(UpdateState_StungRecovery);
PORT_COVERED(UpdateState_PipeGoingDown);
PORT_COVERED(UpdateState_PipeGoingUp);
PORT_COVERED(UpdateState_Landing);
PORT_COVERED(HandleInput_Walking);
PORT_COVERED(Func_1ec6c);
PORT_EX(SetState_GrabIdling, 0, ALL_REGISTERS) { Holding(gb).enter_standing(); }
PORT_COVERED(DoBumpWithBigBackOffset);
PORT_COVERED(DoBumpWithSmallBackOffset);
PORT_EX(DoJumpingBump, 0, ALL_REGISTERS) { Hurt(gb).bump_up(); }
PORT_COVERED(UpdateState_Crouching);
PORT_COVERED(UpdateState_Bumping);
PORT_COVERED(UpdateState_Stung);
PORT_COVERED(UpdateState_EnemyBumping);
PORT_COVERED(UpdateState_EnteringDoor);
PORT_COVERED(ApplyLastWaterCurrentMovement);
PORT_COVERED(HandleInput_Airborne);
PORT_COVERED(UpdateState_SmashAttacking);
PORT_COVERED(UpdateState_Throwing);
PORT_COVERED(UpdateState_ThrowingAirborne);
PORT_COVERED(Func_1dd78);
PORT_COVERED(UpdateState_SwimKnockBack);
PORT_COVERED(UpdateState_WaterStung);
PORT_COVERED(Func_1f310);
PORT_COVERED(Func_1f3d9);
PORT_COVERED(ApplyWaterCurrentMovement);
PORT_COVERED(HandleAttackingAirborneMovement);
PORT_COVERED(UpdateState_Walking);
PORT_COVERED(UpdateState_Airborne);
PORT_COVERED(UpdateState_CrouchWalking);
PORT_COVERED(UpdateState_CrouchAirborne);
PORT_COVERED(UpdateState_Sliding);
PORT_COVERED(UpdateState_Rolling);
PORT_COVERED(UpdateState_RollingAirborne);
PORT_COVERED(UpdateState_PickingUp);
PORT_COVERED(UpdateState_ThrowCharging);
PORT_COVERED(UpdateState_ThrowFullyCharged);
PORT_COVERED(UpdateState_GrabSmashAttacking);
PORT_COVERED(UpdateState_GroundShakeStunned);
PORT_COVERED(UpdateState_CrouchSliding);
PORT_COVERED(UpdateState_GrabAirborne);
PORT_COVERED(Func_1f357);
PORT_COVERED(HandleUnderwaterThrustingInput);
PORT_COVERED(UpdateState_AttackingAirborne);
PORT_COVERED(UpdateState_WaterSurfaceIdling);
PORT_COVERED(UpdateState_WaterSurfaceMoving);
PORT_COVERED(UpdateState_UnderwaterThrusting);
PORT_COVERED(SetState_GrabAirborne);
PORT_COVERED(Func_1f24c);
PORT_COVERED(SetState_AttackingAirborne);
PORT_EX(Func_1edd3, 0, ALL_REGISTERS) { Holding(gb).fall(); }
PORT_EX(Func_1ede9, 0, ALL_REGISTERS) { Holding(gb).jump(); }
PORT_COVERED(Func_1f1a9);
PORT_COVERED(StartFallingAirborneAttack);
PORT_COVERED(StartJumpingAirborneAttack);
PORT_COVERED(UpdateState_Submerged);
PORT_COVERED(Func_1ee88);
PORT_COVERED(Func_1eefc);
PORT_COVERED(HandleInput_Attacking);
PORT_COVERED(UpdateState_GrabIdling);
PORT_COVERED(UpdateState_GrabWalking);
PORT_COVERED(UpdateState_Attacking);
PORT_EX(UpdateWarioStates_Group1, 0, ALL_REGISTERS) { update_wario_states_group1(gb, gb->cpu.a); }
// update_level farcalls it and reloads every register it uses after
PORT_EX(UpdateWarioStates, 0, ALL_REGISTERS) { update_wario_states(gb); }
