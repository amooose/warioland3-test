// The tests' entry points into level/enemies/hammer_bot.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/hammer_bot.cpp"
#include "hook.hpp"

using HammerBot = wl3::level::HammerBot;

PORT_LOCAL_EX(HammerBotFunc, Func_44317, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(HammerBotFunc, Func_4434f, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(HammerBotFunc, Func_4438b, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_443a7, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(HammerBotFunc, Func_443bf, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(HammerBotFunc, Func_4446c, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(HammerBotFunc, Func_4448c, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(HammerBotFunc, Func_445c1, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_445c9, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_445f7, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_4461c, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(HammerBotFunc, Func_4462a, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_4464f, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(HammerBotFunc, Func_4465d, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(HammerBotFunc, Func_44665, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(HammerBotFunc, Func_44692, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(HammerBotFunc, Func_446a1, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(HammerBotFunc, Func_446bb, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(HammerBotFunc, Func_446c9, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(HammerBotFunc, Func_446d6, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_44703, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(HammerBotFunc, Func_4472f, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_44739, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_4476b, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_0B); }
PORT_LOCAL_EX(HammerBotFunc, Func_44778, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_0C); }
PORT_LOCAL_EX(HammerBotFunc, Func_4479d, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_3B); }
PORT_LOCAL_EX(HammerBotFunc, Func_447af, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_3C); }
PORT_LOCAL_EX(HammerBotFunc, Func_447c1, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(HammerBotFunc, Func_447cb, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(HammerBotFunc, Func_447d5, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_447f9, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_44839, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_4484c, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_4485f, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(HammerBotFunc, Func_44880, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(HammerBotFunc, Func_44890, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(HammerBotFunc, Func_448b1, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(HammerBotFunc, Func_448c2, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_12); }
