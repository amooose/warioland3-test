// Where the ROM has the data explode_bombs uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b80c0);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8cc0);
}

namespace frames {
constexpr uint16_t LOAD = ADDR_Func_9f2a2__framesets;
}

namespace sprites {
constexpr uint16_t LOAD = ADDR_OAM_bd971;
}

} // namespace wl3::cutscenes
