// Where the ROM has the data unused_flower uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t GROW = ADDR_UnusedFlowerFunc__Grow;
constexpr uint16_t IDLE = ADDR_UnusedFlowerFunc__Idle;
constexpr uint16_t PREPARING = ADDR_UnusedFlowerFunc__PreparingAttack;
constexpr uint16_t ATTACK = ADDR_UnusedFlowerFunc__Attack;
constexpr uint16_t DESTROY = ADDR_UnusedFlowerProjectileCommonFunc__Destroy;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_6837a;
constexpr uint16_t IDLE = ADDR_Frameset_683ac;
constexpr uint16_t PREPARING = ADDR_Frameset_683b1;
constexpr uint16_t SET_DESTROY = ADDR_Frameset_68389;
}

namespace moves {
constexpr uint16_t PROJECTILE_APPLY_Y_MOVEMENT = ADDR_Data_60320;
}

} // namespace wl3::level
