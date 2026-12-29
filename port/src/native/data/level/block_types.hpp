// Where the ROM has the data block_types uses.
#pragma once

#include "../named.hpp"

namespace wl3::level {

namespace sprites {
constexpr RomData STAND_FACING_AWAY = ROM_DATA(OAM_14a82);
constexpr uint8_t STAND_FACING_AWAY_2 = BANK_OAM_14000;
}

namespace frames {
constexpr uint16_t PIPE = ADDR_Frameset_14cf6;
constexpr uint16_t DOOR_DIRECTION = ADDR_Frameset_14d10;
constexpr uint16_t DOOR_NOT_DIRECTION = ADDR_Frameset_14d0b;
}

} // namespace wl3::level
