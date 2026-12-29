// Where the ROM has the data pals uses.
#pragma once

#include "../named.hpp"

namespace wl3::action_help {

// The palettes in the ROM are all in this module's bank
constexpr uint8_t PALS_BANK = BANK_LoadActionHelpBGPals;

namespace pals {
constexpr RomData LOAD_OB = ROM_DATA(Pals_1e4f2f);
constexpr uint16_t LOAD_PALS_WITH_WATER = ADDR_Pals_1e4e6f;
constexpr uint16_t LOAD_PALS_WITHOUT_WATER = ADDR_Pals_1e4eaf;
constexpr uint16_t LOAD_BLACKED_OUT_BG = ADDR_Pals_1e4eef;
}

} // namespace wl3::action_help
