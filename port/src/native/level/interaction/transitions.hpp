// What an object may do to Wario that isn't a move of his own
#pragma once

#include "../wario/state.hpp"

namespace wl3::level {

#define WARIO_TRANSITION(routine) {BANK_##routine, ADDR_##routine}
inline constexpr wario::Transition BUMP_UP = WARIO_TRANSITION(DoJumpingBump);
inline constexpr wario::Transition BUMP_UP_SILENTLY = WARIO_TRANSITION(DoJumpingBump_NoSFX);
inline constexpr wario::Transition SINK = WARIO_TRANSITION(StartDive);
inline constexpr wario::Transition KNOCK_SWIMMER_BACK = WARIO_TRANSITION(SetState_SwimKnockBack);
inline constexpr wario::Transition DRAG_DOWN = WARIO_TRANSITION(SetState_DraggedDown);

// Already transformed
inline constexpr wario::Transition KNOCK_ZOMBIE_BACK = WARIO_TRANSITION(SetState_ZombieKnockBack);
inline constexpr wario::Transition BUMP_FAT = WARIO_TRANSITION(SetState_FatBumping);
inline constexpr wario::Transition BUMP_SNOWMAN = WARIO_TRANSITION(SetState_SnowmanBumped);
inline constexpr wario::Transition BUMP_BALL_OF_STRING = WARIO_TRANSITION(Func_28bd5);
inline constexpr wario::Transition BUMP_BURNING = WARIO_TRANSITION(Func_2afc5);
inline constexpr wario::Transition BUMP_SKATER = WARIO_TRANSITION(Func_1ec215);
inline constexpr wario::Transition BOUNCE = WARIO_TRANSITION(Func_2a0b2);
inline constexpr wario::Transition FALL_FLAT = WARIO_TRANSITION(SetState_FlatFalling);
inline constexpr wario::Transition STAND_FLAT = WARIO_TRANSITION(SetState_FlatIdling);
inline constexpr wario::Transition LIFT_FLAT = WARIO_TRANSITION(SetState_FlatSquishedLifting);
inline constexpr wario::Transition SHOOT_BALL = WARIO_TRANSITION(SetState_BallShot);

// Transforming him
inline constexpr wario::Transition TURN_INVISIBLE = WARIO_TRANSITION(SetState_TurningInvisible);
inline constexpr wario::Transition BECOME_ZOMBIE = WARIO_TRANSITION(SetState_ZombieIdling);
inline constexpr wario::Transition BECOME_VAMPIRE = WARIO_TRANSITION(SetState_VampireTransforming);
inline constexpr wario::Transition ENTER_BUBBLE = WARIO_TRANSITION(Func_2ac7d);
inline constexpr wario::Transition BECOME_SNOWMAN = WARIO_TRANSITION(SetState_TurningIntoSnowman);
inline constexpr wario::Transition START_SKATING = WARIO_TRANSITION(SetState_IceSkatinStart);
inline constexpr wario::Transition PUFF_UP = WARIO_TRANSITION(SetState_PuffyInflating);
inline constexpr wario::Transition BECOME_BOUNCY = WARIO_TRANSITION(SetState_BouncyStart);
inline constexpr wario::Transition GO_CRAZY = WARIO_TRANSITION(SetState_CrazySpinning);
inline constexpr wario::Transition GO_BLIND = WARIO_TRANSITION(SetState_BlindIdling);
inline constexpr wario::Transition SPLIT_UP = WARIO_TRANSITION(SetState_SplitHit);
inline constexpr wario::Transition RISE_BY_MAGIC = WARIO_TRANSITION(SetState_MagicRising);
inline constexpr wario::Transition BE_LAUNCHED = WARIO_TRANSITION(SetState_Launched);
inline constexpr wario::Transition BE_SWALLOWED = WARIO_TRANSITION(SetState_Swallowed);
inline constexpr wario::Transition SQUASH = WARIO_TRANSITION(SetState_FlatAirborne);
inline constexpr wario::Transition BECOME_BALL = WARIO_TRANSITION(SetState_BallStart);
#undef WARIO_TRANSITION

} // namespace wl3::level
