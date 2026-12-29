// Where the ROM has the data zombie uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t INIT = ADDR_ZombieFunc__Init;
constexpr uint16_t UNDERGROUND = ADDR_ZombieFunc__OnUnderground;
constexpr uint16_t START_RISE = ADDR_ZombieFunc__StartRise;
constexpr uint16_t RISING = ADDR_ZombieFunc__Rising;
constexpr uint16_t ON_SURFACE = ADDR_ZombieFunc__OnSurface;
constexpr uint16_t HEADLESS = ADDR_ZombieFunc__Headless;
constexpr uint16_t HEAD_FLICKER = ADDR_ZombieHeadFunc__Flicker;

namespace frames {
constexpr uint16_t START_RISE = ADDR_Frameset_68d9c;
constexpr uint16_t START_RISE_2 = ADDR_Frameset_68d93;
constexpr uint16_t SET_WALKING_RIGHT = ADDR_Frameset_68d8a;
constexpr uint16_t SET_WALKING_LEFT = ADDR_Frameset_68d81;
constexpr uint16_t ON_SURFACE_THROWING = ADDR_Frameset_68d1f;
constexpr uint16_t ON_SURFACE_NOT_THROWING = ADDR_Frameset_68d1a;
constexpr uint16_t WALKING = ADDR_Frameset_68d24;
constexpr uint16_t WALKING_2 = ADDR_Frameset_68dac;
constexpr uint16_t WALKING_3 = ADDR_Frameset_68d2b;
constexpr uint16_t WALKING_4 = ADDR_Frameset_68da5;
constexpr uint16_t HEAD_RIGHT = ADDR_Frameset_68dd5;
constexpr uint16_t HEAD_LEFT = ADDR_Frameset_68dda;
}

namespace tables {
constexpr uint16_t HEAD_RIGHT = ADDR_Data_60560;
constexpr uint16_t HEAD_LEFT = ADDR_Data_605a0;
}

} // namespace wl3::level
