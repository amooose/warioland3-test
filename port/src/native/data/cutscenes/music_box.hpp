// Where the ROM has the data music_box uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

constexpr uint16_t MUSIC_BOX_FRAMESETS = ADDR_Func_9fc1d__framesets;

namespace pals {
constexpr uint8_t LOAD = BANK_Pals_b8ac0;
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8200);
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bc1f6;
}

} // namespace wl3::cutscenes
