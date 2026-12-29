// Where the ROM has the data robo_mouse uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

namespace frames {
constexpr uint16_t RUN_TURNING_RIGHT = ADDR_Frameset_691de;
constexpr uint16_t RUN_NOT_TURNING_RIGHT = ADDR_Frameset_69220;
constexpr uint16_t RUN_RIGHT = ADDR_Frameset_691fb;
constexpr uint16_t RUN_LEFT = ADDR_Frameset_69200;
constexpr uint16_t WALK_RIGHT = ADDR_Frameset_691e5;
constexpr uint16_t WALK_LEFT = ADDR_Frameset_69213;
constexpr uint16_t RECOVER_LEFT = ADDR_Frameset_691f2;
constexpr uint16_t RECOVER_NOT_LEFT = ADDR_Frameset_69227;
constexpr uint16_t POUNDED_RIGHT = ADDR_Frameset_69205;
constexpr uint16_t POUNDED_LEFT = ADDR_Frameset_6920c;
}

} // namespace wl3::level
