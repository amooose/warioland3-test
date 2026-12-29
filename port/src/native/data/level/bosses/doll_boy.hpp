// Where the ROM has the data doll_boy uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t INIT = ADDR_DollBoyFunc__Init;
constexpr uint16_t BARREL_PHASE = ADDR_DollBoyFunc__BarrelPhase;
constexpr uint16_t INIT_WALKING_PHASE = ADDR_DollBoyFunc__InitWalkingPhase;
constexpr uint16_t WALKING_PHASE = ADDR_DollBoyFunc__WalkingPhase;
constexpr uint16_t HIT_WARIO = ADDR_DollBoyFunc__HitWario;
constexpr uint16_t WAIT_THEN_DO_NOTHING = ADDR_DollBoyFunc__WaitThenDoNothing;
constexpr uint16_t DO_NOTHING = ADDR_DollBoyFunc__DoNothing;
constexpr uint16_t DEFEATED = ADDR_DollBoyFunc__Defeated;
constexpr uint16_t BARREL_START_DELAY = ADDR_DollBoyBarrelFunc__StartDelay;
constexpr uint16_t BARREL_MAIN = ADDR_DollBoyBarrelFunc__Main;
constexpr uint16_t HAMMER_INIT = ADDR_DollBoyHammerFunc__Init;
constexpr uint16_t HAMMER_UPDATE = ADDR_DollBoyHammerFunc__Update;
constexpr uint16_t HAMMER_HIT_LEFT = ADDR_DollBoyHammerFunc__HitLeft;
constexpr uint16_t HAMMER_HIT_RIGHT = ADDR_DollBoyHammerFunc__HitRight;
constexpr uint16_t SPAWNER_SPAWN = ADDR_HammerPlatformSpawnerFunc__SpawnHammerPlatform;
constexpr uint16_t SPAWNER_DO_NOTHING = ADDR_HammerPlatformSpawnerFunc__DoNothing;
constexpr uint16_t PLATFORM_MOVE_DOWN = ADDR_HammerPlatformFunc__MoveDown;
constexpr uint16_t PLATFORM_MOVE_UP = ADDR_HammerPlatformFunc__MoveUp;

namespace frames {
constexpr uint16_t START = ADDR_Frameset_69632;
constexpr uint16_t FALL = ADDR_Frameset_69646;
constexpr uint16_t BARREL_PHASE = ADDR_Frameset_6963b;
constexpr uint16_t WALKING_PHASE = ADDR_Frameset_6964d;
constexpr uint16_t SET_STUNNED_RIGHT = ADDR_Frameset_69675;
constexpr uint16_t SET_STUNNED_LEFT = ADDR_Frameset_6967a;
constexpr uint16_t STUNNED_RIGHT = ADDR_Frameset_6966a;
constexpr uint16_t STUNNED_LEFT = ADDR_Frameset_69656;
constexpr uint16_t STUNNED_LEFT_2 = ADDR_Frameset_6965f;
constexpr uint16_t WALKING_PHASE_2 = ADDR_Frameset_696b9;
constexpr uint16_t WALKING_PHASE_3 = ADDR_Frameset_696b6;
constexpr uint16_t WALKING_PHASE_4 = ADDR_Frameset_6967f;
constexpr uint16_t WAIT_THEN_DO_NOTHING_RIGHT = ADDR_Frameset_69695;
constexpr uint16_t WAIT_THEN_DO_NOTHING_LEFT = ADDR_Frameset_6969a;
constexpr uint16_t BARREL = ADDR_Frameset_6969f;
constexpr uint16_t BARREL_MAIN = ADDR_Frameset_696a8;
}

namespace tables {
constexpr uint16_t BARREL_PHASE = ADDR_Data_60ba0;
constexpr uint16_t WALKING_PHASE = ADDR_Data_60890;
constexpr uint16_t WALKING_PHASE_2 = ADDR_Data_608a0;
constexpr uint16_t BARREL_MAIN = ADDR_Data_60b80;
constexpr uint16_t BARREL_MAIN_2 = ADDR_Data_60880;
constexpr uint16_t HAMMER_UPDATE_MOVEMENT = ADDR_Data_60ae0;
constexpr uint16_t HAMMER_UPDATE_MOVEMENT_HAMMER_MID_SHORT = ADDR_Data_60b00;
constexpr uint16_t HAMMER_UPDATE_MOVEMENT_HAMMER_MID_LONG = ADDR_Data_60b30;
constexpr uint16_t HAMMER_UPDATE_MOVEMENT_HAMMER_MID_LONG_2 = ADDR_Data_60b60;
}

namespace moves {
constexpr uint16_t SWITCH_DIRECTION = ADDR_Data_60c00;
constexpr uint16_t DEFEATED = ADDR_Data_60bd0;
constexpr uint16_t HAMMER_UPDATE = ADDR_Data_60860;
constexpr uint16_t HAMMER_HIT = ADDR_Data_60040;
}

} // namespace wl3::level
