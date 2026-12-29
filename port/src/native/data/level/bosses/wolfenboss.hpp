// Where the ROM has the data wolfenboss uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t WHISP_WAITING = ADDR_WolfenbossFunc__WhispWaiting;
constexpr uint16_t WHISP_RISING = ADDR_WolfenbossFunc__WhispRising;
constexpr uint16_t SMOKE_ENTRANCE = ADDR_WolfenbossFunc__SmokeEntrance;
constexpr uint16_t EMERGE_FROM_SMOKE = ADDR_WolfenbossFunc__EmergeFromSmoke;
constexpr uint16_t START_WAIT = ADDR_WolfenbossFunc__StartWait;
constexpr uint16_t SMOKE_EXIT = ADDR_WolfenbossFunc__SmokeExit;
constexpr uint16_t DISAPPEAR = ADDR_WolfenbossFunc__Disappear;
constexpr uint16_t MAIN = ADDR_WolfenbossFunc__Main;
constexpr uint16_t DEFEAT_FALL = ADDR_WolfenbossFunc__DefeatFall;
constexpr uint16_t SPIRAL_GROW = ADDR_MagicSpiralFunc__Grow;
constexpr uint16_t SPIRAL_MOVE = ADDR_MagicSpiralFunc__Move;
constexpr uint16_t SPIRAL_DISAPPEAR = ADDR_MagicSpiralFunc__Disappear;
constexpr uint16_t PLATFORM_WAIT_OPEN = ADDR_WolfenbossPlatformFunc__WaitOpen;
constexpr uint16_t PLATFORM_OPEN = ADDR_WolfenbossPlatformFunc__Open;
constexpr uint16_t PLATFORM_DISAPPEAR = ADDR_WolfenbossPlatformFunc__Disappear;
constexpr uint16_t KURI_LANDED = ADDR_KuriFunc__Landed;
constexpr uint16_t KURI_LAUNCHED = ADDR_KuriFunc__Launched;
constexpr uint16_t IGAGURI_FALL = ADDR_IgaguriFunc__Fall;
constexpr uint16_t IGAGURI_BOUNCE = ADDR_IgaguriFunc__Bounce;
constexpr uint16_t IGAGURI_HATCH = ADDR_IgaguriFunc__Hatch;

namespace frames {
constexpr uint16_t START = ADDR_Frameset_69e97;
constexpr uint16_t WHISP_WAITING = ADDR_Frameset_69ea0;
constexpr uint16_t WHISP_RISING = ADDR_Frameset_69ea9;
constexpr uint16_t SMOKE_ENTRANCE = ADDR_Frameset_69e0e;
constexpr uint16_t EMERGE_FROM_SMOKE = ADDR_Frameset_69dcb;
constexpr uint16_t START_WAIT = ADDR_Frameset_69dec;
constexpr uint16_t START_MOVEMENT_RIGHT = ADDR_Frameset_69de7;
constexpr uint16_t DEFEATED = ADDR_Frameset_69e05;
constexpr uint16_t MOVEMENT_RIGHT = ADDR_Frameset_69df6;
constexpr uint16_t MOVEMENT_LEFT = ADDR_Frameset_69df1;
constexpr uint16_t MOVEMENT_RIGHT_2 = ADDR_Frameset_69dde;
constexpr uint16_t MOVEMENT_LEFT_2 = ADDR_Frameset_69dd5;
constexpr uint16_t MAIN_RIGHT = ADDR_Frameset_69e1f;
constexpr uint16_t MAIN_LEFT = ADDR_Frameset_69e85;
constexpr uint16_t MAIN_RIGHT_2 = ADDR_Frameset_69e8e;
constexpr uint16_t MAIN_RIGHT_3 = ADDR_Frameset_69e00;
constexpr uint16_t MAIN_LEFT_2 = ADDR_Frameset_69dfb;
constexpr uint16_t SPIRAL_GROW = ADDR_Frameset_69e39;
constexpr uint16_t SPIRAL_GROW_2 = ADDR_Frameset_69e42;
constexpr uint16_t SPIRAL_VANISH = ADDR_Frameset_69eb2;
constexpr uint16_t PLATFORM = ADDR_Frameset_69e72;
constexpr uint16_t KURI_LANDED = ADDR_Frameset_69e60;
constexpr uint16_t IGAGURI = ADDR_Frameset_69e80;
constexpr uint16_t IGAGURI_2 = ADDR_Frameset_69e4b;
constexpr uint16_t IGAGURI_HATCH = ADDR_Frameset_69e59;
}

namespace moves {
constexpr uint16_t WHISP_WAITING = ADDR_Data_60650;
constexpr uint16_t MOVEMENT = ADDR_Data_604c0;
constexpr uint16_t DEFEAT_FALL = ADDR_Data_60da0;
constexpr uint16_t KURI_2 = ADDR_Data_60d60;
constexpr uint16_t IGAGURI_FALL = ADDR_Data_60d80;
constexpr uint16_t IGAGURI_BOUNCE = ADDR_Data_60e00;
}

} // namespace wl3::level
