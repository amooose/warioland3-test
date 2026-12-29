// Where the ROM has the data sky_door uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b83c0);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b9040);
}

namespace frames {
constexpr uint16_t LOAD = ADDR_Func_9f7bb__framesets;
}

namespace sprites {
constexpr uint16_t LOAD = ADDR_OAM_bee6e;
}

} // namespace wl3::cutscenes
