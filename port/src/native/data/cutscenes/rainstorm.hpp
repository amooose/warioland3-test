// Where the ROM has the data rainstorm uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8080);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8900);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f11e__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bd377;
}

} // namespace wl3::cutscenes
