// Where the ROM has the data feed_octohon uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8200);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b90c0);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9fab4__framesets;
constexpr uint16_t PLAY_2 = ADDR_Func_9faea__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_bf847;
constexpr uint16_t PLAY_2 = ADDR_OAM_18a895;
}

} // namespace wl3::cutscenes
