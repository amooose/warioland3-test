// Where the ROM has the data togeba uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t RESET = ADDR_TogebaFunc__Func_48d9b;
constexpr uint16_t IDLE = ADDR_TogebaFunc__Func_48db7;
constexpr uint16_t FLIPPED = ADDR_TogebaFunc__Func_48e02;
constexpr uint16_t RIGHTING = ADDR_TogebaFunc__Func_48e3e;
constexpr uint16_t SINKING = ADDR_TogebaFunc__Func_48e46;
constexpr uint16_t RISING = ADDR_TogebaFunc__Func_48ecc;

namespace frames {
constexpr uint16_t RESET = ADDR_Frameset_69230;
constexpr uint16_t IDLE = ADDR_Frameset_69256;
constexpr uint16_t IDLE_2 = ADDR_Frameset_6924b;
constexpr uint16_t FLIPPED = ADDR_Frameset_69263;
constexpr uint16_t RIGHT_ITSELF = ADDR_Frameset_69275;
constexpr uint16_t SINKING = ADDR_Frameset_6926c;
constexpr uint16_t SINKING_2 = ADDR_Frameset_6927c;
}

namespace moves {
constexpr uint16_t FLIPPED = ADDR_Data_60760;
}

} // namespace wl3::level
