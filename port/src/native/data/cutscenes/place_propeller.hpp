// Where the ROM has the data place_propeller uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8440);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9f6f8__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_bebef;
}

} // namespace wl3::cutscenes
