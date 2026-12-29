// Where the ROM has the data high_jump_boots uses.
#pragma once

#include "../named.hpp"

namespace wl3::action_help {

namespace frames {
constexpr uint16_t START = ADDR_Frameset_1e6b99;
}

namespace sprites {
constexpr RomData START = ROM_DATA(OAM_1e697c);
}

} // namespace wl3::action_help
