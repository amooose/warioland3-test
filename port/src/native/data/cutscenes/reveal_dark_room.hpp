// Where the ROM has the data reveal_dark_room uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData PLAY = ROM_DATA(Pals_b9080);
constexpr RomData PLAY_2 = ROM_DATA(Pals_b8800);
constexpr RomData PLAY_3 = ROM_DATA(Pals_b8840);
constexpr uint16_t PLAY_4 = ADDR_Pals_b8880;
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f91f__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bf460;
}

} // namespace wl3::cutscenes
