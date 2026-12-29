// Where the ROM has the data owl uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t SLEEP = ADDR_OwlFunc__Sleep;
constexpr uint16_t WAKE_UP = ADDR_OwlFunc__WakeUp;
constexpr uint16_t FLY_UPWARDS = ADDR_OwlFunc__FlyUpwards;
constexpr uint16_t FLYING = ADDR_OwlFunc__Func_492b4;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_692e7;
constexpr uint16_t START_FLYING_UPWARDS = ADDR_Frameset_69335;
constexpr uint16_t SLEEP = ADDR_Frameset_69318;
constexpr uint16_t TURN_TO_RIGHT = ADDR_Frameset_69377;
constexpr uint16_t TURN_TO_LEFT = ADDR_Frameset_6936c;
}

} // namespace wl3::level
