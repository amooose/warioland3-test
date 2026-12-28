// What an object may do to Wario that isn't a move of his own
#pragma once

#include "../wario/state.hpp"

namespace wl3::level {

extern const wario::Transition BUMP_UP;
extern const wario::Transition BUMP_UP_SILENTLY;
extern const wario::Transition SINK;
extern const wario::Transition KNOCK_SWIMMER_BACK;
extern const wario::Transition DRAG_DOWN;

// Already transformed
extern const wario::Transition KNOCK_ZOMBIE_BACK;
extern const wario::Transition BUMP_FAT;
extern const wario::Transition BUMP_SNOWMAN;
extern const wario::Transition BUMP_BALL_OF_STRING;
extern const wario::Transition BUMP_BURNING;
extern const wario::Transition BUMP_SKATER;
extern const wario::Transition BOUNCE;
extern const wario::Transition FALL_FLAT;
extern const wario::Transition STAND_FLAT;
extern const wario::Transition LIFT_FLAT;
extern const wario::Transition SHOOT_BALL;

// Transforming him
extern const wario::Transition TURN_INVISIBLE;
extern const wario::Transition BECOME_ZOMBIE;
extern const wario::Transition BECOME_VAMPIRE;
extern const wario::Transition ENTER_BUBBLE;
extern const wario::Transition BECOME_SNOWMAN;
extern const wario::Transition START_SKATING;
extern const wario::Transition PUFF_UP;
extern const wario::Transition BECOME_BOUNCY;
extern const wario::Transition GO_CRAZY;
extern const wario::Transition GO_BLIND;
extern const wario::Transition SPLIT_UP;
extern const wario::Transition RISE_BY_MAGIC;
extern const wario::Transition BE_LAUNCHED;
extern const wario::Transition BE_SWALLOWED;
extern const wario::Transition SQUASH;
extern const wario::Transition BECOME_BALL;

} // namespace wl3::level
