// Where the ROM has the data anonster uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t ENTER = ADDR_AnonsterFunc__Func_50024;
constexpr uint16_t HIDDEN = ADDR_AnonsterFunc__Func_5005e;
constexpr uint16_t WALK = ADDR_AnonsterFunc__Func_5007f;
constexpr uint16_t SILK_TIME = ADDR_AnonsterFunc__Func_5016f;
constexpr uint16_t DROP_SILK1 = ADDR_AnonsterFunc__Func_501c4;
constexpr uint16_t DROP_SILK2 = ADDR_AnonsterFunc__Func_50200;
constexpr uint16_t DROP_SILK3 = ADDR_AnonsterFunc__Func_5023d;
constexpr uint16_t CLIMB_START = ADDR_AnonsterFunc__Func_50282;
constexpr uint16_t CLIMB = ADDR_AnonsterFunc__Func_50293;
constexpr uint16_t RUN_TO_WARIO = ADDR_AnonsterFunc__Func_502d1;
constexpr uint16_t DROP = ADDR_AnonsterFunc__Func_5034c;
constexpr uint16_t LAND = ADDR_AnonsterFunc__Func_50397;
constexpr uint16_t GROUND = ADDR_AnonsterFunc__Func_5041d;
constexpr uint16_t HURT = ADDR_AnonsterFunc__Func_505be;
constexpr uint16_t HURT2 = ADDR_AnonsterFunc__Func_505f4;
constexpr uint16_t HURT3 = ADDR_AnonsterFunc__Func_50610;
constexpr uint16_t CLIMB_BACK = ADDR_AnonsterFunc__Func_50635;
constexpr uint16_t TANGLED = ADDR_AnonsterFunc__Func_50650;
constexpr uint16_t TANGLED2 = ADDR_AnonsterFunc__Func_5066c;
constexpr uint16_t DEFEATED = ADDR_AnonsterFunc__Func_50689;
constexpr uint16_t FALL_AWAY = ADDR_AnonsterFunc__Func_50705;
constexpr uint16_t PLATFORMS_CREATE3 = ADDR_SilkPlatformsFunc__CreatePlatform3;
constexpr uint16_t PLATFORMS_CREATE2 = ADDR_SilkPlatformsFunc__CreatePlatform2;
constexpr uint16_t PLATFORMS_CREATE1 = ADDR_SilkPlatformsFunc__CreatePlatform1;
constexpr uint16_t PLATFORMS_WAIT = ADDR_SilkPlatformsFunc__Wait;
constexpr uint16_t FLOAT_LEFT = ADDR_AnonsterSilkFunc__FloatLeft;
constexpr uint16_t FLOAT_RIGHT = ADDR_AnonsterSilkFunc__FloatRight;
constexpr uint16_t VANISHING = ADDR_AnonsterSilkFunc__Func_508be;
constexpr uint16_t LANDED = ADDR_AnonsterSilkFunc__Func_508cd;

namespace frames {
constexpr uint16_t HIDE_LEFT = ADDR_Frameset_693c4;
constexpr uint16_t HIDE_RIGHT = ADDR_Frameset_693d5;
constexpr uint16_t WALK_LEFT = ADDR_Frameset_693f9;
constexpr uint16_t WALK_RIGHT = ADDR_Frameset_69424;
constexpr uint16_t WALK_LEFT_2 = ADDR_Frameset_6943c;
constexpr uint16_t WALK_RIGHT_2 = ADDR_Frameset_69441;
constexpr uint16_t WALK_RIGHT_3 = ADDR_Frameset_69411;
constexpr uint16_t WALK_LEFT_3 = ADDR_Frameset_693e6;
constexpr uint16_t WALK_RIGHT_4 = ADDR_Frameset_69512;
constexpr uint16_t WALK_LEFT_4 = ADDR_Frameset_69446;
constexpr uint16_t BACK_TO_WALKING_LEFT = ADDR_Frameset_69402;
constexpr uint16_t BACK_TO_WALKING_RIGHT = ADDR_Frameset_6942d;
constexpr uint16_t TO_WARIO = ADDR_Frameset_6944d;
constexpr uint16_t DROP = ADDR_Frameset_69450;
constexpr uint16_t LAND_RIGHT = ADDR_Frameset_694c9;
constexpr uint16_t LAND_LEFT = ADDR_Frameset_694d0;
constexpr uint16_t STAND_RIGHT = ADDR_Frameset_69496;
constexpr uint16_t STAND_LEFT = ADDR_Frameset_69485;
constexpr uint16_t TANGLE_LEFT = ADDR_Frameset_69554;
constexpr uint16_t TANGLE_RIGHT = ADDR_Frameset_6954d;
constexpr uint16_t RUSH = ADDR_Frameset_69573;
constexpr uint16_t RUSH_2 = ADDR_Frameset_69568;
constexpr uint16_t HIT_LEFT = ADDR_Frameset_694a7;
constexpr uint16_t HIT_RIGHT = ADDR_Frameset_694b8;
constexpr uint16_t GROUND_RIGHT = ADDR_Frameset_69474;
constexpr uint16_t GROUND_LEFT = ADDR_Frameset_69463;
constexpr uint16_t HURT_LEFT = ADDR_Frameset_6953c;
constexpr uint16_t HURT_RIGHT = ADDR_Frameset_69543;
constexpr uint16_t HURT2 = ADDR_Frameset_6951e;
constexpr uint16_t HURT3 = ADDR_Frameset_69519;
constexpr uint16_t TANGLED = ADDR_Frameset_694e1;
constexpr uint16_t DEFEATED_LEFT = ADDR_Frameset_694d7;
constexpr uint16_t DEFEATED_RIGHT = ADDR_Frameset_694dc;
constexpr uint16_t FALL_OFF = ADDR_Frameset_6955b;
constexpr uint16_t SINK = ADDR_Frameset_694f5;
}

namespace moves {
constexpr uint16_t WALK_CEILING = ADDR_Data_60790;
constexpr uint16_t DROP = ADDR_Data_607f0;
constexpr uint16_t CLIMB_BACK = ADDR_Data_607e0;
constexpr uint16_t FALL_AWAY = ADDR_Data_60180;
constexpr uint16_t DRIFT_RIGHT = ADDR_Data_60800;
constexpr uint16_t DRIFT_LEFT = ADDR_Data_60830;
}

namespace pals {
constexpr uint16_t PAL = ADDR_UpdateAnonsterPal__Pals_50ab4;
constexpr uint16_t PAL_2 = ADDR_UpdateAnonsterPal__Pals_50abc;
}

} // namespace wl3::level
