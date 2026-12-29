// Where the ROM has the data spray_iron_wall uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8480);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f86a__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bf157;
}

} // namespace wl3::cutscenes
