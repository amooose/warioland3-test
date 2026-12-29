// Where the ROM has the data garlic uses.
#pragma once

#include "../named.hpp"

namespace wl3::action_help {

namespace frames {
constexpr uint16_t START = ADDR_Frameset_1e6b9c;
constexpr uint16_t BREAK_FIRST_BLOCK = ADDR_Frameset_1e6b96;
constexpr uint16_t BREAK_BLOCKS_AGAIN = ADDR_Frameset_1e6ba2;
constexpr uint16_t COUNT_FALLS = ADDR_Frameset_1e6b64;
constexpr uint16_t BLOCKS_BREAK = ADDR_Frameset_1e6b85;
}

namespace sprites {
constexpr RomData START = ROM_DATA(OAM_1e697c);
}

} // namespace wl3::action_help
