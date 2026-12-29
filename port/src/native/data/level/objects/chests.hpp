// Where the ROM has the data chests uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t CLOSED = ADDR_ChestFunc__Update;
constexpr uint16_t DONE = ADDR_ChestFunc__Ret;
constexpr uint16_t OPENING = ADDR_ChestFunc__Open;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_68000;
constexpr uint16_t CLOSED = ADDR_Frameset_68003;
constexpr uint16_t OPENING = ADDR_Frameset_68060;
}

} // namespace wl3::level
