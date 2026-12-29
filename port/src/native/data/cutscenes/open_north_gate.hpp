// Where the ROM has the data open_north_gate uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

constexpr uint16_t FUNC_9F0E0_FRAMESETS = ADDR_Func_9f0e0__framesets;

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8240);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b88c0);
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bd1fd;
}

} // namespace wl3::cutscenes
