// Where the ROM has the data clear uses.
#pragma once

#include "../named.hpp"

namespace wl3::clear {

constexpr uint8_t VRAM1 = BANK_v1Tiles0;
constexpr uint16_t TREASURE_PARAMS = ADDR_Func_1e028a - 16;

namespace sprites {
constexpr RomData DRAW = ROM_DATA(OAM_d4e26);
constexpr RomData DRAW_WARIO = ROM_DATA(OAM_d49cc);
constexpr RomData DRAW_PENCIL = ROM_DATA(OAM_d65e1);
}

namespace pals {
constexpr RomData INIT = ROM_DATA(Pals_1e0378);
constexpr RomData INIT_2 = ROM_DATA(Pals_1e03b8);
constexpr RomData TIME_ATTACK = ROM_DATA(Pals_1e03f8);
constexpr RomData TIME_ATTACK_2 = ROM_DATA(Pals_1e0438);
constexpr RomData MUSICAL_COINS = ROM_DATA(Pals_d50a4);
constexpr RomData MUSICAL_COINS_2 = ROM_DATA(Pals_d50e4);
}

namespace frames {
constexpr uint16_t UPDATE_TO_MAP = ADDR_Frameset_d4d5f;
constexpr uint16_t UPDATE_NOT_TO_MAP = ADDR_Frameset_d4d1b;
constexpr uint16_t SET_UP_SPRITES = ADDR_Frameset_d506b;
constexpr uint16_t SET_UP_SPRITES_TO_MAP = ADDR_Frameset_d4d58;
constexpr uint16_t SET_UP_SPRITES_NOT_TO_MAP = ADDR_Frameset_d4d18;
constexpr uint16_t SET_UP_SPRITES_2 = ADDR_Frameset_d5059;
constexpr uint16_t SET_UP_SPRITES_3 = ADDR_Frameset_d5068;
constexpr uint16_t SET_UP_SPRITES_4 = ADDR_Frameset_d5065;
constexpr uint16_t SET_UP_SPRITES_5 = ADDR_Frameset_d5062;
constexpr uint16_t SET_UP_SPRITES_6 = ADDR_Frameset_d505f;
constexpr uint16_t SET_UP_SPRITES_7 = ADDR_Frameset_d505c;
constexpr uint16_t SET_UP_TIME_ATTACK_SPRITES = ADDR_Frameset_d5080;
constexpr uint16_t SET_UP_TIME_ATTACK_SPRITES_2 = ADDR_Frameset_d50a1;
constexpr uint16_t MUSICAL_COINS = ADDR_Frameset_1f1cd4;
constexpr uint16_t COUNT_COINS = ADDR_Frameset_d65f0;
}

namespace code {
constexpr uint8_t SET_UP_SPRITES = BANK_Func_1e015b;
}

} // namespace wl3::clear
