// Where the ROM has the data credits uses.
#pragma once

#include "../named.hpp"

namespace wl3::screens {

constexpr uint8_t VRAM1 = BANK_v1Tiles0;

namespace pals {
constexpr RomData INIT = ROM_DATA(Pals_1604cc);
constexpr RomData INIT_2 = ROM_DATA(Pals_16050c);
constexpr RomData CLOSE_UP = ROM_DATA(Pals_16054c);
constexpr RomData CLOSE_UP_2 = ROM_DATA(Pals_16058c);
constexpr RomData MUSIC_BOX_STOPS = ROM_DATA(Pals_1605cc);
constexpr RomData MUSIC_BOX_STOPS_2 = ROM_DATA(Pals_16060c);
}

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_161cc4;
constexpr uint16_t INIT_2 = ADDR_Frameset_161caf;
constexpr uint16_t MUSIC_BOX_PLAYS = ADDR_Frameset_161ce8;
constexpr uint16_t MUSIC_BOX_PLAYS_2 = ADDR_Frameset_161ce5;
constexpr uint16_t MUSIC_BOX_PLAYS_3 = ADDR_Frameset_161cee;
constexpr uint16_t CLOSE_UP = ADDR_Frameset_15e7ed;
constexpr uint16_t CLOSE_UP_2 = ADDR_Frameset_161ceb;
}

namespace sprites {
constexpr RomData INIT = ROM_DATA(OAM_1617e8);
constexpr RomData CLOSE_UP = ROM_DATA(OAM_15e44a);
}

} // namespace wl3::screens
