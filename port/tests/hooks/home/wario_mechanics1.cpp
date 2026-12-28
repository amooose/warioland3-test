// The tests' entry points into home/wario_mechanics1.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/wario_mechanics1.cpp"
#include "hook.hpp"

using namespace wl3::home;

PORT_EX(ApplyJumpVelocity, 0, ALL_REGISTERS) { apply_jump_velocity(gb); }

PORT_EX(ApplyWalkVelocity, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = walk_velocity(wl3::Memory(gb)); }
PORT_EX(ApplySlopedWalkVelocity, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = sloped_walk_velocity(wl3::Memory(gb)); }
PORT_EX(ApplyWalkVelocity_Right, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = apply_walk_velocity(gb, true); }
PORT_EX(ApplyWalkVelocity_Left, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = apply_walk_velocity(gb, false); }

PORT_EX(TriggerDownwardsFloorTransition, 0, ALL_REGISTERS) { handle_downwards_floor_transition(gb); }
PORT_EX(TriggerFloorTransition_SkipUpdateYPos, 0, ALL_REGISTERS) { trigger_floor_transition(gb, false); }
PORT_EX(TriggerFloorTransition, 0, ALL_REGISTERS) { trigger_floor_transition(gb, true); }

PORT_EX(ResetLevelMusicWarioPalsAndState, 0, ALL_REGISTERS) { back_to_normal(gb); }
PORT_EX(RecoverFromTransformation, 0, ALL_REGISTERS) { recover_from_transformation(gb, true); }
PORT_EX(RecoverFromTransformation_WithoutInvincibility, 0, ALL_REGISTERS) { recover_from_transformation(gb, false); }
PORT_EX(InvalidWarioStateReset, HOOK_MANUAL_RET, 0) { JUMP_TO(ADDR_Init); }
