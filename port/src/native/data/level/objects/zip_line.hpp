// Where the ROM has the data zip_line uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t RESET = ADDR_ZipLineFunc__Func_49356;
constexpr uint16_t IDLE = ADDR_ZipLineFunc__Func_49369;
constexpr uint16_t RIDING = ADDR_ZipLineFunc__Func_493dc;
constexpr uint16_t LET_GO = ADDR_ZipLineFunc__Func_49405;
constexpr uint16_t STOPPED = ADDR_ZipLineFunc__Func_49412;

namespace frames {
constexpr uint16_t RESET = ADDR_Frameset_691c4;
constexpr uint16_t STOP = ADDR_Frameset_691db;
constexpr uint16_t IDLE_RIGHT = ADDR_Frameset_691d2;
constexpr uint16_t IDLE_LEFT = ADDR_Frameset_691c9;
}

} // namespace wl3::level
