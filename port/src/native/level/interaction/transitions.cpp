#include "transitions.hpp"
#include "../wario/ball.hpp"
#include "../wario/ball_of_string.hpp"
#include "../wario/blind.hpp"
#include "../wario/bouncy.hpp"
#include "../wario/crazy.hpp"
#include "../wario/fat.hpp"
#include "../wario/flat.hpp"
#include "../wario/hurt.hpp"
#include "../wario/ice_skating.hpp"
#include "../wario/in_bubble.hpp"
#include "../wario/magic.hpp"
#include "../wario/on_fire.hpp"
#include "../wario/puffy.hpp"
#include "../wario/snowman.hpp"
#include "../wario/split.hpp"
#include "../wario/swallowed.hpp"
#include "../wario/swimming.hpp"
#include "../wario/taken_away.hpp"
#include "../wario/turning_invisible.hpp"
#include "../wario/vampire.hpp"
#include "../wario/zombie.hpp"

namespace wl3::level {

using namespace wario;

const Transition BUMP_UP = TRANSITION(Hurt(gb).bump_up(), DoJumpingBump);
const Transition BUMP_UP_SILENTLY = TRANSITION(Hurt(gb).bump_up_silently(), DoJumpingBump_NoSFX);
const Transition SINK = TRANSITION(Swimming(gb).sink(), StartDive);
const Transition KNOCK_SWIMMER_BACK = TRANSITION(Swimming(gb).enter_knock_back(), SetState_SwimKnockBack);
const Transition DRAG_DOWN = TRANSITION(TakenAway(gb).enter_dragged_down(), SetState_DraggedDown);
const Transition KNOCK_ZOMBIE_BACK = TRANSITION(Zombie(gb).enter_knocked_back(), SetState_ZombieKnockBack);
const Transition BUMP_FAT = TRANSITION(Fat(gb).enter_bumped(), SetState_FatBumping);
const Transition BUMP_SNOWMAN = TRANSITION(Snowman(gb).enter_bumped(), SetState_SnowmanBumped);
const Transition BUMP_BALL_OF_STRING = TRANSITION(BallOfString(gb).bounce_off(), Func_28bd5);
const Transition BUMP_BURNING = TRANSITION(OnFire(gb).bounce_off(), Func_2afc5);
const Transition BUMP_SKATER = TRANSITION(IceSkating(gb).bounce_off(), Func_1ec215);
const Transition BOUNCE = TRANSITION(Bouncy(gb).bounce(), Func_2a0b2);
const Transition FALL_FLAT = TRANSITION(Flat(gb).fall(), SetState_FlatFalling);
const Transition STAND_FLAT = TRANSITION(Flat(gb).enter_standing(), SetState_FlatIdling);
const Transition LIFT_FLAT = TRANSITION(Flat(gb).enter_lifted(), SetState_FlatSquishedLifting);
const Transition SHOOT_BALL = TRANSITION(Ball(gb).enter_shot(), SetState_BallShot);
const Transition TURN_INVISIBLE = TRANSITION(TurningInvisible(gb).enter(), SetState_TurningInvisible);
const Transition BECOME_ZOMBIE = TRANSITION(Zombie(gb).enter_standing(), SetState_ZombieIdling);
const Transition BECOME_VAMPIRE = TRANSITION(Vampire(gb).enter_transforming(), SetState_VampireTransforming);
const Transition ENTER_BUBBLE = TRANSITION(InBubble(gb).enter(), Func_2ac7d);
const Transition BECOME_SNOWMAN = TRANSITION(Snowman(gb).enter_start(), SetState_TurningIntoSnowman);
const Transition START_SKATING = TRANSITION(IceSkating(gb).enter_start(), SetState_IceSkatinStart);
const Transition PUFF_UP = TRANSITION(Puffy(gb).enter_inflating(), SetState_PuffyInflating);
const Transition BECOME_BOUNCY = TRANSITION(Bouncy(gb).enter_start(), SetState_BouncyStart);
const Transition GO_CRAZY = TRANSITION(Crazy(gb).enter_spinning(), SetState_CrazySpinning);
const Transition GO_BLIND = TRANSITION(Blind(gb).enter_standing(), SetState_BlindIdling);
const Transition SPLIT_UP = TRANSITION(Split(gb).enter_hit(), SetState_SplitHit);
const Transition RISE_BY_MAGIC = TRANSITION(Magic(gb).enter_rising(), SetState_MagicRising);
const Transition BE_LAUNCHED = TRANSITION(Swallowed(gb).enter_launched(), SetState_Launched);
const Transition BE_SWALLOWED = TRANSITION(Swallowed(gb).enter(), SetState_Swallowed);
const Transition SQUASH = TRANSITION(Flat(gb).enter_squashed_down(), SetState_FlatAirborne);
const Transition BECOME_BALL = TRANSITION(Ball(gb).enter_start(), SetState_BallStart);

} // namespace wl3::level
