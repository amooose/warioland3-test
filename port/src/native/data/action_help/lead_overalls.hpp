// Where the ROM has the data lead_overalls uses.
#pragma once

#include "../named.hpp"

namespace wl3::action_help {

namespace frames {
constexpr uint16_t FALL_OFF = ADDR_Frameset_1e6f66;
constexpr uint16_t FALL_OFF_2 = ADDR_Frameset_1e6b8b;
constexpr uint16_t POUND_FUTAMOGU = ADDR_Frameset_1e6f7d;
constexpr uint16_t FUTAMOGU_CLIMBS = ADDR_Frameset_1e6f6b;
}

namespace sprites {
constexpr RomData FALL_OFF = ROM_DATA(OAM_1e6bab);
constexpr RomData FALL_OFF_2 = ROM_DATA(OAM_1e697c);
}

} // namespace wl3::action_help
