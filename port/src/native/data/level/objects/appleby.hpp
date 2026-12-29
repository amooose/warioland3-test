// Where the ROM has the data appleby uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t UPDATE = ADDR_ApplebyFunc__Update;
constexpr uint16_t ROLL_START_LEFT = ADDR_AppleFunc__Update1_Left;
constexpr uint16_t ROLL_START_RIGHT = ADDR_AppleFunc__Update1_Right;
constexpr uint16_t ROLL_LEFT = ADDR_AppleFunc__Update2_Left;
constexpr uint16_t ROLL_RIGHT = ADDR_AppleFunc__Update2_Right;
constexpr uint16_t BOUNCE_LEFT = ADDR_AppleFunc__Func_47bd3;
constexpr uint16_t BOUNCE_RIGHT = ADDR_AppleFunc__Func_47bd8;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_689e9;
constexpr uint16_t UPDATE = ADDR_Frameset_68a12;
constexpr uint16_t HIDDEN = ADDR_Frameset_68a00;
constexpr uint16_t AIM = ADDR_Frameset_68a1f;
constexpr uint16_t AIM_2 = ADDR_Frameset_68a3a;
constexpr uint16_t HIDE = ADDR_Frameset_68a09;
constexpr uint16_t KNOCKED = ADDR_Frameset_68a63;
}

namespace moves {
constexpr uint16_t ROLL = ADDR_Data_60670;
constexpr uint16_t BOUNCE = ADDR_Data_60040;
}

} // namespace wl3::level
