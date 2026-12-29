// Where the ROM has the data palettes uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

namespace pals {
constexpr RomData FADE_IN_LEVEL_NAME = ROM_DATA(Pals_852dd);
constexpr uint16_t FADE_IN_LEVEL_NAME_IS_NIGHT = ADDR_Pals_840c0;
constexpr uint16_t FADE_IN_LEVEL_NAME_NOT_IS_NIGHT = ADDR_Pals_84000;
constexpr RomData STAR_INDICATOR = ROM_DATA(Pals_848e0);
constexpr RomData PROLOGUE_FADE = ROM_DATA(Pals_869cd);
constexpr RomData PROLOGUE_FADE_2 = ROM_DATA(Pals_86a8d);
constexpr RomData PROLOGUE_FADE_3 = ROM_DATA(Pals_86acd);
constexpr RomData PROLOGUE_FADE_4 = ROM_DATA(Pals_86a4d);
constexpr RomData PROLOGUE_FADE_5 = ROM_DATA(Pals_86ad5);
constexpr RomData PROLOGUE_FADE_6 = ROM_DATA(Pals_db000);
constexpr RomData PROLOGUE_FADE_7 = ROM_DATA(Pals_db040);
}

namespace tables {
constexpr uint16_t LOAD_GREY = ADDR_Data_84e39;
}

} // namespace wl3::overworld
