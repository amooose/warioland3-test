// Where the ROM has the data torch uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t LIT = ADDR_FlameBlockTorchUpdate__Update;
constexpr uint16_t NO_EMBERS = ADDR_TorchNoEmbersFunc__Update;
constexpr uint16_t BURNING = ADDR_TorchFunc__Update;
constexpr uint16_t EMBER_OUT = ADDR_TorchEmberCommonFunc__Destroy;

namespace frames {
constexpr uint16_t TORCH_2 = ADDR_Frameset_68360;
constexpr uint16_t FLAME_BLOCK_TORCH_2 = ADDR_Frameset_68369;
constexpr uint16_t EMBER = ADDR_Frameset_68359;
}

namespace moves {
constexpr uint16_t EMBER_TOWARDS_WARIO = ADDR_Data_60320;
}

} // namespace wl3::level
