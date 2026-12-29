// Where the ROM has the data small uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t FIRE_UPDATE = ADDR_FireFunc__Update;
constexpr uint16_t KEY_UPDATE = ADDR_KeyFunc__Update;
constexpr uint16_t KOBATTO_UPDATE = ADDR_KobattoFunc__Update;
constexpr uint16_t WALL_CRACK_UPDATE = ADDR_WallCrackFunc__Update;
constexpr uint16_t MUSICAL_COIN_UPDATE = ADDR_MusicalCoinFunc__Update;
constexpr uint16_t CLEAR_GATE_UPDATE = ADDR_ClearGateFunc__Update;
constexpr uint16_t WATER_SPARK_IDLE = ADDR_WaterSparkFunc__Func_4a482;
constexpr uint16_t WATER_SPARK_SPARK = ADDR_WaterSparkFunc__Func_4a49d;
constexpr uint16_t SPARK_UPDATE = ADDR_SparkFunc__Update;
constexpr uint16_t FLAME_BLOCK_UPDATE = ADDR_FlameBlockFunc__Update;
constexpr uint16_t FLAME_BLOCK_DESTROY = ADDR_FlameBlockFunc__Detroy;
constexpr uint16_t STINGER_UPDATE = ADDR_MuddeeStingerFunc__Func_4ca2a;

namespace frames {
constexpr uint16_t FIRE_2 = ADDR_Frameset_69c0a;
constexpr uint16_t KEY = ADDR_Frameset_6804f;
constexpr uint16_t KOBATTO_2 = ADDR_Frameset_69041;
constexpr uint16_t MUSICAL_COIN_2 = ADDR_Frameset_68036;
constexpr uint16_t WATER_SPARK_2 = ADDR_Frameset_69b1e;
constexpr uint16_t WATER_SPARK_IDLE = ADDR_Frameset_69b12;
constexpr uint16_t SPARK = ADDR_Frameset_69bd9;
constexpr uint16_t FLAME_BLOCK_2 = ADDR_Frameset_695de;
constexpr uint16_t FLAME_BLOCK_UPDATE = ADDR_Frameset_695e7;
}

namespace tables {
constexpr uint16_t KOBATTO_2 = ADDR_Data_60ec9;
constexpr RomData MUDDEE_STINGER_UPDATE_MUDDEE_STINGER2 = ROM_DATA(Data_4cb0d);
constexpr RomData MUDDEE_STINGER_UPDATE_NOT_MUDDEE_STINGER2 = ROM_DATA(Data_4caed);
}

} // namespace wl3::level
