// Where the ROM has the data prologue uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_86a0d);
constexpr RomData STEP = ROM_DATA(Pals_86a8d);
constexpr uint16_t STEP_2 = ADDR_Pals_869cd;
}

namespace tables {
constexpr uint16_t LOAD = ADDR_Data_ac9f5;
constexpr uint16_t LOAD_2 = ADDR_Data_ac9ff;
constexpr uint16_t BOUNCE = ADDR_Data_aed06;
}

} // namespace wl3::overworld
