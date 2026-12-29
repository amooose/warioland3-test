// Where the ROM has the data reveal_castle uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8140);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8940);
constexpr RomData PLAY = ROM_DATA(Pals_9fc8b);
constexpr uint16_t PLAY_2 = ADDR_Pals_9fc93;
constexpr uint16_t PLAY_3 = ADDR_Pals_9fc9b;
constexpr uint16_t PLAY_4 = ADDR_Pals_9fca3;
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9f1d8__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_bd615;
}

} // namespace wl3::cutscenes
