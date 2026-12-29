// Where the ROM has the data map_functions uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

constexpr uint16_t FALLING_OFFSETS = ADDR_GetSceneFallingYOffset__yoffsets;
constexpr uint16_t LEVEL_NAMES = ADDR_LoadOWSceneLevelName__MapSidePointers;

namespace moves {
constexpr uint16_t MOVE_LEAF = ADDR_Data_b6101;
constexpr uint16_t MOVE_LEAF_2 = ADDR_Data_b6196;
constexpr uint16_t MOVE_TWIN = ADDR_Data_b6239;
}

namespace tables {
constexpr uint16_t CRAYON = ADDR_Data_b6294;
constexpr uint16_t RAIN = ADDR_Data_8550b;
constexpr uint16_t TORNADO = ADDR_Data_b6337;
constexpr uint16_t CLEAR_TORNADO = ADDR_Data_b6478;
constexpr uint16_t WEST_EARTHQUAKE = ADDR_Data_85549;
constexpr uint16_t WEST_VOLCANO = ADDR_Data_85536;
constexpr uint16_t RED_MUSIC_BOX_2 = ADDR_Data_8556e;
constexpr uint16_t CANYON_THUNDER = ADDR_Data_855b2;
constexpr uint16_t RAISE_TOWER = ADDR_Data_85579;
constexpr uint16_t SOUTH_EARTHQUAKE = ADDR_Data_855f9;
constexpr uint16_t GREEN_MUSIC_BOX_2 = ADDR_Data_8560e;
constexpr uint16_t FREEZE_SEA = ADDR_Data_85657;
constexpr uint16_t EAST_EARTHQUAKE = ADDR_Data_8563e;
constexpr uint16_t FORM_CASTLE = ADDR_Data_b64cd;
constexpr uint16_t FORM_CASTLE_2 = ADDR_Data_85b3d;
constexpr uint16_t FORM_CASTLE_3 = ADDR_Data_85b2c;
constexpr uint16_t FORM_CASTLE_4 = ADDR_Data_85b1b;
constexpr uint16_t FORM_CASTLE_5 = ADDR_Data_85b0a;
constexpr uint16_t FORM_CASTLE_6 = ADDR_Data_85afd;
constexpr uint16_t FORM_CASTLE_7 = ADDR_Data_85af4;
}

namespace pals {
constexpr RomData CRAYON = ROM_DATA(Pals_84500);
constexpr RomData NORTH_BOTTOM_BAR = ROM_DATA(Pals_84000);
constexpr uint16_t RAIN = ADDR_Pals_8698d;
constexpr uint16_t RAIN_2 = ADDR_Pals_8694d;
constexpr RomData RAIN_3 = ROM_DATA(Pals_84140);
constexpr RomData CANYON_THUNDER = ROM_DATA(Pals_84280);
constexpr RomData CANYON_THUNDER_2 = ROM_DATA(Pals_84980);
constexpr RomData FREEZE_SEA = ROM_DATA(Pals_84480);
constexpr RomData CASTLE = ROM_DATA(Pals_84840);
}

namespace code {
constexpr uint16_t FREEZE_SEA = ADDR_Func_85a68;
constexpr uint16_t FREEZE_SEA_2 = ADDR_Func_85acb;
constexpr uint16_t FREEZE_SEA_3 = ADDR_Func_85aa2;
}

} // namespace wl3::overworld
