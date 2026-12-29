// Where the ROM has the data water_drop uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t UPDATE = ADDR_WaterDropFunc__Func_49d83;

namespace frames {
constexpr uint16_t RESET = ADDR_Frameset_69761;
constexpr uint16_t FALL = ADDR_Frameset_69772;
constexpr uint16_t SPLASH = ADDR_Frameset_69775;
}

} // namespace wl3::level
