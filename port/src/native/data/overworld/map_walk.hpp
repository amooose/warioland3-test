// Where the ROM has the data map_walk uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

namespace code {
constexpr uint16_t WALK_OUT = ADDR_Func_811cf;
constexpr uint8_t MAP_WALK = BANK_Func_80e89;
}

namespace sprites {
constexpr uint16_t SET_WARIO_X05 = ADDR_OAM_aa329;
constexpr uint16_t SET_WARIO_NOT_X05 = ADDR_OAM_aa0cf;
}

} // namespace wl3::overworld
