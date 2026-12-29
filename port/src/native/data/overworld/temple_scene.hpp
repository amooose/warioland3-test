// Where the ROM has the data temple_scene uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

namespace pals {
constexpr RomData INIT = ROM_DATA(Pals_86a4d);
}

namespace moves {
constexpr uint16_t MUSIC_BOX_HOVER = ADDR_Data_ad654;
}

namespace tables {
constexpr uint16_t LEFT_HAND = ADDR_Data_ad939;
}

} // namespace wl3::overworld
