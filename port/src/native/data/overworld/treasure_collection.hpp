// Where the ROM has the data treasure_collection uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

constexpr uint16_t CELL_Y = ADDR_GetCollectionCellCoords__y_coords;
constexpr uint16_t CELL_X = ADDR_GetCollectionCellCoords__x_coords;
constexpr uint16_t LINK_ROW_Y = ADDR_Func_9a78e__table_1;
constexpr uint16_t LINK_COL_X = ADDR_Func_9a78e__table_2;
constexpr uint16_t CELL_MAP_LOW = ADDR_ApplyPageTreasuresPals__lo_map_addresses;

namespace pals {
constexpr RomData INIT = ROM_DATA(Pals_9ad45);
constexpr RomData INIT_2 = ROM_DATA(Pals_9ad05);
}

namespace sprites {
constexpr uint16_t ANIMATE = ADDR_OAM_9ac5d;
}

} // namespace wl3::overworld
