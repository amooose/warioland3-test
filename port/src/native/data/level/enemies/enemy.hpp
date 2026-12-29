// Where the ROM has the data enemy uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

namespace tables {
constexpr uint16_t START_PICKED_UP_LEFT = ADDR_Data_601d0;
constexpr uint16_t START_PICKED_UP_NOT_LEFT = ADDR_Data_601f0;
constexpr uint16_t START_PICKED_UP_LEFT_2 = ADDR_Data_601c0;
constexpr uint16_t START_PICKED_UP_NOT_LEFT_2 = ADDR_Data_601e0;
}

} // namespace wl3::level
