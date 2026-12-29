// Where the ROM has the data leaves_fall uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8280);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8f00);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f423__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bdfa5;
}

} // namespace wl3::cutscenes
