// Where the ROM has the data big_leaf uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t SPAWN_SET_1 = ADDR_BigLeafSpawnerFunc__SpawnSet1;
constexpr uint16_t SPAWN_SET_2 = ADDR_BigLeafSpawnerFunc__SpawnSet2;
constexpr uint16_t FALLING = ADDR_BigLeaf2Func__Update;
constexpr uint16_t SINKING = ADDR_BigLeaf2Func__Func_42d0e;

namespace frames {
constexpr uint16_t LEAF_1 = ADDR_Frameset_68732;
constexpr uint16_t LEAF = ADDR_Frameset_68729;
constexpr uint16_t FALLING = ADDR_Frameset_6873b;
}

} // namespace wl3::level
