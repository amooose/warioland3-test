// Where the ROM has the data bird uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t INIT = ADDR_BirdFunc__Init;
constexpr uint16_t STUNNED = ADDR_BirdFunc__Func_43353;
constexpr uint16_t UPDATE = ADDR_BirdFunc__Update;
constexpr uint16_t BLUE_STUNNED = ADDR_BirdFunc__Func_4340b;
constexpr uint16_t BLUE_RECOVER = ADDR_BirdFunc__Func_43427;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_687e4;
constexpr uint16_t INIT_2 = ADDR_Frameset_687d3;
constexpr uint16_t PERCHED = ADDR_Frameset_687ff;
constexpr uint16_t PERCHED_RIGHT = ADDR_Frameset_687ce;
constexpr uint16_t PERCHED_LEFT = ADDR_Frameset_687c9;
constexpr uint16_t KNOCKED_RIGHT = ADDR_Frameset_687fa;
constexpr uint16_t KNOCKED_LEFT = ADDR_Frameset_687f5;
}

} // namespace wl3::level
