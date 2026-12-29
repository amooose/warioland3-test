// Where the ROM has the data snake_door uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr uint8_t LOAD = BANK_Pals_b81c0;
constexpr uint8_t LOAD_2 = BANK_Pals_b8180;
constexpr uint8_t LOAD_3 = BANK_Pals_b8e80;
constexpr uint8_t LOAD_4 = BANK_Pals_b8e40;
}

namespace frames {
constexpr uint16_t DRAW_SCENE = ADDR_Func_9f38d__framesets;
}

namespace sprites {
constexpr uint16_t DRAW_SCENE = ADDR_OAM_bdce6;
}

} // namespace wl3::cutscenes
