// Where the ROM has the data best_times uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

constexpr uint16_t TIME_POSITIONS = ADDR_PrintBestTimes___table_width_u18; // .bg_map_address_table

namespace pals {
constexpr RomData INIT = ROM_DATA(Pals_158b63);
}

} // namespace wl3::overworld
