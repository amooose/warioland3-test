// Where the ROM has the data paragoom_cage uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8700);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b9000);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9f7a2__framesets;
constexpr uint16_t PLAY_2 = ADDR_Func_9f75c__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_180b43;
constexpr uint16_t PLAY_2 = ADDR_OAM_bed42;
}

} // namespace wl3::cutscenes
