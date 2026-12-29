// Where the ROM has the data rail uses.
#pragma once

#include "../named.hpp"

namespace wl3::action_help {

namespace frames {
constexpr uint16_t START = ADDR_Frameset_1feeb4;
constexpr uint16_t START_2 = ADDR_Frameset_1e6fc2;
}

namespace sprites {
constexpr RomData START = ROM_DATA(OAM_1fee05);
constexpr RomData START_2 = ROM_DATA(OAM_1e6f86);
}

} // namespace wl3::action_help
