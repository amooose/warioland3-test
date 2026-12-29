// Where the ROM has the data head_smash_helmet uses.
#pragma once

#include "../named.hpp"

namespace wl3::action_help {

namespace frames {
constexpr uint16_t STATE = ADDR_Frameset_1e6b67;
constexpr uint16_t STATE_2 = ADDR_Frameset_1e6b6a;
constexpr uint16_t START = ADDR_Frameset_1e6b64;
}

namespace sprites {
constexpr RomData START = ROM_DATA(OAM_1e697c);
}

} // namespace wl3::action_help
