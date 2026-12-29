// Where the ROM has the data wormwould uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t INIT = ADDR_WormwouldFunc__Init;
constexpr uint16_t DO_NOTHING = ADDR_WormwouldFunc__DoNothing;
constexpr uint16_t MAIN = ADDR_WormwouldFunc__Main;
constexpr uint16_t UNDERGROUND = ADDR_WormwouldFunc__Underground;
constexpr uint16_t DEFEATED_RAISE = ADDR_WormwouldFunc__DefeatedRaise;
constexpr uint16_t DEFEATED_WAIT = ADDR_WormwouldFunc__DefeatedWait;
constexpr uint16_t DEFEATED_FALL = ADDR_WormwouldFunc__DefeatedFall;
constexpr uint16_t ROLLING_ROCK_MOVE_LEFT = ADDR_RollingRockFunc_Left__MoveLeft;
constexpr uint16_t ROLLING_ROCK_MOVE_RIGHT = ADDR_RollingRockFunc_Right__MoveRight;
constexpr uint16_t ROLLING_ROCK_HIT = ADDR_RollingRockFunc__Hit;
constexpr uint16_t PALM_TREE_SPAWN_TREES = ADDR_PalmTreeSpawnerFunc__SpawnTrees;
constexpr uint16_t PALM_TREE_SPAWNER_WAIT = ADDR_PalmTreeSpawnerFunc__Wait;
constexpr uint16_t PALM_TREE_UPDATE = ADDR_PalmTreeFunc__Update;

namespace frames {
constexpr uint16_t START = ADDR_Frameset_696ce;
constexpr uint16_t CHANGE_SIDE_RIGHT = ADDR_Frameset_6970a;
constexpr uint16_t SET_BURROWING = ADDR_Frameset_69734;
constexpr uint16_t SET_BURROWING_2 = ADDR_Frameset_69701;
constexpr uint16_t START_SHOOT = ADDR_Frameset_69713;
constexpr uint16_t START_SHOOT_2 = ADDR_Frameset_696d7;
constexpr uint16_t MAIN = ADDR_Frameset_696bc;
constexpr uint16_t MAIN_2 = ADDR_Frameset_696c5;
constexpr uint16_t MAIN_3 = ADDR_Frameset_6971c;
constexpr uint16_t MAIN_4 = ADDR_Frameset_696e0;
constexpr uint16_t MAIN_5 = ADDR_Frameset_69721;
constexpr uint16_t MAIN_6 = ADDR_Frameset_696e5;
constexpr uint16_t MAIN_7 = ADDR_Frameset_69726;
constexpr uint16_t MAIN_8 = ADDR_Frameset_696ea;
constexpr uint16_t DEFEATED_RAISE = ADDR_Frameset_6972f;
constexpr uint16_t DEFEATED_RAISE_2 = ADDR_Frameset_696f3;
}

namespace moves {
constexpr uint16_t MAIN = ADDR_Data_60dd0;
constexpr uint16_t DEFEATED_FALL = ADDR_Data_60180;
constexpr uint16_t ROCK_HIT = ADDR_Data_60180;
}

namespace tables {
constexpr uint16_t ROCK_VAR1 = ADDR_Data_60900;
constexpr uint16_t ROCK_NOT_VAR1 = ADDR_Data_608b0;
}

} // namespace wl3::level
