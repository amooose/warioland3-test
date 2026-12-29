// Where the ROM has the data cutscene uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

constexpr uint16_t FUNC_9F1F3_FRAMESETS = ADDR_Func_9f1f3__framesets;

namespace sprites {
constexpr uint16_t DRAW_SHADOW = ADDR_OAM_bc000;
constexpr uint16_t DRAW_WITH_SHADOWS = ADDR_OAM_bd7a1;
}

namespace pals {
constexpr RomData LOAD_NORTH = ROM_DATA(Pals_b8200);
}

namespace tables {
constexpr uint16_t MOVE_DEBRIS = ADDR_Data_9ec16;
constexpr uint16_t MOVE_DEBRIS_2 = ADDR_Data_9ec41;
}

} // namespace wl3::cutscenes
