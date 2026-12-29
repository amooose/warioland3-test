// Where the ROM has the data place_brick uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData PLAY = ROM_DATA(Pals_b8640);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Frameset_bf154;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_bf131;
}

} // namespace wl3::cutscenes
