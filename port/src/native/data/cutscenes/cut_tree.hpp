// Where the ROM has the data cut_tree uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

constexpr uint8_t OAM2_BANK = BANK_Frameset_bc1f3; // "Overworld OAM 2"

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8c00);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Frameset_bc1f3;
constexpr uint16_t DRAW_SCENE_2 = ADDR_Frameset_bc1e8;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bc122;
}

} // namespace wl3::cutscenes
