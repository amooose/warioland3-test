// Where the ROM has the data action_help uses.
#pragma once

#include "../named.hpp"

namespace wl3::action_help {

constexpr uint8_t VRAM1 = BANK_v1Tiles0;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_1e6b8e;
constexpr uint16_t INIT_2 = ADDR_Frameset_1e6b76;
constexpr uint16_t INIT_3 = ADDR_Frameset_1e6b6d;
}

namespace pals {
constexpr RomData LOAD_COMMON = ROM_DATA(Pals_1e4eef);
constexpr RomData LOAD_POWER_UP_MAIN = ROM_DATA(Pals_1e4f2f);
constexpr RomData LOAD_POWER_UP_NOT_MAIN = ROM_DATA(Pals_1e4f7f);
constexpr RomData LOAD_POWER_UP_MAIN_2 = ROM_DATA(Pals_1e4f6f);
constexpr RomData LOAD_POWER_UP_NOT_MAIN_2 = ROM_DATA(Pals_1e4fbf);
}

namespace sprites {
constexpr RomData LOAD_SPRITE = ROM_DATA(OAM_1e697c);
}

} // namespace wl3::action_help
