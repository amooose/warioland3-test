// Where the ROM has the data remove_warps uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData PLAY = ROM_DATA(Pals_b8780);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f638__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bea06;
}

} // namespace wl3::cutscenes
