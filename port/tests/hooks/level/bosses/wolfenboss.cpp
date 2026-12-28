// The tests' entry points into level/bosses/wolfenboss.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/bosses/wolfenboss.cpp"
#include "hook.hpp"

using wl3::level::Wolfenboss;
using wl3::level::WolfenbossHelper;


PORT_EX(Func_56326, 0, ALL_REGISTERS) { WolfenbossHelper(gb).platform_done(); }
