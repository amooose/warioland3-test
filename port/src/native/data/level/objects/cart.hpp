// Where the ROM has the data cart uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t WAITING = ADDR_CartFunc__Waiting;
constexpr uint16_t MOVING = ADDR_CartFunc__Moving;
constexpr uint16_t VARIABLE_WAITING = ADDR_CartVariableFunc__Waiting;
constexpr uint16_t VARIABLE_MOVING = ADDR_CartVariableFunc__Moving;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_69199;
constexpr uint16_t VARIABLE = ADDR_Frameset_691bf;
constexpr uint16_t VARIABLE_2 = ADDR_Frameset_691a7;
constexpr uint16_t WAITING = ADDR_Frameset_6919e;
constexpr uint16_t VARIABLE_WAITING_CART_VARIABLE_RIGHT = ADDR_Frameset_691aa;
constexpr uint16_t VARIABLE_WAITING_NOT_CART_VARIABLE_RIGHT = ADDR_Frameset_691b3;
}

} // namespace wl3::level
