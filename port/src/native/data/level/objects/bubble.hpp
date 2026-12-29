// Where the ROM has the data bubble uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t HOLE_UPDATE = ADDR_BubbleHoleFunc__Update;
constexpr uint16_t RISING = ADDR_BubbleFunc__Update;
constexpr uint16_t BURST = ADDR_BubbleFunc__Burst;

namespace frames {
constexpr uint16_t BUBBLE_2 = ADDR_Frameset_690f4;
constexpr uint16_t SET_BURST = ADDR_Frameset_6910c;
}

} // namespace wl3::level
