// Where the ROM has the data owl uses.
#pragma once

#include "../named.hpp"

namespace wl3::action_help {

namespace frames {
constexpr uint16_t START = ADDR_Frameset_1fed7c;
}

namespace sprites {
constexpr RomData START = ROM_DATA(OAM_1fddb4);
}

} // namespace wl3::action_help
