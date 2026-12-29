// Where the ROM has the data scene_sprites uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

namespace sprites {
constexpr uint16_t CREDITS = ADDR_OAM_15e97d;
constexpr uint16_t TEMPLE = ADDR_OAM_15e813;
constexpr RomData TEMPLE_BIG = ROM_DATA(OAM_18c88a);
constexpr uint16_t PROLOGUE = ADDR_OAM_15e44a;
}

namespace code {
constexpr uint8_t SCENE_SPRITES = BANK_Func_ac074;
}

} // namespace wl3::overworld
