// Where the ROM has the data pesce uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t CURRENT_UPDATE = ADDR_StrongWaterCurrentFunc__Func_51d2d;
constexpr uint16_t PESCE_UPDATE = ADDR_PesceFunc__Func_51e28;
constexpr uint16_t PESCE_BEATEN = ADDR_PesceFunc__Func_521d0;
constexpr uint16_t FLY_UPDATE = ADDR_FlyFunc__Func_52533;

namespace frames {
constexpr uint16_t START = ADDR_Frameset_6990a;
constexpr uint16_t SWALLOW = ADDR_Frameset_69a15;
constexpr uint16_t SWALLOW_2 = ADDR_Frameset_6992d;
constexpr uint16_t SINK_WARIO_RIGHT = ADDR_Frameset_69942;
constexpr uint16_t BEATEN = ADDR_Frameset_699a4;
constexpr uint16_t BEATEN_2 = ADDR_Frameset_6995e;
constexpr uint16_t CURRENT = ADDR_Frameset_69965;
constexpr uint16_t DRAGONFLY1_FLYING_RIGHT = ADDR_Frameset_699d5;
constexpr uint16_t DRAGONFLY1_FLYING_LEFT = ADDR_Frameset_699d0;
constexpr uint16_t DRAGONFLY1_FLYING_RIGHT_2 = ADDR_Frameset_699da;
constexpr uint16_t DRAGONFLY1_FLYING_LEFT_2 = ADDR_Frameset_699df;
}

namespace code {
constexpr uint16_t DRAGONFLY_SPAWNER_2 = ADDR_DragonflySpawnerFunc__Func_52282;
constexpr uint16_t DRAGONFLY_WAIT = ADDR_DragonflySpawnerFunc__Func_5229a;
constexpr uint16_t DRAGONFLY_SPAWNING = ADDR_DragonflySpawnerFunc__Func_522d9;
constexpr uint16_t DRAGONFLY1_DOWN = ADDR_Dragonfly1Func__Func_5233b;
constexpr uint16_t DRAGONFLY1_FLYING = ADDR_Dragonfly1Func__Func_523b1;
constexpr uint16_t DRAGONFLY2_2 = ADDR_Dragonfly2Func__Func_523f2;
constexpr uint16_t DRAGONFLY2_WAIT = ADDR_Dragonfly2Func__Func_5240f;
constexpr uint16_t FLY_SPAWNER_2 = ADDR_FlySpawnerFunc__Func_52475;
constexpr uint16_t FLY_WAIT = ADDR_FlySpawnerFunc__Func_52497;
constexpr uint16_t FLY_SPAWNING = ADDR_FlySpawnerFunc__Func_524eb;
}

namespace moves {
constexpr uint16_t FLY_UPDATE = ADDR_Data_604c0;
}

} // namespace wl3::level
