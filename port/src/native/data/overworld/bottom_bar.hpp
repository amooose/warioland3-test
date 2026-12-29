// Where the ROM has the data bottom_bar uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

namespace sprites {
constexpr RomData DRAW_BUTTON_PROMPT = ROM_DATA(OAM_aa580);
constexpr RomData LOAD_SPRITE = ROM_DATA(OAM_aa0cf);
}

namespace frames {
constexpr RomData DRAW_8_COIN = ROM_DATA(Frameset_aa2fb);
}

} // namespace wl3::overworld
