// Where the ROM has the data treasure_map uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData PLAY = ROM_DATA(Pals_b8100);
constexpr RomData PLAY_2 = ROM_DATA(Pals_b8d00);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9f2cd__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_bda01;
}

} // namespace wl3::cutscenes
