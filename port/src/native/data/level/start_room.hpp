// Where the ROM has the data start_room uses.
#pragma once

#include "../named.hpp"

namespace wl3::level {

namespace frames {
constexpr RomData FROM_TRANSITION = ROM_DATA(Frameset_14d18);
}

namespace pals {
constexpr RomData LOAD_PALETTES = ROM_DATA(Pals_d1fe);
}

} // namespace wl3::level
