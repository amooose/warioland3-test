// Where the ROM has the data kushimushi uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t VERTICAL = ADDR_KushimushiVerticalFunc__Update;
constexpr uint16_t HORIZONTAL = ADDR_KushimushiVerticalFunc__Func_42acf;

namespace frames {
constexpr uint16_t VERTICAL = ADDR_Frameset_6861b;
constexpr uint16_t HORIZONTAL = ADDR_Frameset_68611;
constexpr uint16_t KNOCKED = ADDR_Frameset_68698;
constexpr uint16_t UPDATE_VAR1 = ADDR_Frameset_68620;
constexpr uint16_t UPDATE_NOT_VAR1 = ADDR_Frameset_68625;
constexpr uint16_t UPDATE_VAR1_2 = ADDR_Frameset_6862a;
constexpr uint16_t UPDATE_NOT_VAR1_2 = ADDR_Frameset_6862f;
}

} // namespace wl3::level
