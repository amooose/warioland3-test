// Where the ROM has the data pillar_platform uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t RISING = ADDR_PillarPlatformFunc__Func_49cc2;
constexpr uint16_t SINKING = ADDR_PillarPlatformFunc__Func_49cce;
constexpr uint16_t IDLE = ADDR_PillarPlatformFunc__Func_49ce5;

namespace frames {
constexpr uint16_t INIT_DAY_NIGHT = ADDR_Frameset_6975e;
constexpr uint16_t INIT_NOT_DAY_NIGHT = ADDR_Frameset_6975b;
}

} // namespace wl3::level
