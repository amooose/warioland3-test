// The tests' entry points into level/camera.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/camera.cpp"
#include "hook.hpp"

using wl3::level::Camera;

// No caller reads a register these leave
PORT_EX(ScrollCameraRight, 0, ALL_REGISTERS) { Camera(gb).scroll_right(gb->cpu.b); }
PORT_EX(ScrollCameraLeft, 0, ALL_REGISTERS) { Camera(gb).scroll_left(gb->cpu.b); }
PORT_EX(ScrollCameraDown, 0, ALL_REGISTERS) { Camera(gb).scroll_down(gb->cpu.b); }
PORT_EX(ScrollCameraUp, 0, ALL_REGISTERS) { Camera(gb).scroll_up(gb->cpu.b); }
PORT_EX(SetWarioScreenPos, 0, ALL_REGISTERS) { Camera(gb).update_wario_screen_pos(); }
PORT_EX(LevelScroll_Vertical, 0, ALL_REGISTERS) { Camera(gb).follow_vertically(); }
PORT_EX(LevelScroll_Horizontal, 0, ALL_REGISTERS) { Camera(gb).follow_horizontally(); }
PORT_EX(SetInitialCameraScroll, 0, ALL_REGISTERS) { Camera(gb).place(); }
PORT_EX(ApplyInitialCameraScroll, 0, ALL_REGISTERS) { Camera(gb).show(); }
