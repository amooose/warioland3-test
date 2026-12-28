// The tests' entry points into level/bosses/pesce.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/bosses/pesce.cpp"
#include "hook.hpp"

using wl3::level::Pesce;
using wl3::level::PesceHelper;

PORT_LOCAL_EX(PesceFunc, asm_51d76, 0, ALL_REGISTERS) { wl3::level::through_h(gb, wCurObjState); Pesce(gb).knocked(); }
PORT_LOCAL_EX(PesceFunc, asm_51dcb, 0, ALL_REGISTERS) { wl3::level::through_h(gb, wCurObjState); Pesce(gb).swallow(); }
PORT_LOCAL_EX(PesceFunc, asm_51e5d, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Pesce(gb).spit_wait(); }
PORT_LOCAL_EX(PesceFunc, asm_51e6e, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Pesce(gb).spit(); }
PORT_LOCAL_EX(PesceFunc, asm_51e97, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Pesce(gb).sink_wario(); }
PORT_LOCAL_EX(PesceFunc, asm_51efc, 0, ALL_REGISTERS) { Pesce(gb).rising(); }
PORT_LOCAL_EX(PesceFunc, asm_51f46, 0, ALL_REGISTERS) { Pesce(gb).swim(); }
PORT_LOCAL_EX(PesceFunc, asm_51f8a, 0, ALL_REGISTERS) { Pesce(gb).chase(); }
PORT_LOCAL_EX(PesceFunc, asm_52068, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Pesce(gb).turn(); }
PORT_LOCAL_EX(PesceFunc, asm_520c5, 0, ALL_REGISTERS) { Pesce(gb).lunge(); }
PORT_LOCAL_EX(PesceFunc, asm_52108, 0, ALL_REGISTERS) { Pesce(gb).bite(); }
PORT_LOCAL_EX(PesceFunc, asm_52155, 0, ALL_REGISTERS) { Pesce(gb).swim_frameset(); }
