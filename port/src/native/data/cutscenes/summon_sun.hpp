// Where the ROM has the data summon_sun uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8040);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8c80);
constexpr RomData PLAY = ROM_DATA(Pals_b8340);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9f225__framesets;
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f244__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_bd911;
constexpr uint16_t DRAW_SCENE = ADDR_OAM_188e16;
}

} // namespace wl3::cutscenes
