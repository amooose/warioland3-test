// Where the ROM has the data plant_seeds uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8200);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8a80);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Frameset_bd1b4;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bcfb3;
}

} // namespace wl3::cutscenes
