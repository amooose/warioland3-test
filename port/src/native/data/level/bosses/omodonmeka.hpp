// Where the ROM has the data omodonmeka uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t GOT_ON = ADDR_OmodonmekaFunc__Func_42199;
constexpr uint16_t UPDATE = ADDR_OmodonmekaFunc__Func_42218;
constexpr uint16_t CARRY_WAIT = ADDR_OmodonmekaFunc__Func_42261;
constexpr uint16_t CARRY_UP = ADDR_OmodonmekaFunc__Func_42291;
constexpr uint16_t CARRY_HOVER = ADDR_OmodonmekaFunc__Func_422fc;
constexpr uint16_t HOVER = ADDR_OmodonmekaFunc__Func_42321;
constexpr uint16_t MOUTH_OPEN = ADDR_OmodonmekaFunc__Func_42369;
constexpr uint16_t FALL_BACK = ADDR_OmodonmekaFunc__Func_423e1;
constexpr uint16_t RISE_BACK = ADDR_OmodonmekaFunc__Func_42420;
constexpr uint16_t START_HOVER = ADDR_OmodonmekaFunc__Func_42432;
constexpr uint16_t KNOCKED = ADDR_OmodonmekaFunc__Func_4244c;
constexpr uint16_t WAIT_STEP = ADDR_OmodonmekaWithOmodonFunc__Func_42535;
constexpr uint16_t STEPPED = ADDR_OmodonmekaWithOmodonFunc__Func_42554;
constexpr uint16_t SWALLOW = ADDR_OmodonmekaWithOmodonFunc__Func_42559;
constexpr uint16_t HAND_OVER = ADDR_OmodonmekaWithOmodonFunc__Func_4256c;
constexpr uint16_t RISE = ADDR_OmodonmekaWithOmodonFunc__Func_426ee;
constexpr uint16_t OWO_KNOCKED = ADDR_OmodonmekaWithOmodonFunc__Func_42714;
constexpr uint16_t OMODON_UPDATE = ADDR_Func_4279c__Func_427a9;

namespace frames {
constexpr uint16_t GOT_ON = ADDR_Frameset_68f14;
constexpr uint16_t KNOCKED = ADDR_Frameset_68f3d;
constexpr uint16_t RUN = ADDR_Frameset_68f34;
constexpr uint16_t RUN_HOVER = ADDR_Frameset_68f1d;
constexpr uint16_t RUN_MOUTH_OPEN = ADDR_Frameset_68f2b;
constexpr uint16_t RUN_MOUTH_OPEN_2 = ADDR_Frameset_68f0b;
constexpr uint16_t OWO = ADDR_Frameset_68f26;
constexpr uint16_t BLOCK = ADDR_Frameset_68f50;
constexpr uint16_t OMODON = ADDR_Frameset_68f45;
constexpr uint16_t OMODON_FALL = ADDR_Frameset_68f42;
}

namespace moves {
constexpr uint16_t RUN = ADDR_Data_604c0;
constexpr uint16_t RUN_FALL_BACK = ADDR_Data_60500;
constexpr uint16_t RUN_KNOCKED = ADDR_Data_604e0;
constexpr uint16_t RUN_KNOCKED_2 = ADDR_Data_60650;
constexpr uint16_t OMODON = ADDR_Data_605e0;
}

namespace tables {
constexpr uint16_t BOB = ADDR_Data_40000;
}

} // namespace wl3::level
