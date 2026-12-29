// Where the ROM has the data torch_forest uses.
#pragma once

#include "../named.hpp"

namespace wl3::cutscenes {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_b8240);
constexpr RomData LOAD_2 = ROM_DATA(Pals_b8f40);
}

namespace frames {
constexpr uint16_t PLAY = ADDR_Func_9f508__framesets;
}

namespace sprites {
constexpr uint16_t PLAY = ADDR_OAM_be2d9;
}

} // namespace wl3::cutscenes
