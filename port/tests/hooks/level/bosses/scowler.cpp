// The tests' entry points into level/bosses/scowler.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/bosses/scowler.cpp"
#include "hook.hpp"

using wl3::level::Scowler;
using wl3::level::ScowlerHelper;

PORT_LOCAL_EX(ScowlerFunc, Func_5469d, 0, ALL_REGISTERS) { Scowler(gb).down(true); }
PORT_LOCAL_EX(ScowlerFunc, Func_546bd, 0, ALL_REGISTERS) { Scowler(gb).up(true); }
PORT_EX(Func_54c07, 0, ALL_REGISTERS) { Scowler(gb).flashes(); }
PORT_EX(WriteScowlerOBPals, 0, ALL_REGISTERS) { Scowler(gb).ob_pals(REG_HL(gb)); }
PORT_EX(WriteScowlerBGPals, 0, ALL_REGISTERS) { Scowler(gb).bg_pals(REG_HL(gb)); }

PORT_EX(InkFunc, 0, ALL_REGISTERS) { ScowlerHelper(gb).ink(false); }
