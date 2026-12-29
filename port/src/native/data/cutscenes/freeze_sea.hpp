// Where the ROM has the data freeze_sea uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

constexpr uint16_t FUNC_9F1F3_FRAMESETS = ADDR_Func_9f1f3__framesets;

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8200);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8040);
constexpr uint8_t LOAD_3 = BANK_Pals_b8980;
constexpr uint8_t LOAD_4 = BANK_Pals_b8c40;
}

} // namespace wl3::cutscenes
