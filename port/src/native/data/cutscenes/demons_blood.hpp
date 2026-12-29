// Where the ROM has the data demons_blood uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b84c0);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f6a2__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_beafc;
}

} // namespace wl3::cutscenes
