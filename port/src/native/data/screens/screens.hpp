// Where the ROM has the data screens uses.
#pragma once

#include "../named.hpp"

namespace wl3::screens {

constexpr uint8_t VRAM1 = BANK_v1Tiles0;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_76b5;
constexpr uint16_t INIT_2 = ADDR_Frameset_dd848;
}

namespace sprites {
constexpr RomData INIT = ROM_DATA(OAM_75c3);
constexpr RomData DRAW_SPRITE = ROM_DATA(OAM_dd710);
}

namespace pals {
constexpr RomData INIT = ROM_DATA(Pals_dc173);
constexpr RomData INIT_2 = ROM_DATA(Pals_dc1fb);
constexpr uint16_t NEXT_COLOURS = ADDR_Pals_dc1b3;
constexpr uint16_t NEXT_COLOURS_2 = ADDR_Pals_dc1cb;
constexpr uint16_t NEXT_COLOURS_3 = ADDR_Pals_dc1e3;
}

} // namespace wl3::screens
