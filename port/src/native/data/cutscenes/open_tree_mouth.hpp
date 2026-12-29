// Where the ROM has the data open_tree_mouth uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b82c0);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f3ee__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bde69;
}

} // namespace wl3::cutscenes
