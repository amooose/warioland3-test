// Where the ROM has the data extinguish_fire uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData PLAY = ROM_DATA(Pals_b86c0);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f7dc__framesets;
constexpr uint16_t DRAW_SCENE_2 = ADDR_Func_9f821__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_befd5;
constexpr uint16_t DRAW_SCENE_2 = ADDR_OAM_18aba0;
}

} // namespace wl3::cutscenes
