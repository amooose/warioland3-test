// Where the ROM has the data scene_init uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

namespace pals {
constexpr RomData TOP_BAR = ROM_DATA(Pals_84a20);
}

namespace tables {
constexpr uint16_t WEST_2 = ADDR_Data_8550b;
constexpr uint16_t WEST_3 = ADDR_Data_85549;
constexpr uint16_t WEST_4 = ADDR_Data_85536;
constexpr uint16_t WEST_5 = ADDR_Data_8556e;
constexpr uint16_t SOUTH_2 = ADDR_Data_855b2;
constexpr uint16_t SOUTH_3 = ADDR_Data_85579;
constexpr uint16_t SOUTH_QUAKE = ADDR_Data_855f9;
constexpr uint16_t SOUTH_NOT_QUAKE = ADDR_Data_8560e;
constexpr uint16_t EAST_2 = ADDR_Data_8563e;
constexpr uint16_t EAST_3 = ADDR_Data_85af4;
constexpr uint16_t EAST_4 = ADDR_Data_85afd;
constexpr uint16_t EAST_5 = ADDR_Data_85b0a;
constexpr uint16_t EAST_6 = ADDR_Data_85b1b;
constexpr uint16_t EAST_7 = ADDR_Data_85b2c;
constexpr uint16_t EAST_8 = ADDR_Data_85b3d;
constexpr uint16_t EAST_9 = ADDR_Data_85b48;
}

namespace code {
constexpr RomData WEST_2 = ROM_DATA(Func_b43dd);
constexpr RomData EAST_2 = ROM_DATA(Func_b4874);
}

} // namespace wl3::overworld
