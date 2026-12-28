// The object engine by the original's addresses: for the objects, which
// name the shared states by their home wrappers, and for the tests.
#include "../frame.hpp"
#include "../../routines.hpp"
#include "shared_states.hpp"

extern "C" void port_jump(GB *gb, int bank, uint16_t addr, const char *name);

namespace wl3::level {

namespace {

// Home's wrappers (Func_3173 to Func_3407): the state in the engine's bank,
// with that mapped
struct State {
	uint16_t wrapper;
	uint8_t bank;
	void (*run)(SharedStates &object);
};

constexpr State STATES[] = {
	{ADDR_Func_3173, BANK_Func_62e57, [](SharedStates &object) { object.vanish_for_good(); }},
	{ADDR_VanishObject2, BANK__VanishObject2, [](SharedStates &object) { object.vanish(true); }},
	{ADDR_Func_3191, BANK_Func_62e8f, [](SharedStates &object) { object.start_bouncing_off(SharedStates::LEFT, SharedStates::LOW); }},
	{ADDR_Func_31a0, BANK_Func_62ea5, [](SharedStates &object) { object.bounce_off(SharedStates::LEFT, SharedStates::LOW); }},
	{ADDR_Func_31af, BANK_Func_62f76, [](SharedStates &object) { object.start_bouncing_off(SharedStates::RIGHT, SharedStates::LOW); }},
	{ADDR_Func_31be, BANK_Func_62f8c, [](SharedStates &object) { object.bounce_off(SharedStates::RIGHT, SharedStates::LOW); }},
	{ADDR_Func_31cd, BANK_Func_62eaa, [](SharedStates &object) { object.start_bouncing_off(SharedStates::LEFT, SharedStates::MIDDLE); }},
	{ADDR_Func_31dc, BANK_Func_62ec0, [](SharedStates &object) { object.bounce_off(SharedStates::LEFT, SharedStates::MIDDLE); }},
	{ADDR_Func_31eb, BANK_Func_62f91, [](SharedStates &object) { object.start_bouncing_off(SharedStates::RIGHT, SharedStates::MIDDLE); }},
	{ADDR_Func_31fa, BANK_Func_62fa7, [](SharedStates &object) { object.bounce_off(SharedStates::RIGHT, SharedStates::MIDDLE); }},
	{ADDR_Func_3209, BANK_Func_62e74, [](SharedStates &object) { object.start_bouncing_off(SharedStates::LEFT, SharedStates::HIGH); }},
	{ADDR_Func_3218, BANK_Func_62e8a, [](SharedStates &object) { object.bounce_off(SharedStates::LEFT, SharedStates::HIGH); }},
	{ADDR_Func_3227, BANK_Func_62f5b, [](SharedStates &object) { object.start_bouncing_off(SharedStates::RIGHT, SharedStates::HIGH); }},
	{ADDR_Func_3236, BANK_Func_62f71, [](SharedStates &object) { object.bounce_off(SharedStates::RIGHT, SharedStates::HIGH); }},
	{ADDR_Func_3245, BANK_Func_62c9f, [](SharedStates &object) { object.start_tumbling(SharedStates::LEFT); }},
	{ADDR_Func_3254, BANK_Func_62d7d, [](SharedStates &object) { object.start_tumbling(SharedStates::RIGHT); }},
	{ADDR_Func_3263, BANK_Func_6303f, [](SharedStates &object) { object.start_hop(); }},
	{ADDR_Func_3272, BANK_Func_63050, [](SharedStates &object) { object.hop(); }},
	{ADDR_Func_3281, BANK_Func_6305f, [](SharedStates &object) { object.start_wobbling(); }},
	{ADDR_ObjState_Fall, BANK__ObjState_Fall, [](SharedStates &object) { object.fall(); }},
	{ADDR_ObjState_StandingFall, BANK__ObjState_StandingFall, [](SharedStates &object) { object.fall_standing(); }},
	{ADDR_Func_32ae, BANK_Func_62ae5, [](SharedStates &object) { object.slide(SharedStates::LEFT); }},
	{ADDR_Func_32bd, BANK_Func_62bce, [](SharedStates &object) { object.slide(SharedStates::RIGHT); }},
	{ADDR_Func_32cc, BANK_Func_62ca8, [](SharedStates &object) { object.tumble(SharedStates::LEFT); }},
	{ADDR_Func_32db, BANK_Func_62d86, [](SharedStates &object) { object.tumble(SharedStates::RIGHT); }},
	{ADDR_Func_32ea, BANK_Func_628ea, [](SharedStates &object) { object.fall_if_no_floor(OBJSTATE_12); }},
	{ADDR_Func_32f9, BANK_Func_629a6, [](SharedStates &object) { object.rise(); }},
	{ADDR_Func_3308, BANK_Func_62908, [](SharedStates &object) { object.fall_if_no_floor(OBJSTATE_STANDING_FALL_START); }},
	{ADDR_Func_3317, BANK_Func_62898, [](SharedStates &object) { object.fly_in_arc(SharedStates::LEFT, true); }},
	{ADDR_Func_3326, BANK_Func_62840, [](SharedStates &object) { object.fly_in_arc(SharedStates::RIGHT, true); }},
	{ADDR_Func_3335, BANK_Func_61f54, [](SharedStates &object) { object.picked_up(SharedStates::RIGHT); }},
	{ADDR_Func_3344, BANK_Func_620a6, [](SharedStates &object) { object.picked_up(SharedStates::LEFT); }},
	{ADDR_Func_3353, BANK_Func_621fb, [](SharedStates &object) { object.held(SharedStates::RIGHT); }},
	{ADDR_Func_3362, BANK_Func_622bd, [](SharedStates &object) { object.held(SharedStates::LEFT); }},
	{ADDR_Func_3371, BANK_Func_62926, [](SharedStates &object) { object.fall_wobbling(); }},
	{ADDR_Func_3380, BANK_Func_62382, [](SharedStates &object) { object.held_for_throw(SharedStates::LEFT); }},
	{ADDR_Func_338f, BANK_Func_6247b, [](SharedStates &object) { object.held_for_throw(SharedStates::RIGHT); }},
	{ADDR_Func_339e, BANK_Func_62574, [](SharedStates &object) { object.thrown(SharedStates::LEFT); }},
	{ADDR_Func_33ad, BANK_Func_62605, [](SharedStates &object) { object.thrown(SharedStates::RIGHT); }},
	{ADDR_ObjState_FullThrowLeft, BANK_Func_626da, [](SharedStates &object) { object.fully_thrown(SharedStates::LEFT); }},
	{ADDR_ObjState_FullThrowRight, BANK_Func_62768, [](SharedStates &object) { object.fully_thrown(SharedStates::RIGHT); }},
	{ADDR_ObjState_BumpLeft, BANK__ObjState_BumpLeft, [](SharedStates &object) { object.bumped(SharedStates::RIGHT); }},
	{ADDR_ObjState_BumpRight, BANK__ObjState_BumpRight, [](SharedStates &object) { object.bumped(SharedStates::LEFT); }},
	{ADDR_Func_33f8, BANK_Func_62892, [](SharedStates &object) { object.fly_in_arc(SharedStates::LEFT, false); }},
	{ADDR_Func_3407, BANK_Func_6283a, [](SharedStates &object) { object.fly_in_arc(SharedStates::RIGHT, false); }},
};

} // namespace

bool object_state(GB *gb, uint16_t wrapper)
{
	for (const State &state : STATES) {
		if (state.wrapper != wrapper)
			continue;
		const uint8_t mapped = Memory(gb).rom_bank();
		home::bankswitch(gb, state.bank, wrapper);
		SharedStates object(gb);
		state.run(object);
		home::bankswitch(gb, mapped, ADDR_HomeJumpRet);
		return true;
	}
	return false;
}

void apply_obj_movement(GB *gb, bool x, uint16_t table, bool loop)
{
	if (x)
		SharedStates(gb).move_x_by(table, loop);
	else
		SharedStates(gb).move_y_by(table, loop);
}

void apply_obj_set_movement(GB *gb, uint16_t start) { SharedStates(gb).move_by_steps(start); }
void move_platform_y(GB *gb, uint16_t table) { SharedStates(gb).move_platform_y_by(table); }

namespace {

// The states are jumped to (homejp), with the caller's bank on the stack
template <class F>
void enter_by_homejp(GB *gb, F state)
{
	SharedStates object(gb);
	state(object);
	port_jump(gb, BANK_HomeJumpRet, ADDR_HomeJumpRet, "HomeJumpRet");
}

// bc = the table. Some objects read on the h it leaves, and after a _Loop
// one the e.
void move_by_table(GB *gb, bool x, bool loop)
{
	const uint16_t table = REG_BC(gb);
	apply_obj_movement(gb, x, table, loop);
	SET_HL(gb, (x ? wCurObjXPos : wCurObjYPos) + 1);
	if (loop)
		gb->cpu.e = static_cast<uint8_t>(table);
}

} // namespace

} // namespace wl3::level

