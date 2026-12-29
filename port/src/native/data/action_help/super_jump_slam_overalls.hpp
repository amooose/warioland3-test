// Where the ROM has the data super_jump_slam_overalls uses.
#pragma once

#include "../named.hpp"

namespace wl3::action_help {

namespace frames {
constexpr uint16_t START = ADDR_Frameset_1e6f4d;
}

namespace sprites {
constexpr RomData START = ROM_DATA(OAM_1e6bab);
}

} // namespace wl3::action_help
