// Where the ROM has the data electric_lamp uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t DISCHARGED = ADDR_ElectricLampFunc__Discharged;
constexpr uint16_t CHARGING = ADDR_ElectricLampFunc__Charging;
constexpr uint16_t GO_LEFT = ADDR_ElectricLampSparkFunc__GoLeft;
constexpr uint16_t GO_RIGHT = ADDR_ElectricLampSparkFunc__GoRight;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_68cc4;
constexpr uint16_t DISCHARGED = ADDR_Frameset_68ccd;
constexpr uint16_t SPARK = ADDR_Frameset_68ca0;
}

namespace moves {
constexpr uint16_t SPARK = ADDR_Data_60040;
}

} // namespace wl3::level
