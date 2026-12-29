// Where the ROM has the data jamano uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t REVEAL = ADDR_JamanoFunc__Func_54d7d;
constexpr uint16_t STARTING = ADDR_JamanoFunc__Func_54daa;
constexpr uint16_t IDLE = ADDR_JamanoFunc__Func_54e0a;
constexpr uint16_t FIGHTING = ADDR_JamanoFunc__Func_54e10;
constexpr uint16_t HAMMERLESS = ADDR_JamanoFunc__Func_54f9d;
constexpr uint16_t STOPPING = ADDR_JamanoFunc__Func_5507b;
constexpr uint16_t STOPPED = ADDR_JamanoFunc__Func_55097;
constexpr uint16_t HAT_LOSS = ADDR_JamanoFunc__Func_550b3;
constexpr uint16_t HATLESS = ADDR_JamanoFunc__Func_550db;
constexpr uint16_t FALLING = ADDR_JamanoFunc__Func_550ff;
constexpr uint16_t HAT_FLYING = ADDR_JamanoHatFunc__Func_55125;
constexpr uint16_t PLATFORM_UPDATE = ADDR_HatPlatformFunc__Func_55194;
constexpr uint16_t SPAWNER_UPDATE = ADDR_SkullSpawnerFunc__Func_5522c;
constexpr uint16_t SKULL_WAITING = ADDR_SkullFunc__Func_5529f;
constexpr uint16_t SKULL_DELAY = ADDR_SkullFunc__Func_552ba;
constexpr uint16_t SKULL_FLYING_OUT = ADDR_SkullFunc__Func_552d4;
constexpr uint16_t SKULL_AT_EDGE = ADDR_SkullFunc__Func_5531c;
constexpr uint16_t SKULL_CIRCLING = ADDR_SkullFunc__Func_55347;
constexpr uint16_t SKULL_KNOCKED_RIGHT = ADDR_SkullFunc__Func_55396;
constexpr uint16_t SKULL_KNOCKED_LEFT = ADDR_SkullFunc__Func_553a0;

namespace frames {
constexpr uint16_t START = ADDR_Frameset_69ce9;
constexpr uint16_t REVEAL = ADDR_Frameset_69cdb;
constexpr uint16_t STARTING_RIGHT = ADDR_Frameset_69ca1;
constexpr uint16_t STARTING_LEFT = ADDR_Frameset_69c1c;
constexpr uint16_t FIGHTING = ADDR_Frameset_69ce0;
constexpr uint16_t FIGHTING_2 = ADDR_Frameset_69c7a;
constexpr uint16_t FIGHTING_3 = ADDR_Frameset_69c92;
constexpr uint16_t HAMMERLESS = ADDR_Frameset_69c40;
constexpr uint16_t HAT_LOSS = ADDR_Frameset_69c4f;
constexpr uint16_t START_2 = ADDR_Frameset_69cef;
constexpr uint16_t AT_EDGE = ADDR_Frameset_69cd6;
constexpr uint16_t CIRCLING = ADDR_Frameset_69cec;
}

namespace moves {
constexpr uint16_t FIGHTING_LEFT = ADDR_Data_60c80;
constexpr uint16_t FIGHTING_RIGHT = ADDR_Data_60c20;
constexpr uint16_t FALLING = ADDR_Data_60d20;
constexpr uint16_t FLYING_OUT_ID = ADDR_Data_60d00;
constexpr uint16_t FLYING_OUT_NOT_ID = ADDR_Data_60ce0;
}

namespace pals {
constexpr uint16_t HAMMER_RANGE = ADDR_Pals_55551;
constexpr uint16_t HAMMER_RANGE_2 = ADDR_Pals_55591;
constexpr uint16_t HAMMER_RANGE_3 = ADDR_Pals_55511;
constexpr uint16_t HAMMER_RANGE_4 = ADDR_Pals_555d1;
}

} // namespace wl3::level
