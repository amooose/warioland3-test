// The tests' entry points into level/bosses/omodonmeka.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/bosses/omodonmeka.cpp"
#include "hook.hpp"

using wl3::level::Omodonmeka;

PORT_LOCAL_EX(OmodonmekaFunc, Func_42199, 0, ALL_REGISTERS) { wl3::level::through_h(gb, wCurObjState); Omodonmeka(gb).got_on(); }
PORT_LOCAL_EX(OmodonmekaFunc, Func_42261, 0, ALL_REGISTERS) { Omodonmeka(gb).run(wl3::level::CARRY_WAIT); }
PORT_LOCAL_EX(OmodonmekaFunc, Func_42291, 0, ALL_REGISTERS) { Omodonmeka(gb).run(wl3::level::CARRY_UP); }
PORT_LOCAL_EX(OmodonmekaFunc, Func_422fc, 0, ALL_REGISTERS) { Omodonmeka(gb).run(wl3::level::CARRY_HOVER); }
PORT_LOCAL_EX(OmodonmekaFunc, Func_42321, 0, ALL_REGISTERS) { Omodonmeka(gb).run(wl3::level::HOVER); }
PORT_LOCAL_EX(OmodonmekaFunc, Func_42369, 0, ALL_REGISTERS) { Omodonmeka(gb).run(wl3::level::MOUTH_OPEN); }
PORT_LOCAL_EX(OmodonmekaFunc, Func_423e1, 0, ALL_REGISTERS) { Omodonmeka(gb).run(wl3::level::FALL_BACK); }
PORT_LOCAL_EX(OmodonmekaFunc, Func_42420, 0, ALL_REGISTERS) { Omodonmeka(gb).run(wl3::level::RISE_BACK); }
PORT_LOCAL_EX(OmodonmekaFunc, Func_42432, 0, ALL_REGISTERS) { Omodonmeka(gb).run(wl3::level::START_HOVER); }
PORT_LOCAL_EX(OmodonmekaFunc, Func_4244c, 0, ALL_REGISTERS) { Omodonmeka(gb).run(wl3::level::KNOCKED); }
PORT_LOCAL_EX(OmodonmekaWithOmodonFunc, Func_42535, 0, ALL_REGISTERS) { Omodonmeka(gb).run_owo(wl3::level::WAIT_STEP); }
PORT_LOCAL_EX(OmodonmekaWithOmodonFunc, Func_42554, 0, ALL_REGISTERS) { Omodonmeka(gb).run_owo(wl3::level::STEPPED); }
PORT_LOCAL_EX(OmodonmekaWithOmodonFunc, Func_42559, 0, ALL_REGISTERS) { Omodonmeka(gb).run_owo(wl3::level::SWALLOW); }
PORT_LOCAL_EX(OmodonmekaWithOmodonFunc, Func_4256c, 0, ALL_REGISTERS) { Omodonmeka(gb).run_owo(wl3::level::HAND_OVER); }
PORT_LOCAL_EX(OmodonmekaWithOmodonFunc, Func_426ee, 0, ALL_REGISTERS) { Omodonmeka(gb).run_owo(wl3::level::RISE); }
PORT_EX(Func_42725, 0, ALL_REGISTERS) { Omodonmeka(gb).bob(); }
PORT_EX(Func_42754, 0, ALL_REGISTERS) { Omodonmeka(gb).block(); }
PORT_EX(Func_42767, 0, ALL_REGISTERS) { Omodonmeka(gb).omodon_idle(); }
PORT_LOCAL_EX(Func_42767, asm_4277f, 0, ALL_REGISTERS) { Omodonmeka(gb).omodon_fall(); }
PORT_LOCAL_EX(Func_4279c, Func_42894, 0, ALL_REGISTERS) { Omodonmeka(gb).owner_stepped(); }
PORT_LOCAL_EX(Func_4279c, Func_42935, 0, ALL_REGISTERS) { Omodonmeka(gb).find_owner_state(); }
