// The tests' entry points into level/enemies/para_goom.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/para_goom.cpp"
#include "hook.hpp"

using wl3::level::ParaGoom;

PORT_LOCAL_EX(ParaGoomFunc, Func_41439, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_FULL_THROW_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41447, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_FULL_THROW_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Default, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(ParaGoomFunc, Func_414c0, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_414fb, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STANDING_FALL); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41517, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4152f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41567, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41598, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(ParaGoomFunc, Func_416b0, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_416b8, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_416fb, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41723, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41731, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41759, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41767, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4176f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(ParaGoomFunc, Func_417a2, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(ParaGoomFunc, Func_417b1, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(ParaGoomFunc, Func_417cb, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(ParaGoomFunc, Func_417e8, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4181c, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41830, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_5B); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4186f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_5C); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4188b, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_418c4, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41904, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_0D); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41912, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4191c, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41954, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_0B); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4195b, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_0C); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4196c, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_3B); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4197f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_3C); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41992, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4199c, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(ParaGoomFunc, Func_419a6, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_419b0, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_419d5, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_419e8, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_419fb, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41a1f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41a2f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41a53, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41a64, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_12); }
