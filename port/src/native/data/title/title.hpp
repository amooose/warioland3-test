// Where the ROM has the data title uses.
#pragma once

#include "../named.hpp"

namespace wl3::title {

constexpr uint8_t VRAM1 = BANK_v1Tiles0;

namespace frames {
constexpr uint16_t INTRO = ADDR_Frameset_712c;
constexpr uint16_t INTRO_2 = ADDR_Frameset_6ce6;
constexpr uint16_t INTRO_3 = ADDR_Frameset_71a1;
constexpr uint16_t INTRO_4 = ADDR_Frameset_71a4;
constexpr uint16_t INTRO_5 = ADDR_Frameset_7198;
constexpr uint16_t INTRO_TIME_ATTACK = ADDR_Frameset_6d1e;
constexpr uint16_t INTRO_NOT_TIME_ATTACK = ADDR_Frameset_6ce9;
constexpr uint16_t INTRO_6 = ADDR_Frameset_6d1b;
constexpr uint16_t INTRO_7 = ADDR_Frameset_6d18;
constexpr uint16_t INTRO_PHASE1 = ADDR_Frameset_71a7;
constexpr uint16_t INTRO_PHASE1_2 = ADDR_Frameset_713d;
constexpr uint16_t INTRO_PHASE2 = ADDR_Frameset_7144;
constexpr uint16_t INTRO_PHASE2_2 = ADDR_Frameset_7165;
constexpr uint16_t INTRO_PHASE3 = ADDR_Frameset_717b;
constexpr uint16_t INTRO_PHASE3_2 = ADDR_Frameset_7184;
constexpr uint16_t INTRO_PHASE3_3 = ADDR_Frameset_718d;
constexpr uint16_t INTRO_PHASE3_4 = ADDR_Frameset_7172;
constexpr uint16_t SELECT_MENU_OPTION = ADDR_Frameset_6cec;
constexpr uint16_t HANDLE_SELECTION_INPUT = ADDR_Frameset_6cf2;
constexpr uint16_t HANDLE_SELECTION_INPUT_STARTMENU_CLEAR_DATA_YES = ADDR_Frameset_6d05;
constexpr uint16_t HANDLE_SELECTION_INPUT_STARTMENU_CLEAR_DATA_YES_2 = ADDR_Frameset_6cef;
}

namespace pals {
constexpr RomData INTRO_PHASE3 = ROM_DATA(Pals_5002);
constexpr RomData INTRO_PHASE3_2 = ROM_DATA(Pals_5042);
constexpr RomData LOAD_TITLE = ROM_DATA(Pals_4f82);
constexpr RomData LOAD_TITLE_2 = ROM_DATA(Pals_4fc2);
constexpr RomData TIME_ATTACK_DESCRIPTION = ROM_DATA(Pals_71b0);
}

namespace sprites {
constexpr RomData LOAD_INTRO_SPRITE = ROM_DATA(OAM_6d21);
constexpr RomData LOAD_START_MENU_SPRITE = ROM_DATA(OAM_6b5f);
}

} // namespace wl3::title
