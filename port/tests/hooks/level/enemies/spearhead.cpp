// The tests' entry points into level/enemies/spearhead.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/spearhead.cpp"
#include "hook.hpp"

using wl3::level::Spearhead;

PORT_LOCAL_EX(SpearheadFunc, FullThrowLeftStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_FULL_THROW_LEFT_START); }
PORT_LOCAL_EX(SpearheadFunc, FullThrowRightStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_FULL_THROW_RIGHT_START); }
PORT_LOCAL_EX(SpearheadFunc, SleepStart, 0, ALL_REGISTERS) { Spearhead(gb).fall_asleep(); }
PORT_LOCAL_EX(SpearheadFunc, Sleep, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(SpearheadFunc, WakeUp, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_SPECIAL_3); }
PORT_LOCAL_EX(SpearheadFunc, Default, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(SpearheadFunc, StandingFallStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(SpearheadFunc, LandWithSting, 0, ALL_REGISTERS) { Spearhead(gb).land_angry(); }
PORT_LOCAL_EX(SpearheadFunc, Angry, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(SpearheadFunc, Land, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(SpearheadFunc, Walk, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(SpearheadFunc, BumpLeftStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(SpearheadFunc, BumpRightStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(SpearheadFunc, StunLeftStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(SpearheadFunc, StunLeft, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(SpearheadFunc, StunRightStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(SpearheadFunc, StunRight, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(SpearheadFunc, State14, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(SpearheadFunc, State15, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(SpearheadFunc, State0f, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(SpearheadFunc, State3f, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(SpearheadFunc, State10, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(SpearheadFunc, State40, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(SpearheadFunc, TurnAroundStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(SpearheadFunc, TurnAround, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(SpearheadFunc, WobbleLeftStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(SpearheadFunc, WobbleRightStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(SpearheadFunc, State0b, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_0B); }
PORT_LOCAL_EX(SpearheadFunc, State0c, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_0C); }
PORT_LOCAL_EX(SpearheadFunc, State3b, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_3B); }
PORT_LOCAL_EX(SpearheadFunc, State3c, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_3C); }
PORT_LOCAL_EX(SpearheadFunc, State29, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(SpearheadFunc, State28, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(SpearheadFunc, AttackedLeftStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(SpearheadFunc, AttackedRightStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(SpearheadFunc, PickedUpLeftStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(SpearheadFunc, PickedUpRightStart, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(SpearheadFunc, State19, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(SpearheadFunc, State49, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(SpearheadFunc, State18, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(SpearheadFunc, State48, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(SpearheadFunc, State12, 0, ALL_REGISTERS) { Spearhead(gb).run(OBJSTATE_12); }
