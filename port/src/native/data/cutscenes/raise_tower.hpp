// Where the ROM has the data raise_tower uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8040);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8a00);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f146__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bd453;
}

} // namespace wl3::cutscenes
