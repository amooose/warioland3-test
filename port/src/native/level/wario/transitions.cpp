#include "transitions.hpp"
#include "climbing.hpp"
#include "crouching.hpp"
#include "holding.hpp"
#include "hurt.hpp"
#include "in_air.hpp"
#include "on_fan.hpp"
#include "on_fire.hpp"
#include "on_foot.hpp"
#include "rolling.hpp"
#include "sand.hpp"
#include "sleeping.hpp"
#include "slipping.hpp"
#include "swimming.hpp"
#include "zombie.hpp"

namespace wl3::level::wario {

void go(GB *gb, const Transition &next)
{
	Routines(gb).in_bank(next.bank, next.addr, [&] { next.enter(gb); });
}

const Transition STAND = TRANSITION(OnFoot(gb).enter_standing(), SetState_Idling);
const Transition CROUCH_OR_SLIDE = TRANSITION(Crouching(gb).enter(), CrouchOrSlide);
const Transition JUMP = TRANSITION(InAir(gb).jump(), StartJump_FromInput);
const Transition JUMP_OUT_OF_SAND = TRANSITION(InAir(gb).jump_out_of_sand(), StartJump_FromSand);
const Transition CROUCH_JUMP = TRANSITION(Crouching(gb).jump(), StartCrouchJump);
const Transition FALL = TRANSITION(InAir(gb).fall(), StartFall);
const Transition CROUCH_FALL = TRANSITION(Crouching(gb).fall(), StartCrouchFall);
const Transition FALL_ROLLING = TRANSITION(Rolling(gb).fall(), Func_1e174);
const Transition CATCH_FIRE = TRANSITION(OnFire(gb).enter_running(), SetState_OnFire);
const Transition DIVE = TRANSITION(Swimming(gb).dive_in(), DiveFromSurface_SkipSplash);
const Transition SUBMERGE = TRANSITION(Swimming(gb).enter_submerged(), SetState_Submerged);
const Transition SLIP_STANDING = TRANSITION(Slipping(gb).enter(), SetState_Slipping);
const Transition SLIP_CROUCHED = TRANSITION(Slipping(gb).enter_crouched(), SetState_CrouchSlipping);
const Transition SLIP_HOLDING = TRANSITION(Slipping(gb).enter_holding(), SetState_GrabSlipping);
const Transition SINK_IN_SAND = TRANSITION(InSand(gb).enter_sinking(), SetState_SandFalling);
const Transition CLIMB_LADDER = TRANSITION(OnLadder(gb).enter_climbing(), SetState_LadderClimbing);
const Transition CLIMB_FENCE = TRANSITION(OnFence(gb).enter_climbing(), SetState_FenceMovingVertical);
const Transition FALL_ASLEEP = TRANSITION(Sleeping(gb).enter(), SetState_Sleeping);
const Transition HOLD_IDLE = TRANSITION(Holding(gb).enter_standing(), SetState_GrabIdling);
const Transition HOLD_JUMP = TRANSITION(Holding(gb).jump(), Func_1ede9);
const Transition HOLD_FALL = TRANSITION(Holding(gb).fall(), Func_1edd3);
const Transition GROUND_POUND = TRANSITION(InAir(gb).pound_ground(), DoGroundPound);
const Transition GROUND_SHAKE = TRANSITION(InAir(gb).shake_the_ground(), DoWarioGroundShake);
const Transition RECOVER_STUNG = TRANSITION(Hurt(gb).lose_transformation_to_sting(), Func_206eb);
const Transition WALK_IF_POSSIBLE_RIGHT = TRANSITION(OnFoot(gb).walk_right_if_possible(), WalkIfPossible_Right);
const Transition WALK_IF_POSSIBLE_LEFT = TRANSITION(OnFoot(gb).walk_left_if_possible(), WalkIfPossible_Left);
const Transition GET_STUNG = TRANSITION(Hurt(gb).enter_stung(), SetState_Stung);
const Transition GET_STUNG_IN_WATER = TRANSITION(Swimming(gb).enter_stung(), SetState_WaterStung);
const Transition CATCH_FIRE_AFRESH = TRANSITION(OnFire(gb).catch_fire(), SetState_OnFire_ResetStateCounter);
const Transition RIDE_FAN = TRANSITION(OnFan(gb).enter_start(), SetState_FanStart);
const Transition ZOMBIE_RECOVERS = TRANSITION(Zombie(gb).enter_recovering(), SetState_ZombieRecovering);
const Transition SHAKEN_OFF_FENCE = TRANSITION(OnFence(gb).enter_shaken_off(), SetState_FenceShakeSliding);
const Transition ANIMATE_WALKING = TRANSITION(OnFoot(gb).animate_walking(), Func_1e6ea);
const Transition AIR_WALK_RIGHT = TRANSITION(InAir(gb).walk_right(), WalkRight);
const Transition AIR_WALK_LEFT = TRANSITION(InAir(gb).walk_left(), WalkLeft);

} // namespace wl3::level::wario
