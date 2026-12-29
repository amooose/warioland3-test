// Where the ROM has the data slipping uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level::wario {

namespace frames {
constexpr uint16_t TURN_AGAINST_SLIDE_PHASE = ADDR_Frameset_149c5;
constexpr uint16_t TURN_AGAINST_SLIDE_NOT_PHASE = ADDR_Frameset_149b4;
constexpr uint16_t TURN_AGAINST_SLIDE_DIRECTION_LEFT = ADDR_Frameset_14cc5;
constexpr uint16_t TURN_AGAINST_SLIDE_NOT_DIRECTION_LEFT = ADDR_Frameset_14cbe;
constexpr uint16_t CROUCH_DIRECTION_RIGHT = ADDR_Frameset_14a3b;
constexpr uint16_t CROUCH_NOT_DIRECTION_RIGHT = ADDR_Frameset_14a38;
}

} // namespace wl3::level::wario
