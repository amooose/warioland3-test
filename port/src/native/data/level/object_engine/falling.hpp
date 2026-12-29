// Where the ROM has the data falling uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

namespace tables {
constexpr uint16_t FALL_WOBBLING = ADDR_Data_60040;
constexpr uint16_t FALL_WOBBLING_2 = ADDR_Data_60060;
constexpr uint16_t RISE = ADDR_Data_602a0;
constexpr uint16_t RISE_2 = ADDR_Data_602b0;
constexpr uint16_t FLY_IN_ARC = ADDR_Data_60180;
constexpr uint16_t FLY_IN_ARC_2 = ADDR_Data_601a0;
}

namespace sprites {
constexpr uint16_t BECOME_STARS = ADDR_OAM_18c000;
}

namespace frames {
constexpr uint16_t BECOME_STARS = ADDR_Frameset_680c5;
}

namespace code {
constexpr uint16_t VANISH_FOR_GOOD = ADDR_Func_4c860;
}

} // namespace wl3::level