using namespace wl3::level;

PORT_COVERED(CheckObjectOnScreen);
PORT_COVERED(Func_62d57);
PORT_COVERED(Func_62e31);
PORT_COVERED(Func_6284f);
PORT_COVERED(Func_628a7);
PORT_COVERED(Func_618b4);
PORT_COVERED(HandleGrabbedObjectCollisions);
PORT_COVERED(UpdateObject);
PORT_COVERED(UpdateObject_Temple);
PORT_COVERED(UpdateObjectDuringFloorTransition);
PORT_COVERED(UpdateObjects_Temple);
PORT_COVERED(Func_627f0);
PORT_COVERED(Func_62690);
PORT_COVERED(Func_62d34);
PORT_COVERED(Func_62e0f);
PORT_COVERED(ThrowObject_Left);
PORT_COVERED(ThrowObject_Right);
PORT_COVERED(DoObjectAction);
PORT_COVERED(ClearObjects);
PORT_COVERED(ClearObjDataPointers);
PORT_EX(DrawObjects_NoPriority, 0, ALL_REGISTERS) { draw_objects_no_priority(gb); }
PORT_EX(DrawObjects_WithPriority, 0, ALL_REGISTERS) { draw_objects_with_priority(gb); }
PORT_EX(Func_62ec3, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [gb](SharedStates &object) { object.bounce_off_by(SharedStates::LEFT, REG_BC(gb)); }); }
PORT_EX(Func_62faa, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [gb](SharedStates &object) { object.bounce_off_by(SharedStates::RIGHT, REG_BC(gb)); }); }
PORT_EX(_CountActiveTransientObjects, 0, R_A | R_F | R_B | R_C)
{
	gb->cpu.e = count_active_transient_objects(gb);
	gb->cpu.d = OBJFLAG_ACTIVE | OBJFLAG_TRANSIENT; // (Anonster reads hl on)
}
PORT_EX(Func_628ea, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.fall_if_no_floor(OBJSTATE_12); }); }
PORT_EX(Func_62e74, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.start_bouncing_off(SharedStates::LEFT, SharedStates::HIGH); }); }
PORT_EX(Func_62e8a, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.bounce_off(SharedStates::LEFT, SharedStates::HIGH); }); }
PORT_EX(Func_62e8f, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.start_bouncing_off(SharedStates::LEFT, SharedStates::LOW); }); }
PORT_EX(Func_62ea5, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.bounce_off(SharedStates::LEFT, SharedStates::LOW); }); }
PORT_EX(Func_62eaa, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.start_bouncing_off(SharedStates::LEFT, SharedStates::MIDDLE); }); }
PORT_EX(Func_62ec0, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.bounce_off(SharedStates::LEFT, SharedStates::MIDDLE); }); }
PORT_EX(Func_62f5b, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.start_bouncing_off(SharedStates::RIGHT, SharedStates::HIGH); }); }
PORT_EX(Func_62f71, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.bounce_off(SharedStates::RIGHT, SharedStates::HIGH); }); }
PORT_EX(Func_62f76, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.start_bouncing_off(SharedStates::RIGHT, SharedStates::LOW); }); }
PORT_EX(Func_62f8c, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.bounce_off(SharedStates::RIGHT, SharedStates::LOW); }); }
PORT_EX(Func_62f91, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.start_bouncing_off(SharedStates::RIGHT, SharedStates::MIDDLE); }); }
PORT_EX(Func_62fa7, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.bounce_off(SharedStates::RIGHT, SharedStates::MIDDLE); }); }
PORT_EX(Func_6283a, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.fly_in_arc(SharedStates::RIGHT, false); }); }
PORT_EX(Func_62840, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.fly_in_arc(SharedStates::RIGHT, true); }); }
PORT_EX(Func_62892, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.fly_in_arc(SharedStates::LEFT, false); }); }
PORT_EX(Func_62898, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.fly_in_arc(SharedStates::LEFT, true); }); }
PORT_EX(Func_62908, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.fall_if_no_floor(OBJSTATE_STANDING_FALL_START); }); }
PORT_EX(Func_62926, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.fall_wobbling(); }); }
PORT_EX(Func_629a6, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.rise(); }); }
PORT_EX(_ObjState_StandingFall, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.fall_standing(); }); }
PORT_EX(_ObjState_Fall, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.fall(); }); }
PORT_EX(Func_6303f, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.start_hop(); }); }
PORT_EX(Func_63050, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.hop(); }); }
PORT_EX(Func_6305f, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.start_wobbling(); }); }
PORT_EX(Func_62ae5, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.slide(SharedStates::LEFT); }); }
PORT_EX(Func_62bce, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.slide(SharedStates::RIGHT); }); }
PORT_EX(_ObjState_BumpRight, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.bumped(SharedStates::LEFT); }); }
PORT_EX(_ObjState_BumpLeft, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.bumped(SharedStates::RIGHT); }); }
PORT_EX(Func_62ca8, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.tumble(SharedStates::LEFT); }); }
PORT_EX(Func_62d86, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.tumble(SharedStates::RIGHT); }); }
PORT_EX(Func_62c9f, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.start_tumbling(SharedStates::LEFT); }); }
PORT_EX(Func_62d7d, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.start_tumbling(SharedStates::RIGHT); }); }
PORT_EX(VanishObject_NoSFX, 0, ALL_REGISTERS) { SharedStates(gb).vanish(false); }
PORT_EX(_VanishObject, 0, ALL_REGISTERS) { SharedStates(gb).vanish(true); }
PORT_EX(InitObjectVars_FromLevelStart, 0, ALL_REGISTERS) { init_objects_for_level(gb); }
PORT_EX(InitObjectVars_FromTransition, 0, ALL_REGISTERS) { init_objects_for_room(gb); }
PORT_EX(_ApplyObjYMovement, 0, R_A | R_F | R_B | R_C) { move_by_table(gb, false, false); }
PORT_EX(_ApplyObjXMovement, 0, R_A | R_F | R_B | R_C) { move_by_table(gb, true, false); }
PORT_EX(_ApplyObjYMovement_Loop, 0, R_A | R_F | R_B | R_C) { move_by_table(gb, false, true); }
PORT_EX(_ApplyObjXMovement_Loop, 0, R_A | R_F | R_B | R_C) { move_by_table(gb, true, true); }
PORT_EX(Func_63209, 0, ALL_REGISTERS) { SharedStates(gb).move_platform_y_by(REG_BC(gb)); }
PORT_EX(_ApplyObjSetMovement, 0, ALL_REGISTERS) { SharedStates(gb).move_by_steps(REG_DE(gb)); }
PORT_EX(Func_632ac, 0, ALL_REGISTERS & ~R_E) { gb->cpu.e = count_same_transient_objects(gb); }
PORT_EX(Func_62e57, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.vanish_for_good(); }); }
PORT_EX(_VanishObject2, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.vanish(true); }); }
PORT_EX(Func_626da, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.fully_thrown(SharedStates::LEFT); }); }
PORT_EX(Func_62768, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.fully_thrown(SharedStates::RIGHT); }); }
PORT_EX(Func_62574, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.thrown(SharedStates::LEFT); }); }
PORT_EX(Func_62605, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.thrown(SharedStates::RIGHT); }); }
PORT_EX(Func_61f54, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.picked_up(SharedStates::RIGHT); }); }
PORT_EX(Func_620a6, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.picked_up(SharedStates::LEFT); }); }
PORT_EX(Func_621fb, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.held(SharedStates::RIGHT); }); }
PORT_EX(Func_622bd, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.held(SharedStates::LEFT); }); }
PORT_EX(Func_6247b, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.held_for_throw(SharedStates::RIGHT); }); }
PORT_EX(Func_62382, HOOK_MANUAL_RET, ALL_REGISTERS) { enter_by_homejp(gb, [](SharedStates &object) { object.held_for_throw(SharedStates::LEFT); }); }
PORT_EX(UpdateObjects, 0, ALL_REGISTERS) { update_objects(gb); }
