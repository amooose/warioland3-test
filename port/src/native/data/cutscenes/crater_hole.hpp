// Where the ROM has the data crater_hole uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace frames {
constexpr uint16_t LOAD = ADDR_Func_9f9c1__framesets;
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f9f5__framesets;
}

namespace sprites {
constexpr uint16_t LOAD = ADDR_OAM_bf66d;
constexpr uint16_t DRAW_SCENE = ADDR_OAM_18c806;
}

namespace pals {
constexpr RomData PLAY = ROM_DATA(Pals_b87c0);
}

} // namespace wl3::cutscenes
