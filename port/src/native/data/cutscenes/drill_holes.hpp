// Where the ROM has the data drill_holes uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData PLAY = ROM_DATA(Pals_b8680);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9fa48__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bf6f0;
}

} // namespace wl3::cutscenes
