// Where the ROM has the data muddee uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t HIDDEN = ADDR_MuddeeFunc__Func_5564e;
constexpr uint16_t SURFACING = ADDR_MuddeeFunc__Func_55676;
constexpr uint16_t LURKING = ADDR_MuddeeFunc__Func_55696;
constexpr uint16_t LEAPING = ADDR_MuddeeFunc__Func_556f0;
constexpr uint16_t FIGHTING = ADDR_MuddeeFunc__Func_55711;
constexpr uint16_t DEFEATED = ADDR_MuddeeFunc__Func_55ba7;
constexpr uint16_t T1_WAITING = ADDR_Turtle1Func__Func_55c7d;
constexpr uint16_t T1_SWIMMING = ADDR_Turtle1Func__Func_55c91;
constexpr uint16_t T1_STOPPED = ADDR_Turtle1Func__Func_55cdd;
constexpr uint16_t T1_DIVING = ADDR_Turtle1Func__Func_55cf9;
constexpr uint16_t T1_UNDER = ADDR_Turtle1Func__Func_55d18;
constexpr uint16_t T1_RESURFACING = ADDR_Turtle1Func__Func_55d4c;
constexpr uint16_t TC_SWIMMING = ADDR_TurtleCommonFunc__Func_55d90;
constexpr uint16_t TC_STOPPED = ADDR_TurtleCommonFunc__Func_55de0;

namespace frames {
constexpr uint16_t START = ADDR_Frameset_69d73;
constexpr uint16_t SURFACING = ADDR_Frameset_69d85;
constexpr uint16_t LURKING = ADDR_Frameset_69cf2;
constexpr uint16_t FIGHTING = ADDR_Frameset_69d48;
constexpr uint16_t FIGHTING_2 = ADDR_Frameset_69d4d;
constexpr uint16_t FIGHTING_RIGHT = ADDR_Frameset_69d52;
constexpr uint16_t FIGHTING_LEFT = ADDR_Frameset_69d57;
constexpr uint16_t HIT = ADDR_Frameset_69d6a;
constexpr uint16_t HIT_2 = ADDR_Frameset_69dc0;
constexpr uint16_t SWIM_UP = ADDR_Frameset_69d04;
constexpr uint16_t SWIM_UP_2 = ADDR_Frameset_69d16;
constexpr uint16_t SWIM_UP_3 = ADDR_Frameset_69d2f;
constexpr uint16_t SWIM_SIDE_LEFT = ADDR_Frameset_69cfb;
constexpr uint16_t SWIM_SIDE_RIGHT = ADDR_Frameset_69d0d;
constexpr uint16_t CHARGE_LEFT = ADDR_Frameset_69d8e;
constexpr uint16_t CHARGE_RIGHT = ADDR_Frameset_69da7;
constexpr uint16_t BOX = ADDR_Frameset_69d5c;
constexpr uint16_t SWIMMING1 = ADDR_Frameset_69d65;
}

namespace pals {
constexpr uint16_t HIDDEN = ADDR_Pals_55e46;
}

namespace moves {
constexpr uint16_t LEAPING = ADDR_Data_60d30;
constexpr uint16_t HIT = ADDR_Data_60d40;
constexpr uint16_t DEFEATED = ADDR_Data_60180;
}

} // namespace wl3::level
