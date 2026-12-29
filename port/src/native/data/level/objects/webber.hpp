// Where the ROM has the data webber uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t UPDATE = ADDR_WebberFunc__Update;
constexpr uint16_t WEB_GONE = ADDR_WebberProjectileFunc__Destroy;

namespace frames {
constexpr uint16_t SET_FIRE = ADDR_Frameset_682b7;
constexpr uint16_t SET_IDLE = ADDR_Frameset_682a4;
constexpr uint16_t SET_RETURN = ADDR_Frameset_682b2;
constexpr uint16_t SET_SHAKE = ADDR_Frameset_682a9;
constexpr uint16_t UPDATE = ADDR_Frameset_682c2;
constexpr uint16_t UPDATE_2 = ADDR_Frameset_682c5;
constexpr uint16_t UPDATE_3 = ADDR_Frameset_682d1;
constexpr uint16_t IDLE = ADDR_Frameset_682d6;
constexpr uint16_t IDLE_2 = ADDR_Frameset_682e2;
constexpr uint16_t WEB = ADDR_Frameset_682db;
}

namespace moves {
constexpr uint16_t SHAKING = ADDR_Data_604a0;
constexpr uint16_t SMASHED_SUPER_JUMP_SLAM = ADDR_Data_60490;
constexpr uint16_t SMASHED_NOT_SUPER_JUMP_SLAM = ADDR_Data_603f0;
}

} // namespace wl3::level
