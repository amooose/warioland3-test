// Where the ROM has the data top_bar uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

namespace pals {
constexpr RomData BUTTONS = ROM_DATA(Pals_84a20);
constexpr RomData CLOSE = ROM_DATA(Pals_84900);
}

namespace sprites {
constexpr RomData DRAW_OBJ = ROM_DATA(OAM_a9fe2);
}

} // namespace wl3::overworld
