// The tests' entry points into level/enemies/rock.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/rock.cpp"
#include "hook.hpp"

using Rock = wl3::level::Rock;

PORT_LOCAL_EX(RockFunc, Destroy, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(RockFunc, Func_4aa0a, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_SPECIAL_3); }
PORT_LOCAL_EX(RockFunc, Func_4aa26, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(RockFunc, Func_4aa27, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(RockFunc, Func_4aa2f, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(RockFunc, Func_4aa40, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(RockFunc, Func_4aa44, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(RockFunc, Func_4aa53, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(RockFunc, Func_4aa66, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(RockFunc, Func_4aa79, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(RockFunc, Func_4aa83, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(RockFunc, Func_4aa93, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(RockFunc, Func_4aa9d, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(RockFunc, Func_4aaae, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_12); }
PORT_LOCAL_EX(RockFunc, Func_4aabb, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_FULL_THROW_LEFT_START); }
PORT_LOCAL_EX(RockFunc, Func_4aac3, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_FULL_THROW_RIGHT_START); }
PORT_LOCAL_EX(RockFunc, Func_4aacb, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(RockFunc, Func_4aad3, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(RockFunc, Func_4aadb, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(RockFunc, Func_4aae3, 0, ALL_REGISTERS) { Rock(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
