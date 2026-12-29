// Where the ROM has the data raise_ice_blocks uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData PLAY = ROM_DATA(Pals_b8500);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f5a0__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_be807;
}

} // namespace wl3::cutscenes
