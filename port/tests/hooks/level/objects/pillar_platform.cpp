// The tests' entry points into level/objects/pillar_platform.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/pillar_platform.cpp"
#include "hook.hpp"

using PillarPlatform = wl3::level::PillarPlatform;

PORT_EX(PillarPlatformFunc, 0, ALL_REGISTERS) { PillarPlatform(gb).init(gb->cpu.b); }
PORT_LOCAL_EX(PillarPlatformFunc, Func_49d43, 0, ALL_REGISTERS)
{
	if (gb->test.active && (gb->cpu.a || gb->cpu.b)) // from another slot
		gb->test.unrealistic = true;
	PillarPlatform(gb).push_neighbours(gb->cpu.c, gb->cpu.e);
}
