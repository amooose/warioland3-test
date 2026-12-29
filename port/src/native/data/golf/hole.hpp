// Where the ROM has the data hole uses.
#pragma once

#include "../named.hpp"

namespace wl3::golf {

// tables in the routines' own code (local labels, not in syms.h)
constexpr uint16_t WARIO_GFX_BANKS = ADDR_LoadGolfWarioStateGfx__GfxBanks;
constexpr uint16_t WARIO_GFX_POINTERS = ADDR_LoadGolfWarioStateGfx__GfxPointers;
constexpr uint16_t SHOT_POWER_VELS = ADDR_GolfHoleState_SelectShotPower__data;
constexpr uint16_t NORMAL_BOUNCE_VELS = ADDR_GolfHoleState_Shot__NormalBounceVels;
constexpr uint16_t TOPSPIN_BOUNCE_VELS = ADDR_GolfHoleState_Shot__TopspinBounceVels;
constexpr uint16_t HOLE_X_OFFSET_SIGNS = ADDR_GolfHoleState_SpecialTerrain__HoleXPosOffsetSigns;
constexpr uint16_t HOLE_X_OFFSETS = ADDR_GolfHoleState_SpecialTerrain__HoleXPosOffsets;
constexpr uint16_t HOLE_Y_OFFSETS = ADDR_GolfHoleState_SpecialTerrain__HoleYPosOffset;
constexpr uint16_t RESULT_FRAMESETS = ADDR_ShowGolfResultOverlayText__Framesets;
constexpr uint16_t PARAGOOM_FRAMESETS = ADDR_UpdateGolfParaGoom__Framesets;
constexpr uint16_t COURSE_PALS = ADDR_InitGolfHole__GolfCoursePals;
constexpr uint8_t VRAM1 = BANK_v1Tiles0;

namespace pals {
constexpr RomData INIT = ROM_DATA(Pals_1ca18f);
}

namespace sprites {
constexpr uint16_t SET_UP_OBJECTS = ADDR_OAM_1ca6cf;
}

namespace frames {
constexpr uint16_t STATE_SCROLL = ADDR_Frameset_1cb0a4;
constexpr uint16_t STATE_SPECIAL_TERRAIN_ROUGH = ADDR_Frameset_1cb035;
constexpr uint16_t STATE_SPECIAL_TERRAIN_NOT_ROUGH = ADDR_Frameset_1cb068;
constexpr uint16_t STATE_CLEARED = ADDR_Frameset_1caf8d;
constexpr uint16_t STATE_GAME_OVER = ADDR_Frameset_1cafa0;
constexpr uint16_t STATE_PAUSE = ADDR_Frameset_1cb0da;
constexpr uint16_t STATE_RESULT = ADDR_Frameset_1cb0d7;
constexpr uint16_t UI = ADDR_Frameset_1caf6f;
constexpr uint16_t UI_2 = ADDR_Frameset_1caf81;
constexpr uint16_t UI_3 = ADDR_Frameset_1caf8a;
constexpr uint16_t UI_4 = ADDR_Frameset_1caf84;
constexpr uint16_t UI_5 = ADDR_Frameset_1caf87;
constexpr uint16_t ANIMATE_SPECIAL_TEXT = ADDR_Frameset_1cb016;
}

} // namespace wl3::golf
