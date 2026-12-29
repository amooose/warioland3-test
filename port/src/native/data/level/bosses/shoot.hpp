// Where the ROM has the data shoot uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t START_WAIT = ADDR_ShootFunc__StartWait;
constexpr uint16_t TAUNT = ADDR_ShootFunc__Taunt;
constexpr uint16_t MAIN = ADDR_ShootFunc__Main;
constexpr uint16_t BALL_FORM = ADDR_ShootFunc__BallForm;
constexpr uint16_t DEFEAT_RISE = ADDR_ShootFunc__DefeatRise;
constexpr uint16_t DEFEAT_SUSPEND = ADDR_ShootFunc__DefeatSuspendAndFall;
constexpr uint16_t GK_MAIN = ADDR_GKTortoiseFunc__Main;
constexpr uint16_t PLATFORM_MOVE_LEFT = ADDR_GKTortoisePlatformFunc__MoveLeft;
constexpr uint16_t PLATFORM_MOVE_UP_AND_DOWN = ADDR_GKTortoisePlatformFunc__MoveUpAndDown;
constexpr uint16_t SHOOT_UPDATE_SCORE = ADDR_ShootGoalCounterFunc__UpdateScore;
constexpr uint16_t WARIO_UPDATE_SCORE = ADDR_WarioGoalCounterFunc__UpdateScore;

namespace frames {
constexpr uint16_t START = ADDR_Frameset_69f7c;
constexpr uint16_t SET_STANDING_RIGHT = ADDR_Frameset_6a03a;
constexpr uint16_t SET_STANDING_LEFT = ADDR_Frameset_6a022;
constexpr uint16_t INTERACTED_WITH_BALL_WARIO = ADDR_Frameset_69ffd;
constexpr uint16_t STEPPED_ON = ADDR_Frameset_69f5d;
constexpr uint16_t STILL_MORE_GOALS_NEEDED_RIGHT = ADDR_Frameset_69f40;
constexpr uint16_t STILL_MORE_GOALS_NEEDED_LEFT = ADDR_Frameset_69f35;
constexpr uint16_t STILL_MORE_GOALS_NEEDED_RIGHT_2 = ADDR_Frameset_6a04f;
constexpr uint16_t STILL_MORE_GOALS_NEEDED_LEFT_2 = ADDR_Frameset_6a037;
constexpr uint16_t RUN_RIGHT = ADDR_Frameset_6a043;
constexpr uint16_t RUN_LEFT = ADDR_Frameset_6a02b;
constexpr uint16_t RUN_RIGHT_SHOOTPHASE_JUMPING_DOWN = ADDR_Frameset_6a04c;
constexpr uint16_t RUN_LEFT_SHOOTPHASE_JUMPING_DOWN = ADDR_Frameset_6a034;
constexpr uint16_t RUN_RIGHT_SHOOTPHASE_JUMPING_DOWN_2 = ADDR_Frameset_6a049;
constexpr uint16_t RUN_LEFT_SHOOTPHASE_JUMPING_DOWN_2 = ADDR_Frameset_6a031;
constexpr uint16_t RUN_RIGHT_SHOOTPHASE_JUMPING_DOWN_3 = ADDR_Frameset_6a046;
constexpr uint16_t RUN_LEFT_SHOOTPHASE_JUMPING_DOWN_3 = ADDR_Frameset_6a02e;
constexpr uint16_t RUN = ADDR_Frameset_6a000;
constexpr uint16_t RUN_SHOOTPHASE_PREKICK_ANIMATION = ADDR_Frameset_69f54;
constexpr uint16_t RUN_SHOOTPHASE_KICKING = ADDR_Frameset_6a00b;
constexpr uint16_t STAY_CURLED = ADDR_Frameset_69f93;
constexpr uint16_t STAY_CURLED_2 = ADDR_Frameset_69f66;
constexpr uint16_t KICK_RIGHT = ADDR_Frameset_69f9f;
constexpr uint16_t KICK_NOT_RIGHT = ADDR_Frameset_69fa4;
constexpr uint16_t SET_DEFEATED = ADDR_Frameset_69f8a;
constexpr uint16_t KICKED = ADDR_Frameset_69f9a;
constexpr uint16_t DEFEAT_RISE = ADDR_Frameset_69f6f;
constexpr uint16_t START_2 = ADDR_Frameset_69fed;
constexpr uint16_t SET_DUCKING = ADDR_Frameset_6a017;
constexpr uint16_t CATCH_BALL = ADDR_Frameset_69fba;
constexpr uint16_t STAND_BACK = ADDR_Frameset_69fcf;
constexpr uint16_t RESET = ADDR_Frameset_69fa9;
constexpr uint16_t MEET = ADDR_Frameset_69ff2;
constexpr uint16_t RUN_2 = ADDR_Frameset_6a00e;
constexpr uint16_t PLATFORM = ADDR_Frameset_69fdc;
}

namespace moves {
constexpr uint16_t RUN = ADDR_Data_603d0;
constexpr uint16_t RUN_SHOOTPHASE_JUMPING_DOWN = ADDR_Data_603e0;
constexpr uint16_t RUN_SHOOTPHASE_PREKICK_JUMP = ADDR_Data_54000;
constexpr uint16_t STAY_CURLED = ADDR_Data_60e40;
constexpr uint16_t DEFEAT_RISE = ADDR_Data_60e90;
constexpr uint16_t DEFEAT_SUSPEND = ADDR_Data_60ea0;
}

namespace tables {
constexpr uint16_t MOVE_WARIO_BALL_AFTER_KICK = ADDR_Data_54010;
constexpr uint16_t KICKED_VAR2 = ADDR_Data_60e70;
constexpr uint16_t KICKED_NOT_VAR2 = ADDR_Data_60e20;
}

} // namespace wl3::level
