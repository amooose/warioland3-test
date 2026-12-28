// The tests' entry points into level/enemies/mad_scienstein.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/enemies/mad_scienstein.cpp"
#include "hook.hpp"

using wl3::level::MadScienstein;
using wl3::level::Potion;

PORT_LOCAL_EX(MadSciensteinFunc, Func_44e18, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44e50, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44eaa, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_2B); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44eda, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_5B); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44f89, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_2C); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44fbf, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_5C); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_44fd9, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45018, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45034, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45054, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45140, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4515d, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_BUMP_LEFT); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45186, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_451bc, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_BUMP_RIGHT); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_451e5, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45202, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45210, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4522d, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4523b, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45243, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4526b, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4527a, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45294, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_452a2, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_452af, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_452cb, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_452f7, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45301, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_4532e, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45338, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45342, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45366, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_453a6, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_453b9, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_453cc, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_453e8, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_453f8, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45414, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(MadSciensteinFunc, Func_45425, 0, ALL_REGISTERS) { MadScienstein(gb).run(OBJSTATE_12); }

PORT_EX(InvisibilityPotionFunc, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Potion(gb).fly(); }
PORT_EX(DestroyInvisibilityPotion, 0, ALL_REGISTERS) { Potion(gb).destroy(); }
PORT_EX(Func_45453, 0, ALL_REGISTERS) { Potion(gb).land(); }
