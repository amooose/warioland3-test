// Where the ROM has the data vampire uses.
#pragma once

#include "../named.hpp"

namespace wl3::action_help {

namespace frames {
constexpr uint16_t STATE = ADDR_Frameset_1fd46c;
constexpr uint16_t STATE_2 = ADDR_Frameset_1fd42c;
constexpr uint16_t START = ADDR_Frameset_1fd82e;
}

namespace sprites {
constexpr RomData START = ROM_DATA(OAM_1fd498);
}

} // namespace wl3::action_help
