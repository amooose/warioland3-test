// Where the ROM has the data mix_chemicals uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8400);
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f8da__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bf2ab;
}

} // namespace wl3::cutscenes
