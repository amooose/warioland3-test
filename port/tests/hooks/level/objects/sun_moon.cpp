// The tests' entry points into level/objects/sun_moon.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/objects/sun_moon.cpp"
#include "hook.hpp"

using wl3::level::SunMoon;

PORT_LOCAL_EX(SunFunc, Func_4731e, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).run(0); }
PORT_LOCAL_EX(SunFunc, Func_47378, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).run(1); }
PORT_LOCAL_EX(SunFunc, Func_4739c, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).run(2); }
PORT_LOCAL_EX(SunFunc, Func_47388, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).run(3); }
PORT_LOCAL_EX(SunFunc, Func_473ac, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).run(4); }
PORT_LOCAL_EX(SunFunc, Func_472bb, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).run(5); }
PORT_LOCAL_EX(MoonFunc, Func_4763f, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::MOON_KIND).run(0); }
PORT_LOCAL_EX(MoonFunc, Func_47699, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::MOON_KIND).run(1); }
PORT_LOCAL_EX(MoonFunc, Func_476bd, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::MOON_KIND).run(2); }
PORT_LOCAL_EX(MoonFunc, Func_476a9, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::MOON_KIND).run(3); }
PORT_LOCAL_EX(MoonFunc, Func_476cd, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::MOON_KIND).run(4); }
PORT_LOCAL_EX(MoonFunc, Func_475dc, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::MOON_KIND).run(5); }
// the movers are shared: the kind is unused there
PORT_EX(SunMoon_GeneralMovement, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).follow(); }
PORT_EX(SunMoon_XMovement, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).follow_x(); }
PORT_EX(SunMoon_MoveRight, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).move_x(true); }
PORT_EX(SunMoon_MoveLeft, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).move_x(false); }
PORT_EX(SunMoon_MoveDown, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).move_down_(); }
PORT_EX(SunMoon_MoveUp, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).move_up_(); }
PORT_EX(SunFlameFunc, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::SUN_KIND).shot(REG_BC(gb)); }
PORT_EX(MoonStarFunc, 0, ALL_REGISTERS) { SunMoon(gb, wl3::level::MOON_KIND).shot(REG_BC(gb)); }
