// The tests' entry points into level/enemies/silky.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/enemies/silky.cpp"
#include "hook.hpp"

using Silky = wl3::level::Silky;

PORT_LOCAL_EX(SilkyFunc, Default, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(SilkyFunc, Func_42dff, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_FULL_THROW_LEFT_START); }
PORT_LOCAL_EX(SilkyFunc, Func_42e1b, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_FULL_THROW_RIGHT_START); }
PORT_LOCAL_EX(SilkyFunc, Func_42e7b, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(SilkyFunc, Func_42e95, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(SilkyFunc, Func_42eca, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(SilkyFunc, Func_42ef8, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(SilkyFunc, Func_42fe5, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(SilkyFunc, Func_4300a, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(SilkyFunc, Func_43018, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(SilkyFunc, Func_4303d, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(SilkyFunc, Func_4304b, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(SilkyFunc, Func_43053, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(SilkyFunc, Func_43083, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(SilkyFunc, Func_430a0, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(SilkyFunc, Func_430ba, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(SilkyFunc, Func_430c8, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(SilkyFunc, Func_430d5, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(SilkyFunc, Func_430f6, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(SilkyFunc, Func_43126, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(SilkyFunc, Func_43130, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(SilkyFunc, Func_43162, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_0B); }
PORT_LOCAL_EX(SilkyFunc, Func_43169, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_0C); }
PORT_LOCAL_EX(SilkyFunc, Func_4317a, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_3B); }
PORT_LOCAL_EX(SilkyFunc, Func_4318d, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_3C); }
PORT_LOCAL_EX(SilkyFunc, Func_431a0, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(SilkyFunc, Func_431aa, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(SilkyFunc, Func_431b4, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(SilkyFunc, Func_431be, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(SilkyFunc, Func_431da, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(SilkyFunc, Func_431ed, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(SilkyFunc, Func_43200, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(SilkyFunc, Func_43221, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(SilkyFunc, Func_43231, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(SilkyFunc, Func_43252, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(SilkyFunc, Func_43263, 0, ALL_REGISTERS) { Silky(gb).run(OBJSTATE_12); }
