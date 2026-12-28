// The tests' entry points into level/enemies/brrr_bear.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/brrr_bear.cpp"
#include "hook.hpp"

using BrrrBear = wl3::level::BrrrBear;

PORT_LOCAL_EX(BrrrBearFunc, Func_480e7, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(BrrrBearFunc, Func_4811f, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48153, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_4816f, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(BrrrBearFunc, Func_481aa, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(BrrrBearFunc, Func_481ca, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(BrrrBearFunc, Func_482b2, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_482ba, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_482e0, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_482f3, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48301, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48314, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48322, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48326, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48341, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48350, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(BrrrBearFunc, Func_4836a, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48399, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(BrrrBearFunc, Func_483a4, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_483c5, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(BrrrBearFunc, Func_483f5, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_483ff, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48420, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(BrrrBearFunc, Func_4842a, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48434, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48458, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_4848e, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484a1, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484b4, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484c3, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484d3, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484e2, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484f3, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_12); }
PORT_EX(SnowflakeFunc, 0, ALL_REGISTERS) { BrrrBear(gb).snowflake(); }
