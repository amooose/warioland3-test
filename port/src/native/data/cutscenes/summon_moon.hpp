// Where the ROM has the data summon_moon uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace frames {
constexpr uint16_t LOAD = ADDR_Func_9f991__framesets;
}

namespace sprites {
constexpr uint16_t LOAD = ADDR_OAM_bf611;
}

namespace pals {
constexpr RomData PLAY = ROM_DATA(Pals_b8540);
constexpr RomData PLAY_2 = ROM_DATA(Pals_b8580);
constexpr uint16_t PLAY_3 = ADDR_Pals_b85c0;
constexpr uint16_t PLAY_4 = ADDR_Pals_b8600;
}

} // namespace wl3::cutscenes
