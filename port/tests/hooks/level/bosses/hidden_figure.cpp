// The tests' entry points into level/bosses/hidden_figure.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "level/through_h.hpp"
#include "native/level/bosses/hidden_figure.cpp"
#include "hook.hpp"

using wl3::level::HiddenFigure;

PORT_LOCAL_EX(HiddenFigureFunc, Func_4cbe8, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_RELEASE); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cbf5, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_WAIT); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cc05, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_PICK); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cc3c, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_SHAKE_START); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cc87, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_SHAKE); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cce2, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_LEFT_START); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4ccf6, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_LEFT); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cd28, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_LEFT_WAIT); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cd45, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_RIGHT_START); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cd59, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_RIGHT); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cd8b, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_RIGHT_WAIT); }
PORT_EX(Func_4ce39, 0, ALL_REGISTERS) { wl3::level::through_h(gb); HiddenFigure(gb).face_laugh_start(); }
PORT_EX(Func_4cf70, 0, ALL_REGISTERS) { HiddenFigure(gb).shake_y(REG_BC(gb)); }
PORT_EX(Func_4cf87, 0, ALL_REGISTERS) { HiddenFigure(gb).shake_x(REG_BC(gb)); }
PORT_EX(Func_4cf9e, 0, ALL_REGISTERS) { HiddenFigure(gb).move_y(REG_BC(gb)); }
PORT_EX(Func_4cfbf, 0, ALL_REGISTERS) { HiddenFigure(gb).move_x(REG_BC(gb)); }
PORT_EX(Func_4cfe0, 0, ALL_REGISTERS) { HiddenFigure(gb).flash_pals(); }
PORT_EX(Func_4d005, 0, ALL_REGISTERS) { HiddenFigure(gb).set_pals(); }



PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d73e, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d750, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d7dc, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_00); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d7e6, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_LAND); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d7fd, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_WALK); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d824, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d83a, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d844, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d859, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_14); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d861, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_15); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d86f, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d876, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d87d, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d88b, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d899, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d8b1, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d8c9, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_19); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d8d8, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_49); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d8e1, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_18); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d8f0, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_48); }
