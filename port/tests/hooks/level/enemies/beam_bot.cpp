// The tests' entry points into level/enemies/beam_bot.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/beam_bot.cpp"
#include "hook.hpp"

using BeamBot = wl3::level::BeamBot;

PORT_LOCAL_EX(BeamBotFunc, Func_46691, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(BeamBotFunc, Func_466cb, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_466e7, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(BeamBotFunc, Func_4672c, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(BeamBotFunc, Func_46748, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(BeamBotFunc, Func_46769, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(BeamBotFunc, Func_46874, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_4687c, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_468aa, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_468cf, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(BeamBotFunc, Func_468dd, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46902, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(BeamBotFunc, Func_46910, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(BeamBotFunc, Func_46918, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(BeamBotFunc, Func_46945, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(BeamBotFunc, Func_46954, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(BeamBotFunc, Func_4696e, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(BeamBotFunc, Func_4697c, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(BeamBotFunc, Func_46989, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_469b2, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(BeamBotFunc, Func_469e2, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_469ec, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a1e, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a28, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a32, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a3c, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a62, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a75, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(BeamBotFunc, Func_46a88, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(BeamBotFunc, Func_46aa9, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(BeamBotFunc, Func_46ab9, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(BeamBotFunc, Func_46ada, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(BeamBotFunc, Func_46aeb, 0, ALL_REGISTERS) { BeamBot(gb).run(OBJSTATE_12); }
PORT_EX(BeamFunc, 0, ALL_REGISTERS) { BeamBot(gb).beam_move(REG_BC(gb)); }
