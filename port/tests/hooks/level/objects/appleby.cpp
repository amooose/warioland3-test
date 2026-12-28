// The tests' entry points into level/objects/appleby.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/objects/appleby.cpp"
#include "hook.hpp"

using Appleby = wl3::level::Appleby;

PORT_LOCAL_EX(ApplebyFunc, Func_479e0, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Appleby(gb).hidden(); }
PORT_LOCAL_EX(ApplebyFunc, Func_47ab0, 0, ALL_REGISTERS) { wl3::level::through_h(gb, wCurObjState); Appleby(gb).hit(gb->cpu.a); }
PORT_EX(AppleFunc, 0, ALL_REGISTERS) { Appleby(gb).apple(static_cast<uint16_t>(gb->cpu.a << 8 | gb->cpu.b)); }
// the asm tests the Z flag it's entered with (NZ from UpdateObject's
// `or BANK`) where it means var1
PORT_LOCAL_EX(AppleFunc, Update2_Left, 0, ALL_REGISTERS) { Appleby(gb).roll(false, !(gb->cpu.f & FLAG_Z)); }
