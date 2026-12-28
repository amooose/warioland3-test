// The tests' entry points into level/enemies/hebarii.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/hebarii.cpp"
#include "hook.hpp"

using HebariiSpike = wl3::level::HebariiSpike;
using Hebarii = wl3::level::Hebarii;

PORT_LOCAL_EX(HebariiFunc, Vanish, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(HebariiFunc, FallFromCeiling, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(HebariiFunc, Func_4a224, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(HebariiFunc, State0f, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(HebariiFunc, State3f, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(HebariiFunc, Func_4a26d, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(HebariiFunc, Func_4a277, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(HebariiFunc, StunLeftStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(HebariiFunc, StunLeft, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(HebariiFunc, StunRightStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(HebariiFunc, StunRight, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(HebariiFunc, State14, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(HebariiFunc, State15, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(HebariiFunc, PickedUpLeftStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(HebariiFunc, PickedUpRightStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(HebariiFunc, State19, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(HebariiFunc, State49, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(HebariiFunc, State18, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(HebariiFunc, State48, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(HebariiFunc, State12, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_12); }
PORT_LOCAL_EX(HebariiFunc, FullThrowLeftStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_FULL_THROW_LEFT_START); }
PORT_LOCAL_EX(HebariiFunc, FullThrowRightStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_FULL_THROW_RIGHT_START); }
PORT_LOCAL_EX(HebariiFunc, State28, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(HebariiFunc, State29, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(HebariiFunc, AttackedRightStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(HebariiFunc, AttackedLeftStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
