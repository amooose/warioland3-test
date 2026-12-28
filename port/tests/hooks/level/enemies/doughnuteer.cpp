// The tests' entry points into level/enemies/doughnuteer.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/enemies/doughnuteer.cpp"
#include "hook.hpp"

using wl3::level::Doughnuteer;
using wl3::level::Doughnut;

PORT_LOCAL_EX(DoughnuteerFunc, Func_41b58, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41bae, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_2B); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41bdc, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_5B); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41c8b, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_2C); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41cc1, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_5C); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41cdb, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41d1a, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41d36, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41d56, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41e3a, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41e53, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_BUMP_LEFT); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41e7c, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41eae, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_BUMP_RIGHT); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41ed7, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41ef4, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f02, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f1f, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f2d, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f35, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f5d, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f6c, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f86, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f94, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41fa1, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41fbd, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41fe9, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41ff3, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_42020, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_4202a, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_42034, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_4203e, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_42064, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_42077, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_4208a, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_420a6, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_420b6, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_420d2, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_420e3, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_12); }

PORT_EX(DoughnutFunc_Destroy, 0, ALL_REGISTERS) { Doughnut(gb).destroy(); }
PORT_EX(DoughnutFunc, 0, ALL_REGISTERS) { Doughnut(gb).aim(); }
PORT_EX(DoughnutFunc_LeftRight, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Doughnut(gb).fly(); }
