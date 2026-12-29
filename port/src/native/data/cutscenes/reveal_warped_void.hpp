// Where the ROM has the data reveal_warped_void uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8200);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8f80);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9f547__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_be3ce;
}

} // namespace wl3::cutscenes
