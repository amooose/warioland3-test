// Where the ROM has the data cart_wheels uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_cc5c0);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f2f3__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_188279;
}

} // namespace wl3::cutscenes
