// Where the ROM has the data helpers uses.
#pragma once

#include "../named.hpp"

namespace wl3::action_help {

namespace frames {
constexpr uint16_t INITIAL_WARIO_WALK = ADDR_Frameset_149c5;
constexpr uint16_t WARIO_IDLE = ADDR_Frameset_1425f;
constexpr uint16_t WARIO_JUMP = ADDR_Frameset_15f97;
constexpr uint16_t WARIO_JUMP_LEFT = ADDR_Frameset_15f94;
constexpr uint16_t WARIO_ATTACK_GARLIC = ADDR_Frameset_1522d;
constexpr uint16_t WARIO_ATTACK_NOT_GARLIC = ADDR_Frameset_151fd;
constexpr uint16_t WARIO_SMASH_ATTACK_SUPER = ADDR_Frameset_16055;
constexpr uint16_t WARIO_SMASH_ATTACK_NOT_SUPER = ADDR_Frameset_15f91;
constexpr uint16_t WARIO_GROUND_POUND = ADDR_Frameset_16009;
constexpr uint16_t WARIO_GROUND_SHAKE = ADDR_Frameset_15fc5;
constexpr uint16_t WARIO_LAND = ADDR_Frameset_15fa1;
constexpr uint16_t WARIO_SWIM = ADDR_Frameset_1555b;
constexpr uint16_t WARIO_SUBMERGE = ADDR_Frameset_1558b;
constexpr uint16_t WARIO_UNDERWATER_THRUST = ADDR_Frameset_155c5;
constexpr uint16_t WARIO_GRAB = ADDR_Frameset_1640c;
constexpr uint16_t WARIO_SLOW_GRAB = ADDR_Frameset_16415;
constexpr uint16_t WARIO_BEGIN_GRAB = ADDR_Frameset_14a23;
constexpr uint16_t WARIO_BEGIN_THROW = ADDR_Frameset_1642f;
constexpr uint16_t WARIO_BUMP = ADDR_Frameset_15f7f;
constexpr uint16_t WARIO_SLIDE = ADDR_Frameset_1671d;
constexpr uint16_t WARIO_CHARGE_THROW = ADDR_Frameset_16435;
constexpr uint16_t PARAGOOM_WALK = ADDR_Frameset_1e6f36;
constexpr uint16_t COUNT_RICHTERTOFF_IDLE = ADDR_Frameset_1e6f4d;
constexpr uint16_t ENEMY_VANISH = ADDR_Frameset_d4a5;
constexpr uint16_t VERTICAL_BLOCK_PAIR = ADDR_Frameset_1e6b93;
constexpr uint16_t SLIDE = ADDR_Frameset_1e6b88;
constexpr uint16_t OVERHEAD_PILLAR = ADDR_Frameset_1e6b85;
constexpr uint16_t HIDE_BLOCK_DEBRIS = ADDR_Frameset_1e6b64;
constexpr uint16_t BLOCK_DEBRIS = ADDR_Frameset_d49a;
constexpr uint16_t WARIO_HANG_STOPPED = ADDR_Frameset_1feec4;
constexpr uint16_t WARIO_HANG_RAIL_RIGHT = ADDR_Frameset_1feeb4;
constexpr uint16_t WARIO_BAT_TRANSFORM = ADDR_Frameset_1fd479;
constexpr uint16_t WARIO_VAMPIRE_TRANSFORM = ADDR_Frameset_1fd439;
constexpr uint16_t OWL_FLY_UP = ADDR_Frameset_d7b4;
}

namespace sprites {
constexpr uint16_t INITIAL_WARIO_WALK = ADDR_OAM_1426c;
constexpr RomData WARIO_IDLE = ROM_DATA(OAM_14000);
constexpr RomData WARIO_JUMP = ROM_DATA(OAM_15955);
constexpr uint16_t WARIO_ATTACK = ADDR_OAM_14d1b;
constexpr uint16_t WARIO_SWIM = ADDR_OAM_15254;
constexpr uint16_t WARIO_GRAB = ADDR_OAM_1606a;
constexpr uint16_t WARIO_SLIDE = ADDR_OAM_1644a;
constexpr RomData PARAGOOM_WALK = ROM_DATA(OAM_1e6bab);
constexpr RomData ENEMY_VANISH = ROM_DATA(OAM_d20e);
constexpr RomData VERTICAL_BLOCK_PAIR = ROM_DATA(OAM_1e697c);
constexpr RomData WARIO_HANG_STOPPED = ROM_DATA(OAM_1fee05);
constexpr uint16_t WARIO_BAT_TRANSFORM = ADDR_OAM_1fd031;
constexpr RomData OWL_FLY_UP = ROM_DATA(OAM_d763);
}

} // namespace wl3::action_help
