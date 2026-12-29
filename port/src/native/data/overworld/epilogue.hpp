// Where the ROM has the data epilogue uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

constexpr uint16_t PALS_AF35E = ADDR_Func_af13c__Pals_af35e; // .Pals_af35e: the gifts'

namespace pals {
constexpr RomData LOAD = ROM_DATA(Pals_86add);
constexpr RomData LOAD_2 = ROM_DATA(Pals_86b1d);
constexpr RomData STEP = ROM_DATA(Pals_869cd);
}

namespace tables {
constexpr uint16_t MUSIC_BOXES = ADDR_Data_aca04;
constexpr uint16_t BOUNCE_WARIO = ADDR_Data_aed06;
}

} // namespace wl3::overworld
