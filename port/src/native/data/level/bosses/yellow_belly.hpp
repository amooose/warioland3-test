// Where the ROM has the data yellow_belly uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t FADE_1 = ADDR_YellowBellyBodyFunc__Func_5139d;
constexpr uint16_t FADE_2 = ADDR_YellowBellyBodyFunc__Func_513bf;
constexpr uint16_t FADE_3 = ADDR_YellowBellyBodyFunc__Func_513d9;
constexpr uint16_t MUSIC_START = ADDR_YellowBellyBodyFunc__Func_513fb;
constexpr uint16_t RISING = ADDR_YellowBellyBodyFunc__Func_51419;
constexpr uint16_t SHOOTING = ADDR_YellowBellyBodyFunc__Func_514a4;
constexpr uint16_t STRANDED = ADDR_YellowBellyBodyFunc__Func_51572;
constexpr uint16_t TO_PUMP = ADDR_YellowBellyBodyFunc__Func_515dd;
constexpr uint16_t SWIMMING = ADDR_YellowBellyBodyFunc__Func_51652;
constexpr uint16_t SINKING = ADDR_YellowBellyBodyFunc__Func_5178c;
constexpr uint16_t HURT = ADDR_YellowBellyBodyFunc__Func_517ee;
constexpr uint16_t DEFEATED = ADDR_YellowBellyBodyFunc__Func_5184a;
constexpr uint16_t HEAD_UPDATE = ADDR_YellowBellyHeadFunc__Func_51b7b;
constexpr uint16_t PLATFORM_UPDATE = ADDR_YellowBellyPlatformFunc__Func_51c3f;
constexpr uint16_t PUMP_FALLING = ADDR_PumpFunc__Func_518c6;
constexpr uint16_t PUMP_LANDED = ADDR_PumpFunc__Func_51947;

namespace frames {
constexpr uint16_t START = ADDR_Frameset_69780;
constexpr uint16_t AIM_VDIR = ADDR_Frameset_697a1;
constexpr uint16_t AIM_NOT_VDIR = ADDR_Frameset_69792;
constexpr uint16_t AIM = ADDR_Frameset_697b0;
constexpr uint16_t AIM_2 = ADDR_Frameset_697bb;
constexpr uint16_t SWIM_ON_VDIR = ADDR_Frameset_697eb;
constexpr uint16_t SWIM_ON_NOT_VDIR = ADDR_Frameset_697e6;
constexpr uint16_t SWIM_ON_VDIR_2 = ADDR_Frameset_69789;
constexpr uint16_t STRANDED_START = ADDR_Frameset_697c6;
constexpr uint16_t HIT = ADDR_Frameset_697d5;
constexpr uint16_t HIT_2 = ADDR_Frameset_69845;
constexpr uint16_t PLATFORM = ADDR_Frameset_69893;
constexpr uint16_t PLATFORM_UPDATE = ADDR_Frameset_69896;
constexpr uint16_t PUMP_FALLING = ADDR_Frameset_6987f;
constexpr uint16_t PUMP_LANDED = ADDR_Frameset_69882;
}

namespace pals {
constexpr uint16_t STRANDED = ADDR_Pals_51cb1;
constexpr uint16_t STRANDED_2 = ADDR_Pals_51cc9;
constexpr uint16_t HURT = ADDR_Pals_51ce1;
}

namespace moves {
constexpr uint16_t SWIMMING = ADDR_Data_60950;
constexpr uint16_t PUMP_FALLING = ADDR_Data_609e0;
constexpr uint16_t PUMP_LANDED_LEFT = ADDR_Data_60a10;
constexpr uint16_t PUMP_LANDED_RIGHT = ADDR_Data_60a00;
constexpr uint16_t PUMP_LANDED = ADDR_Data_60040;
}

namespace sprites {
constexpr uint16_t HURT = ADDR_OAM_191940;
constexpr uint16_t HURT_2 = ADDR_OAM_191f04;
}

namespace code {
constexpr uint16_t ARROW_FLYING = ADDR_YellowBellyArrowFunc__Func_51b16;
constexpr uint16_t PLATFORM_UPDATE = ADDR_Func_51c77;
}

} // namespace wl3::level
