// Where the ROM has the data expel_tornado uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8ec0);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9f3cd__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_bddcf;
}

} // namespace wl3::cutscenes
