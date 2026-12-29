// Where the ROM has the data raise_pipe uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8380);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8fc0);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9f607__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_be8fe;
}

} // namespace wl3::cutscenes
