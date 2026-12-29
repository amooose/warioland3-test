// Where the ROM has the data pneumo uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t UPDATE = ADDR_PneumoFunc__Update;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_68c5c;
constexpr uint16_t KNOCKED = ADDR_Frameset_68c89;
constexpr uint16_t HOPPING = ADDR_Frameset_68c7f;
constexpr uint16_t HOPPING_2 = ADDR_Frameset_68c84;
constexpr uint16_t INFLATE = ADDR_Frameset_68c8e;
}

namespace tables {
constexpr uint16_t HOPPING = ADDR_Data_44000;
}

namespace moves {
constexpr uint16_t INFLATED = ADDR_Data_60600;
}

} // namespace wl3::level
