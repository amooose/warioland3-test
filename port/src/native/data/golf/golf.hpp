// Where the ROM has the data golf uses.
#pragma once

#include "../named.hpp"

namespace wl3::golf {

namespace pals {
constexpr RomData LOBBY = ROM_DATA(Pals_1ca1cf);
constexpr RomData LOBBY_2 = ROM_DATA(Pals_1ca20f);
constexpr RomData CLEAR_CUTSCENE = ROM_DATA(Pals_1ca24f);
constexpr RomData CLEAR_CUTSCENE_2 = ROM_DATA(Pals_1ca34f);
}

namespace sprites {
constexpr uint16_t LOBBY_ANIMATIONS = ADDR_OAM_1cb2d3;
constexpr uint16_t CLEAR_CUTSCENE_ANIMATION = ADDR_OAM_1cb3e0;
}

namespace frames {
constexpr uint16_t LOBBY_ANIMATIONS = ADDR_Frameset_1cb3b3;
constexpr uint16_t LOBBY_ANIMATIONS_2 = ADDR_Frameset_1cb3c4;
constexpr uint16_t LOBBY_ANIMATIONS_3 = ADDR_Frameset_1cb3d7;
constexpr uint16_t LOBBY_ANIMATIONS_LANGUAGE = ADDR_Frameset_1cb3d1;
constexpr uint16_t LOBBY_ANIMATIONS_NOT_LANGUAGE = ADDR_Frameset_1cb3d4;
constexpr uint16_t CLEAR_CUTSCENE_ANIMATION_TROPHY = ADDR_Frameset_1cb5cc;
constexpr uint16_t CLEAR_CUTSCENE_ANIMATION_NOT_TROPHY = ADDR_Frameset_1cb5cf;
constexpr uint16_t BUILDING_ANIMATIONS = ADDR_Frameset_1cb59b;
constexpr uint16_t BUILDING_ANIMATIONS_2 = ADDR_Frameset_1cb598;
constexpr uint16_t BUILDING_ANIMATIONS_3 = ADDR_Frameset_1cb59e;
constexpr uint16_t BUILDING_ANIMATIONS_4 = ADDR_Frameset_1cb5a1;
constexpr uint16_t BUILDING_ANIMATIONS_5 = ADDR_Frameset_1cb5c3;
}

namespace tables {
constexpr uint8_t GOLF_SCREEN = BANK_VBlank_1c84e0;
}

} // namespace wl3::golf
