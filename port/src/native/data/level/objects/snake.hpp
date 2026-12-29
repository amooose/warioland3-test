// Where the ROM has the data snake uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t INIT = ADDR_SnakeFunc__Init;
constexpr uint16_t UPDATE = ADDR_SnakeFunc__Update;
constexpr uint16_t FIRE_UPDATE = ADDR_SnakeFireFunc__Update;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_6881d;
constexpr uint16_t INIT_2 = ADDR_Frameset_68804;
constexpr uint16_t LOOKING_RIGHT = ADDR_Frameset_688c6;
constexpr uint16_t LOOKING_LEFT = ADDR_Frameset_68852;
constexpr uint16_t OPENING_RIGHT = ADDR_Frameset_688e3;
constexpr uint16_t OPENING_LEFT = ADDR_Frameset_6886f;
constexpr uint16_t BREATHING_RIGHT = ADDR_Frameset_68900;
constexpr uint16_t BREATHING_LEFT = ADDR_Frameset_6888c;
constexpr uint16_t SET_CLOSE_RIGHT = ADDR_Frameset_6891d;
constexpr uint16_t SET_CLOSE_LEFT = ADDR_Frameset_688a9;
constexpr uint16_t FACE_WARIO_OPEN = ADDR_Frameset_68844;
constexpr uint16_t FACE_WARIO_NOT_OPEN = ADDR_Frameset_68836;
constexpr uint16_t FACE_WARIO_OPEN_2 = ADDR_Frameset_6884b;
constexpr uint16_t FACE_WARIO_NOT_OPEN_2 = ADDR_Frameset_6883d;
}

} // namespace wl3::level
