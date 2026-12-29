// Where the ROM has the data volcano uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

// .Func_9ee5b's three rocks bob along .data_9ee99 (Data_9ef82 later),
// each from its own pointer, kept in wPalFade1's bytes
constexpr uint16_t BOB_DATA = ADDR_Cutscene14Func__data_9ee99;
constexpr uint16_t VOLCANO_FRAMESETS = ADDR_Func_9fba9__framesets;

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8200);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8a40);
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bc000;
constexpr uint16_t DRAW_SCENE_2 = ADDR_OAM_bcfb3;
}

} // namespace wl3::cutscenes
