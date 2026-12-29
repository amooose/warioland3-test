// Where the ROM has the data make_wire uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8300);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f49c__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_be206;
}

} // namespace wl3::cutscenes
