// Where the ROM has the data fix_elevator uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8000);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b89c0);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f174__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bd46f;
}

} // namespace wl3::cutscenes
