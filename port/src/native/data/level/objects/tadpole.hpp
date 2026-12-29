// Where the ROM has the data tadpole uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t SPAWNER_WAIT = ADDR_TadpoleSpawnerFunc__Func_49e4b;
constexpr uint16_t SPAWNER_DONE = ADDR_TadpoleSpawnerFunc__Func_49e7f;
constexpr uint16_t HIDDEN = ADDR_TadpoleFunc__Func_49eb3;
constexpr uint16_t READY = ADDR_TadpoleFunc__Func_49ece;
constexpr uint16_t LEAPING = ADDR_TadpoleFunc__Func_49f34;
constexpr uint16_t SPLASHED = ADDR_TadpoleFunc__Func_49fb5;

namespace frames {
constexpr uint16_t HIDDEN = ADDR_Frameset_69a33;
constexpr uint16_t READY = ADDR_Frameset_69a3d;
constexpr uint16_t READY_2 = ADDR_Frameset_69a1a;
constexpr uint16_t KNOCKED = ADDR_Frameset_69a30;
constexpr uint16_t LEAPING = ADDR_Frameset_69a1d;
constexpr uint16_t LEAPING_2 = ADDR_Frameset_69a26;
}

namespace moves {
constexpr uint16_t LEAPING = ADDR_Data_60a20;
constexpr uint16_t LEAPING_2 = ADDR_Data_60a40;
}

} // namespace wl3::level
