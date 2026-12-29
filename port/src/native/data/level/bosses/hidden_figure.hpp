// Where the ROM has the data hidden_figure uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t START = ADDR_HiddenFigureFunc__Func_4cb9e;
constexpr uint16_t MAIN = ADDR_HiddenFigureFunc__Func_4cbc4;
constexpr uint16_t DEFEATED = ADDR_HiddenFigureFunc__Func_4cdbc;
constexpr uint16_t CRUMBLE = ADDR_HiddenFigureFunc__Func_4ce01;
constexpr uint16_t FACE_HURT = ADDR_HiddenFigureFaceFunc__Func_4cf13;
constexpr uint16_t FACE_DEFEATED = ADDR_HiddenFigureFaceFunc__Func_4cf3f;
constexpr uint16_t FACE_LAUGH = ADDR_HiddenFigureFaceFunc__Func_4cf55;
constexpr uint16_t L_REST = ADDR_HiddenFigureLeftHandFunc__Func_4d0c7;
constexpr uint16_t L_STING = ADDR_HiddenFigureLeftHandFunc__Func_4d164;
constexpr uint16_t L_BACK = ADDR_HiddenFigureLeftHandFunc__Func_4d19e;
constexpr uint16_t L_SLAM = ADDR_HiddenFigureLeftHandFunc__Func_4d1b1;
constexpr uint16_t L_SWEEP = ADDR_HiddenFigureLeftHandFunc__Func_4d2c8;
constexpr uint16_t L_HOLD = ADDR_HiddenFigureLeftHandFunc__Func_4d379;
constexpr uint16_t L_DEFEATED = ADDR_HiddenFigureLeftHandFunc__Func_4d37f;
constexpr uint16_t L_RISE = ADDR_HiddenFigureLeftHandFunc__Func_4d39b;
constexpr uint16_t R_REST = ADDR_HiddenFigureRightHandFunc__Func_4d3c8;
constexpr uint16_t R_STING = ADDR_HiddenFigureRightHandFunc__Func_4d465;
constexpr uint16_t R_BACK = ADDR_HiddenFigureRightHandFunc__Func_4d49f;
constexpr uint16_t R_SLAM = ADDR_HiddenFigureRightHandFunc__Func_4d4b2;
constexpr uint16_t R_SWEEP = ADDR_HiddenFigureRightHandFunc__Func_4d571;
constexpr uint16_t R_HOLD = ADDR_HiddenFigureRightHandFunc__Func_4d622;
constexpr uint16_t R_DEFEATED = ADDR_HiddenFigureRightHandFunc__Func_4d628;
constexpr uint16_t R_SINK = ADDR_HiddenFigureRightHandFunc__Func_4d644;
constexpr uint16_t STUNNED = ADDR_HiddenFigureRightHandFunc__Func_4d655;

namespace frames {
constexpr uint16_t START = ADDR_Frameset_6a06c;
constexpr uint16_t FACE_HURT = ADDR_Frameset_6a092;
constexpr uint16_t FACE_HURT_2 = ADDR_Frameset_6a08d;
constexpr uint16_t FACE_HURT_3 = ADDR_Frameset_6a097;
constexpr uint16_t FACE = ADDR_Frameset_6a07a;
constexpr uint16_t FACE_2 = ADDR_Frameset_6a07f;
constexpr uint16_t FACE_3 = ADDR_Frameset_6a084;
constexpr uint16_t FACE_LAUGH = ADDR_Frameset_6a071;
constexpr uint16_t REST_RIGHT = ADDR_Frameset_6a131;
constexpr uint16_t REST_LEFT = ADDR_Frameset_6a128;
constexpr uint16_t HAND_REST_RIGHT = ADDR_Frameset_6a0fe;
constexpr uint16_t HAND_REST_LEFT = ADDR_Frameset_6a0d4;
constexpr uint16_t HAND_REST_RIGHT_2 = ADDR_Frameset_6a145;
constexpr uint16_t HAND_REST_LEFT_2 = ADDR_Frameset_6a13a;
constexpr uint16_t HAND_REST_RIGHT_3 = ADDR_Frameset_6a0c8;
constexpr uint16_t HAND_REST_LEFT_3 = ADDR_Frameset_6a0bc;
constexpr uint16_t LEFT_SLAM = ADDR_Frameset_6a0f2;
constexpr uint16_t LEFT_SLAM_2 = ADDR_Frameset_6a0ef;
constexpr uint16_t LEFT_SLAM_3 = ADDR_Frameset_6a0c3;
constexpr uint16_t RIGHT_SLAM = ADDR_Frameset_6a11c;
constexpr uint16_t RIGHT_SLAM_2 = ADDR_Frameset_6a119;
constexpr uint16_t RIGHT_SLAM_3 = ADDR_Frameset_6a0cf;
constexpr uint16_t HAND_SWEEP_RIGHT = ADDR_Frameset_6a0b7;
constexpr uint16_t HAND_SWEEP_LEFT = ADDR_Frameset_6a0b2;
}

namespace tables {
constexpr uint16_t HAND_ATTACK = ADDR_Data_4c000;
constexpr uint16_t RUN_X07 = ADDR_Data_4c580;
constexpr uint16_t RUN_X08 = ADDR_Data_4c680;
constexpr uint16_t RUN_NOT_X08 = ADDR_Data_4c180;
constexpr uint16_t RUN = ADDR_Data_4c080;
constexpr uint16_t RUN_P_RIGHT = ADDR_Data_4c100;
constexpr uint16_t LEFT_SLAM_X07 = ADDR_Data_4c600;
constexpr uint16_t LEFT_SLAM_NOT_X07 = ADDR_Data_4c400;
}

namespace pals {
constexpr uint16_t FLASH = ADDR_Pals_4d04b;
constexpr uint16_t FLASH_X02 = ADDR_Pals_4d01b;
constexpr uint16_t FLASH_NOT_X02 = ADDR_Pals_4d07b;
}

namespace moves {
constexpr uint16_t HAND_STING = ADDR_Data_4c540;
constexpr uint16_t HAND_BACK = ADDR_Data_4c500;
constexpr uint16_t LEFT_SLAM = ADDR_Data_4c700;
constexpr uint16_t LEFT_SLAM_2 = ADDR_Data_4c800;
constexpr uint16_t LEFT_SLAM_3 = ADDR_Data_4c380;
constexpr uint16_t RIGHT_SLAM = ADDR_Data_4c760;
constexpr uint16_t RIGHT_SLAM_2 = ADDR_Data_4c480;
constexpr uint16_t HAND_SWEEP_RIGHT = ADDR_Data_4c300;
constexpr uint16_t HAND_SWEEP_LEFT = ADDR_Data_4c200;
constexpr uint16_t HAND_SWEEP = ADDR_Data_4c280;
}

} // namespace wl3::level
