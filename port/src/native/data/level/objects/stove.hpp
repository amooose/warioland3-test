// Where the ROM has the data stove uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t UPDATE = ADDR_StoveFunc__Update;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_69615;
constexpr uint16_t UPDATE = ADDR_Frameset_69625;
constexpr uint16_t START_PUSH = ADDR_Frameset_69618;
}

namespace moves {
constexpr uint16_t FALL = ADDR_Data_605e0;
}

} // namespace wl3::level
