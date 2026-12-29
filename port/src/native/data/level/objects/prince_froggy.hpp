// Where the ROM has the data prince_froggy uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t STUCK = ADDR_PrinceFroggyFunc__Update_Stuck;
constexpr uint16_t SITTING = ADDR_PrinceFroggyFunc__Update_Sitting;
constexpr uint16_t VANISHING = ADDR_PrinceFroggyFunc__Func_44220;

namespace frames {
constexpr uint16_t RED = ADDR_Frameset_68ac6;
constexpr uint16_t HIT = ADDR_Frameset_68ae6;
constexpr uint16_t STUCK = ADDR_Frameset_68add;
constexpr uint16_t STUCK_2 = ADDR_Frameset_68af2;
constexpr uint16_t SITTING = ADDR_Frameset_68ae9;
constexpr uint16_t SIT = ADDR_Frameset_68b01;
}

namespace moves {
constexpr uint16_t VANISHING = ADDR_Data_60040;
}

} // namespace wl3::level
