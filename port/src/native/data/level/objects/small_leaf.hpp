// Where the ROM has the data small_leaf uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t REGROWN = ADDR_SmallLeafFunc__Update4;
constexpr uint16_t IDLE = ADDR_SmallLeafFunc__Update1;
constexpr uint16_t WILTING = ADDR_SmallLeafFunc__Update2;
constexpr uint16_t GONE = ADDR_SmallLeafFunc__Update3;

namespace frames {
constexpr uint16_t RESET = ADDR_Frameset_68a9f;
constexpr uint16_t IDLE = ADDR_Frameset_68aa8;
constexpr uint16_t GONE = ADDR_Frameset_68abb;
}

} // namespace wl3::level
