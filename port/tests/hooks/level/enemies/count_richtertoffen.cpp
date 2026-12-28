// The tests' entry points into level/enemies/count_richtertoffen.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/count_richtertoffen.cpp"
#include "hook.hpp"

using Count = wl3::level::CountRichtertoffen;

PORT_LOCAL_EX(CountRichtertoffenFunc, Default, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(CountRichtertoffenFunc, VanishTouch, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State0b, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_0B); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State0c, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_0C); }
PORT_LOCAL_EX(CountRichtertoffenFunc, Flatten, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_ACTIVATE); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State5a, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(CountRichtertoffenFunc, StandingFallStart, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(CountRichtertoffenFunc, Land, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(CountRichtertoffenFunc, Walk, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(CountRichtertoffenFunc, Bump, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(CountRichtertoffenFunc, JumpRise, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(CountRichtertoffenFunc, JumpFall, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(CountRichtertoffenFunc, FallBounce, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_SPECIAL_3); }
PORT_LOCAL_EX(CountRichtertoffenFunc, StunLeftStart, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(CountRichtertoffenFunc, StunLeft, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(CountRichtertoffenFunc, StunRightStart, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(CountRichtertoffenFunc, StunRight, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State14, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State15, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State0f, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State3f, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State10, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State40, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(CountRichtertoffenFunc, TurnAroundStart, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(CountRichtertoffenFunc, TurnAround, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(CountRichtertoffenFunc, WobbleLeftStart, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(CountRichtertoffenFunc, WobbleRightStart, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State29, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State28, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(CountRichtertoffenFunc, AttackedLeftStart, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(CountRichtertoffenFunc, AttackedRightStart, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(CountRichtertoffenFunc, PickedUpLeftStart, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(CountRichtertoffenFunc, PickedUpRightStart, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State19, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State49, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State18, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State48, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(CountRichtertoffenFunc, State12, 0, ALL_REGISTERS) { Count(gb).run(OBJSTATE_12); }
