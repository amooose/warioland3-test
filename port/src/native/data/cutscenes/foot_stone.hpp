// Where the ROM has the data foot_stone uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8040);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8e00);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9f367__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_bdc9c;
}

} // namespace wl3::cutscenes
