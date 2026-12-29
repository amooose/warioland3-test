// Where the ROM has the data octohon uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t SMALL_START = ADDR_SmallOctohonFunc__Func_4a4d4;
constexpr uint16_t SMALL_SWIM = ADDR_SmallOctohonFunc__Func_4a50f;
constexpr uint16_t BIG_START = ADDR_BigOctohonFunc__Func_4a6b9;
constexpr uint16_t BIG_SWIM = ADDR_BigOctohonFunc__Func_4a729;

namespace tables {
constexpr RomData STEP_SPEED = ROM_DATA(Data_4a5a9);
}

namespace frames {
constexpr uint16_t SMALL_START = ADDR_Frameset_69b38;
constexpr uint16_t SMALL_START_2 = ADDR_Frameset_69b2f;
constexpr uint16_t SMALL_SWIM_RIGHT = ADDR_Frameset_69b4c;
constexpr uint16_t SMALL_SWIM_LEFT = ADDR_Frameset_69b41;
constexpr uint16_t BIG_START = ADDR_Frameset_69b60;
constexpr uint16_t BIG_START_2 = ADDR_Frameset_69b57;
constexpr uint16_t BIG_CHARGE_RIGHT = ADDR_Frameset_69b74;
constexpr uint16_t BIG_CHARGE_LEFT = ADDR_Frameset_69b69;
constexpr uint16_t BIG_SWIM_RIGHT = ADDR_Frameset_69b88;
constexpr uint16_t BIG_SWIM_LEFT = ADDR_Frameset_69b7f;
constexpr uint16_t BIG_SWIM_RIGHT_2 = ADDR_Frameset_69bce;
constexpr uint16_t BIG_SWIM_LEFT_2 = ADDR_Frameset_69bc3;
}

namespace moves {
constexpr uint16_t BIG_SWIM = ADDR_Data_60d50;
}

} // namespace wl3::level
