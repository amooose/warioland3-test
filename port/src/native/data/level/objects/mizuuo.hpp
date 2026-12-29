// Where the ROM has the data mizuuo uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t SWIMMING = ADDR_MizuuoFunc__Update1;
constexpr uint16_t SURFACING = ADDR_MizuuoFunc__Update2;
constexpr uint16_t SPITTING = ADDR_MizuuoFunc__Update3;
constexpr uint16_t DIVING = ADDR_MizuuoFunc__Update4;
constexpr uint16_t SPLAT = ADDR_MizzouProjectileFunc__Update;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_686e5;
constexpr uint16_t SWIMMING = ADDR_Frameset_686ea;
constexpr uint16_t SWIMMING_2 = ADDR_Frameset_686ef;
constexpr uint16_t SWIMMING_3 = ADDR_Frameset_686f8;
constexpr uint16_t SWIMMING_4 = ADDR_Frameset_68713;
constexpr uint16_t SWIMMING_5 = ADDR_Frameset_6871e;
constexpr uint16_t SURFACING = ADDR_Frameset_686a4;
constexpr uint16_t SURFACING_2 = ADDR_Frameset_686b9;
constexpr uint16_t SPITTING = ADDR_Frameset_68701;
constexpr uint16_t SPITTING_2 = ADDR_Frameset_6870a;
constexpr uint16_t SET_SPLAT = ADDR_Frameset_686de;
constexpr uint16_t SPIT = ADDR_Frameset_686d8;
constexpr uint16_t SPIT_2 = ADDR_Frameset_686db;
}

namespace tables {
constexpr uint16_t SPIT_MOVEMENT = ADDR_Data_60700;
constexpr uint16_t SPIT_MOVEMENT_2 = ADDR_Data_60740;
}

} // namespace wl3::level
