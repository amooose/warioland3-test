// Where the ROM has the data futamogu uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t UPDATE = ADDR_FutamoguFunc__Update;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_68319;
constexpr uint16_t UPDATE = ADDR_Frameset_68351;
constexpr uint16_t SET_SHAKE = ADDR_Frameset_68348;
constexpr uint16_t IDLE = ADDR_Frameset_68336;
constexpr uint16_t IDLE_2 = ADDR_Frameset_68343;
}

namespace moves {
constexpr uint16_t FALL_SUPER_JUMP_SLAM = ADDR_Data_60490;
constexpr uint16_t FALL_NOT_SUPER_JUMP_SLAM = ADDR_Data_603f0;
}

} // namespace wl3::level
