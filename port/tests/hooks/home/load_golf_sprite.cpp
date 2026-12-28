// The tests' entry points into home/load_golf_sprite.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/load_golf_sprite.cpp"
#include "hook.hpp"

using namespace wl3::home;

// hl = the source
PORT_EX(Func_2c30, 0, ALL_REGISTERS) { start_golf_vdma(gb, REG_HL(gb)); }
PORT_EX(Func_2c46, 0, ALL_REGISTERS) { copy_golf_bg_pals(gb, REG_HL(gb)); }
PORT_EX(UpdateGolfWarioAnimation, 0, ALL_REGISTERS) { update_golf_wario_animation(gb); }
PORT_COVERED(HoldGolfWarioLastFrame);
