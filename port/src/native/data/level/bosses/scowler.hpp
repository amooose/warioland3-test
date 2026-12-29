// Where the ROM has the data scowler uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t START = ADDR_ScowlerFunc__Func_54520;
constexpr uint16_t LEAVING = ADDR_ScowlerFunc__Func_54542;
constexpr uint16_t WALKING = ADDR_ScowlerFunc__Func_5458a;
constexpr uint16_t SINKING = ADDR_ScowlerFunc__Func_546e0;
constexpr uint16_t UNDERWATER = ADDR_ScowlerFunc__Func_54770;
constexpr uint16_t HURT = ADDR_ScowlerFunc__Func_54806;
constexpr uint16_t HURT_SINKING = ADDR_ScowlerFunc__Func_54853;
constexpr uint16_t RISING = ADDR_ScowlerFunc__Func_5487d;
constexpr uint16_t DEFEATED_RISING = ADDR_ScowlerFunc__Func_548c5;
constexpr uint16_t DEFEATED_SINKING = ADDR_ScowlerFunc__Func_5490b;
constexpr uint16_t DEFEATED_GONE = ADDR_ScowlerFunc__Func_54931;
constexpr uint16_t RING_SPAWN = ADDR_FloatingRingSpawnerFunc__Func_54997;
constexpr uint16_t RING_SPAWNER_DONE = ADDR_FloatingRingSpawnerFunc__Func_549ab;
constexpr uint16_t RING_RISING = ADDR_FloatingRingFunc__Func_549c7;
constexpr uint16_t RING_WAITING = ADDR_FloatingRingFunc__Func_549ee;
constexpr uint16_t RING_UP = ADDR_FloatingRingFunc__Func_54a02;
constexpr uint16_t RING_DOWN = ADDR_FloatingRingFunc__Func_54a2d;
constexpr uint16_t TENTACLE_UPDATE = ADDR_ScrowlerTentacleFunc__Func_54a97;
constexpr uint16_t INK_VANISH = ADDR_InkFunc__Func_54bf8;

namespace frames {
constexpr uint16_t START = ADDR_Frameset_69a5f;
constexpr uint16_t LEAVING = ADDR_Frameset_69b03;
constexpr uint16_t STAND = ADDR_Frameset_69a68;
constexpr uint16_t WALKING = ADDR_Frameset_69a7a;
constexpr uint16_t WALKING_2 = ADDR_Frameset_69a71;
constexpr uint16_t WALKING_3 = ADDR_Frameset_69a95;
constexpr uint16_t SINKING = ADDR_Frameset_69ab3;
constexpr uint16_t SURFACE = ADDR_Frameset_69aa8;
constexpr uint16_t UNDERWATER = ADDR_Frameset_69abc;
constexpr uint16_t HURT = ADDR_Frameset_69ac3;
constexpr uint16_t HURT_2 = ADDR_Frameset_69b08;
constexpr uint16_t INK = ADDR_Frameset_69af5;
}

namespace moves {
constexpr uint16_t SINKING = ADDR_Data_60a60;
constexpr uint16_t HURT_SINKING = ADDR_Data_60a70;
constexpr uint16_t DEFEATED_SINKING = ADDR_Data_60a80;
constexpr uint16_t DEFEATED_GONE = ADDR_Data_60a90;
}

namespace pals {
constexpr uint16_t DEFEATED_GONE = ADDR_Pals_54c87;
constexpr uint16_t DEFEATED_GONE_2 = ADDR_Pals_54cb7;
constexpr uint16_t FLASHES = ADDR_Pals_54c9f;
constexpr uint16_t FLASHES_2 = ADDR_Pals_54cf7;
}

} // namespace wl3::level
