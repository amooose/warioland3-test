// Where the ROM has the data blow_mist uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8040);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8d40);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9f323__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_bdabc;
}

} // namespace wl3::cutscenes
