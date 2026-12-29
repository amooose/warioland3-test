// Where the ROM has the data haridama uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t INIT = ADDR_HaridamaFunc__Init;
constexpr uint16_t UPDATE = ADDR_HaridamaFunc__Update;
constexpr uint16_t IN_WATER = ADDR_HaridamaFunc__Func_490e8;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_69290;
constexpr uint16_t INIT_2 = ADDR_Frameset_6927f;
constexpr uint16_t CRAWL_RIGHT = ADDR_Frameset_692ce;
constexpr uint16_t CRAWL_LEFT = ADDR_Frameset_692c7;
constexpr uint16_t CRAWL_RIGHT_2 = ADDR_Frameset_692aa;
constexpr uint16_t CRAWL_LEFT_2 = ADDR_Frameset_692a1;
constexpr uint16_t UNCURL_RIGHT = ADDR_Frameset_692c2;
constexpr uint16_t UNCURL_LEFT = ADDR_Frameset_692bd;
constexpr uint16_t HIT_FROM_RIGHT = ADDR_Frameset_692b8;
constexpr uint16_t HIT_FROM_LEFT = ADDR_Frameset_692b3;
constexpr uint16_t UPDATE_RIGHT = ADDR_Frameset_692de;
constexpr uint16_t UPDATE_LEFT = ADDR_Frameset_692d5;
}

} // namespace wl3::level
