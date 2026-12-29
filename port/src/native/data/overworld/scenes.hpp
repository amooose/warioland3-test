// Where the ROM has the data scenes uses.
#pragma once

#include "../named.hpp"

namespace wl3::overworld {

namespace pals {
constexpr RomData ACTION = ROM_DATA(Pals_848e0);
}

namespace code {
constexpr uint8_t SCENES = BANK_Func_81dce;
}

} // namespace wl3::overworld
