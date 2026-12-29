// Where the ROM has the data overworld uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

namespace sprites {
constexpr RomData LOAD_COMPASS = ROM_DATA(OAM_aa580);
}

namespace code {
constexpr uint16_t SCENE = ADDR_Func_80ae7;
constexpr uint16_t SCENE_SOUTH = ADDR_Func_80af5;
constexpr uint16_t SCENE_EAST = ADDR_Func_80b1b;
}

namespace pals {
constexpr RomData LOAD_MAP_SIDE = ROM_DATA(Pals_84000);
constexpr uint16_t LOAD_MAP_SIDE_BG = ADDR_Pals_84500;
constexpr uint16_t LOAD_MAP_SIDE_BG_2 = ADDR_Pals_84640;
constexpr RomData LOAD_MAP_SIDE_2 = ROM_DATA(Pals_84900);
}

namespace tables {
constexpr uint16_t LOAD_SOUTH_MAPS = ADDR_Data_8561f;
}

} // namespace wl3::overworld
