// Where the ROM has the data falling_snow uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t SPAWNER_WAIT = ADDR_FallingSnowSpawnerFunc__Func_49544;
constexpr uint16_t SPAWNER_DROPPED = ADDR_FallingSnowSpawnerFunc__Func_49566;
constexpr uint16_t SPAWNER_FLURRY = ADDR_FallingSnowSpawnerFunc__Func_4959d;
constexpr uint16_t SNOW_FORMING = ADDR_FallingSnowFunc__Func_495ef;
constexpr uint16_t SNOW_FALLING = ADDR_FallingSnowFunc__Func_49610;
constexpr uint16_t SNOW_HIT = ADDR_FallingSnowFunc__Func_49675;
constexpr uint16_t SNOW_GONE = ADDR_FallingSnowFunc__Func_496ae;

namespace frames {
constexpr uint16_t SPAWNER_DROPPED = ADDR_Frameset_695c0;
constexpr uint16_t SNOW = ADDR_Frameset_6958f;
constexpr uint16_t FORMING = ADDR_Frameset_695a6;
constexpr uint16_t FALLING = ADDR_Frameset_695d6;
constexpr uint16_t FALLING_2 = ADDR_Frameset_695af;
constexpr uint16_t FALLING_3 = ADDR_Frameset_695cb;
constexpr uint16_t HIT = ADDR_Frameset_695d9;
}

namespace moves {
constexpr uint16_t LANDED = ADDR_Data_603e0;
}

} // namespace wl3::level
