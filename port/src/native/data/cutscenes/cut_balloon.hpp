// Where the ROM has the data cut_balloon uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace frames {
constexpr uint16_t LOAD = ADDR_Func_9f73b__framesets;
}

namespace sprites {
constexpr uint16_t LOAD = ADDR_OAM_becdc;
}

namespace pals {
constexpr RomData PLAY = ROM_DATA(Pals_b8740);
}

} // namespace wl3::cutscenes
