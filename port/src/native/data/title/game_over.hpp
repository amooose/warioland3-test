// Where the ROM has the data game_over uses.
#pragma once

#include "../named.hpp"

namespace wl3::title {

constexpr uint8_t VRAM1 = BANK_v1Tiles0;

namespace frames {
constexpr RomData INIT = ROM_DATA(Frameset_aaccb);
constexpr uint16_t INIT_2 = ADDR_Frameset_dbbf5;
constexpr RomData UPDATE = ROM_DATA(Frameset_aace2);
}

namespace sprites {
constexpr RomData INIT = ROM_DATA(OAM_dbbd2);
}

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_db509);
constexpr RomData LOAD_2 = ROM_DATA(Pals_db549);
constexpr RomData LOAD_3 = ROM_DATA(Pals_86ad5);
constexpr RomData LOAD_HIDDEN_FIGURE = ROM_DATA(Pals_db000);
constexpr RomData LOAD_HIDDEN_FIGURE_2 = ROM_DATA(Pals_db040);
}

} // namespace wl3::title
