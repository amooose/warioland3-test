// The tests' entry points into level/bosses/shoot.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/bosses/shoot.cpp"
#include "hook.hpp"

using wl3::level::GKTortoise;
using wl3::level::Shoot;

PORT_LOCAL_EX(ShootFunc, Standing, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_STANDING); }
PORT_LOCAL_EX(ShootFunc, JumpingUp, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_JUMPING_UP); }
PORT_LOCAL_EX(ShootFunc, JumpingDown, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_JUMPING_DOWN); }
PORT_LOCAL_EX(ShootFunc, BetweenJumps, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_BETWEEN_JUMPS); }
PORT_LOCAL_EX(ShootFunc, Turning, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_TURNING); }
PORT_LOCAL_EX(ShootFunc, PreKickJump, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_PREKICK_JUMP); }
PORT_LOCAL_EX(ShootFunc, PreKickAnimation, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_PREKICK_ANIMATION); }
PORT_LOCAL_EX(ShootFunc, Kicking, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_KICKING); }
PORT_LOCAL_EX(ShootFunc, ScoreGoal, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_SCORE_GOAL); }
PORT_LOCAL_EX(ShootFunc, Won, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_WON); }
PORT_LOCAL_EX(ShootFunc, MoveWarioBallAfterKick, 0, ALL_REGISTERS) { Shoot(gb).move_wario_ball_after_kick(); }
PORT_LOCAL_EX(ShootFunc, DoPreKickingXMovement, 0, ALL_REGISTERS) { Shoot(gb).prekick_x_movement(); }
PORT_LOCAL_EX(ShootFunc, MoveLeftOrRight, 0, ALL_REGISTERS) { Shoot(gb).move_left_or_right(); }
PORT_LOCAL_EX(ShootFunc, Func_56af0, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_28); }
PORT_LOCAL_EX(ShootFunc, Func_56b20, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_00); }
PORT_LOCAL_EX(ShootFunc, Func_56b2a, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_LAND); }
PORT_LOCAL_EX(ShootFunc, Func_56b47, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_WALK); }
PORT_LOCAL_EX(ShootFunc, Func_56b96, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(ShootFunc, Func_56bae, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56bb8, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56bd1, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(ShootFunc, Func_56bdb, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_14); }
PORT_LOCAL_EX(ShootFunc, Func_56be3, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_15); }
PORT_LOCAL_EX(ShootFunc, Func_56bf1, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56bf8, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56bff, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(ShootFunc, Func_56c0d, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(ShootFunc, Func_56c1b, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56c3d, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56c49, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_ATTACKED_LEFT); }
PORT_LOCAL_EX(ShootFunc, Func_56cdb, 0, ALL_REGISTERS) { Shoot(gb).ball_move(); }
PORT_LOCAL_EX(ShootFunc, Func_56d1c, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_SPECIAL_1); }
PORT_EX(DoPreKickingJumpYMovement, 0, ALL_REGISTERS) { Shoot(gb).prekick_y_movement(REG_BC(gb)); }
PORT_EX(ApplyYOffsetOnKickedWarioBall, 0, ALL_REGISTERS) { Shoot(gb).kicked_ball_y_offset(REG_BC(gb)); }
PORT_EX(Func_5725b, 0, ALL_REGISTERS) { Shoot(gb).move_wario_up_by_neg(gb->cpu.b); }

PORT_LOCAL_EX(GKTortoiseFunc, Func_56edd, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_DEFEATED); }
PORT_LOCAL_EX(GKTortoiseFunc, Ducking, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_DUCKING); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_56f27, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_WAITING); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_56f2e, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_WATCHING); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_56fef, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_STOOD_BACK); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_57021, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_CAUGHT); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_57039, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_THROW_WARIO); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_5707b, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_CARRY_SHOOT); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_5710f, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_THROW_SHOOT); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_57198, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_CARRY_WARIO); }
