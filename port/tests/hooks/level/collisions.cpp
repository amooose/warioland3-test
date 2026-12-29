// The tests' entry points into level/collisions.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/collisions.cpp"
#include "hook.hpp"

using namespace wl3::level;

// The result goes to b. No caller reads another register these leave.
PORT_EX(CheckCentreCollision, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_centre_collision(gb); }
PORT_EX(CheckFrontCollision, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_front_collision(gb); }
PORT_EX(CheckUpCollision, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_up_collision(gb); }
PORT_EX(CheckAirborneCollision, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_airborne_collision(gb); }
PORT_EX(Func_19741, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_right_collision(gb); }
PORT_EX(Func_197b1, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_left_collision(gb); }
PORT_EX(Func_19706, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_wario_bottom(gb, true); }
PORT_EX(Func_19713, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_wario_bottom(gb, false); }
PORT_EX(Func_198c7, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_ground(gb); }
PORT_EX(Func_19a77, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_sides(gb); }
PORT_EX(Func_19acd, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_body<12>(gb); }
PORT_EX(Func_19ae4, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_body<26>(gb); }
PORT_EX(Func_19afb, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_body<24>(gb); }
PORT_EX(Func_19b12, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_body<0>(gb); }
PORT_EX(Func_19b25, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_body<4>(gb); }

PORT_EX(Func_19b51, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block(gb, FEET); }
PORT_EX(Func_19b7b, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block(gb, LANDING); }
PORT_EX(Func_19b8b, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block(gb, FEET_SIDE); }
PORT_EX(Func_19b9b, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block(gb, HEAD_SIDE); }
PORT_EX(Func_19bc3, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block(gb, FRONT); }
PORT_EX(_ProcessBlockOnLeft, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block_beside(gb, false, gb->cpu.b); }
PORT_EX(_ProcessBlockOnRight, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = check_block_beside(gb, true, gb->cpu.b); }
// unreferenced: the same, with no check for the map's edge
PORT_EX(Func_19bab, 0, ALL_REGISTERS & ~R_B)
{
	--wl3::state::Blocks(gb).block_pointer().lo();
	gb->cpu.b = Collisions(gb, gb->cpu.b).touch();
}
PORT_EX(Func_19bb7, 0, ALL_REGISTERS & ~R_B)
{
	++wl3::state::Blocks(gb).block_pointer().lo();
	gb->cpu.b = Collisions(gb, gb->cpu.b).touch();
}
// He's landed on the floor of a floor transition, or falls to the next:
// jumps on to the home routine, with a = b
PORT_EX(Func_19720, HOOK_MANUAL_RET, ALL_REGISTERS & ~(R_A | R_F | R_B))
{
	const uint8_t landed = check_landing(gb);
	gb->cpu.b = landed;
	gb->cpu.a = landed;
	gb->cpu.f = static_cast<uint8_t>((landed ? 0 : FLAG_Z) | FLAG_H); // and a
	JUMP_TO(landed ? ADDR_TriggerFloorTransition : ADDR_TriggerDownwardsFloorTransition);
}

PORT_COVERED(Func_19b3a);
PORT_COVERED(Func_19b5c);
PORT_COVERED(Func_19bce);
PORT_COVERED(DecrementBlockPtr);
PORT_COVERED(IncrementBlockPtr);
PORT_COVERED(Func_19bd3);
PORT_COVERED(Func_19beb);
PORT_COVERED(Func_19bfb);
PORT_COVERED(Func_19c0b);
PORT_COVERED(Func_19823);
PORT_COVERED(Func_19832);
PORT_COVERED(CheckBottomRightCollision);
PORT_COVERED(CheckBottomLeftCollision);
PORT_COVERED(Func_19942);
