// Where the ROM has the data pause uses.
#pragma once

#include "../named.hpp"

namespace wl3::pause {

constexpr uint8_t VRAM1 = BANK_v1Tiles0;

namespace sprites {
constexpr RomData DRAW = ROM_DATA(OAM_1f156c);
}

namespace pals {
constexpr RomData MENU = ROM_DATA(Pals_1f4182);
constexpr RomData MENU_2 = ROM_DATA(Pals_1f41c2);
}

namespace frames {
constexpr uint16_t MENU = ADDR_Frameset_1f1cb8;
constexpr uint16_t MENU_2 = ADDR_Frameset_1f1cd4;
constexpr uint16_t MENU_3 = ADDR_Frameset_1f1c4a;
constexpr uint16_t MENU_4 = ADDR_Frameset_1f1cf0;
constexpr uint16_t MENU_5 = ADDR_Frameset_1f1ced;
constexpr uint16_t MENU_6 = ADDR_Frameset_1f1c4d;
constexpr uint16_t MENU_7 = ADDR_Frameset_1f1cf6;
constexpr uint16_t MENU_8 = ADDR_Frameset_1f1cf3;
constexpr uint16_t HIGHLIGHT_SAVE = ADDR_Frameset_1f1c9c;
constexpr uint16_t HIGHLIGHT_ACTION_HELP = ADDR_Frameset_1f1cf9;
constexpr uint16_t HIGHLIGHT_ACTION_HELP_2 = ADDR_Frameset_1f1d1b;
constexpr uint16_t HIGHLIGHT_ACTION_HELP_3 = ADDR_Frameset_1f1d41;
constexpr uint16_t HIGHLIGHT_ACTION_HELP_4 = ADDR_Frameset_1f1c50;
constexpr uint16_t HIGHLIGHT_TO_MAP = ADDR_Frameset_1f1c74;
constexpr uint16_t HANDLE_INPUT = ADDR_Frameset_1f1cbb;
constexpr uint16_t HANDLE_INPUT_PAUSEMENU_SAVE = ADDR_Frameset_1f1c9f;
constexpr uint16_t HANDLE_INPUT_PAUSEMENU_ACTION_HELP = ADDR_Frameset_1f1d0a;
constexpr uint16_t HANDLE_INPUT_PAUSEMENU_ACTION_HELP_2 = ADDR_Frameset_1f1d20;
constexpr uint16_t HANDLE_INPUT_PAUSEMENU_ACTION_HELP_3 = ADDR_Frameset_1f1d4c;
constexpr uint16_t HANDLE_INPUT_PAUSEMENU_ACTION_HELP_4 = ADDR_Frameset_1f1c69;
constexpr uint16_t HANDLE_INPUT_PAUSEMENU_TO_MAP = ADDR_Frameset_1f1c77;
}

} // namespace wl3::pause
