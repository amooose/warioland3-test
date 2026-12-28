// The doughnuteer (doughnuteer.asm), and the doughnuts that make Wario fat.
#include "thrower.hpp"

namespace wl3::level {

class Doughnuteer : public Thrower {
public:
	explicit Doughnuteer(GB *gb) : Thrower(gb, BANK_DoughnuteerFunc, KIND, DOUGHNUTS) {}

	void start() { set_update(INIT); }
	void init()
	{
		Enemy::init(UPDATE);
		reset();
	}

private:
	bool holds_one(uint8_t frame) const override { return frame < 6 || frame >= 36; }

	static constexpr uint16_t INIT = ADDR_DoughnuteerFunc__Init;
	static constexpr uint16_t UPDATE = ADDR_DoughnuteerFunc__Update;
	static constexpr uint16_t DOUGHNUT_UP_UPDATE = ADDR_DoughnutFunc_Up__Update;
	static constexpr Kind KIND{.num_states = STATES, .standing = {ADDR_Frameset_68562, ADDR_Frameset_6856b},
		.bumped = {ADDR_Frameset_685a8, ADDR_Frameset_685ad}, .hit = {ADDR_Frameset_685b2, ADDR_Frameset_685bb},
		.knocked = {ADDR_Frameset_685b2, ADDR_Frameset_685bb}, .turning = {ADDR_Frameset_685f0, ADDR_Frameset_685f7},
		.turn_frames = 26, .turns_at = 8};
	static constexpr Throwing DOUGHNUTS{.half_width = 5, .aim = {ADDR_Frameset_68586, ADDR_Frameset_68597},
		.run = {ADDR_Frameset_68574, ADDR_Frameset_6857d}, .turn = {ADDR_Frameset_685fe, ADDR_Frameset_68605},
		.pause = {ADDR_Frameset_685c4, ADDR_Frameset_685d7}, .aim_frames = 51, .throws_at = 26, .turn_frames = 26,
		.pause_frames = 55, .shaken_state = OBJSTATE_1A,
		.throw_left = ADDR_ObjParams_DoughnutLeft, .throw_right = ADDR_ObjParams_DoughnutRight,
		.bumped_left = ADDR_ObjParams_DoughnutUpLeft, .bumped_right = ADDR_ObjParams_DoughnutUpRight};
};

// The doughnuts, objects of their own: thrown level, or up when he's bumped
class Doughnut : public Object {
public:
	explicit Doughnut(GB *gb) : Object(gb, BANK_DoughnuteerFunc) {}

	void aim(); // DoughnutFunc
	void destroy() { flags() = 0; } // DoughnutFunc_Destroy
	void fly(); // DoughnutFunc_LeftRight
	void fly_to(Side side) { move_fast(side); fly(); } // DoughnutFunc_Left / _Right
	void up(); // DoughnutFunc_Up
	void moving(uint16_t movement); // DoughnutFunc_Up.Update and the rest of DoughnutFunc_LeftRight
	void at_wario(Side side); // DoughnutFunc.Update_Left / _Right

private:
	static constexpr uint16_t DOUGHNUT_UPDATE_LEFT = ADDR_DoughnutFunc__Update_Left;
	static constexpr uint16_t DOUGHNUT_UPDATE_RIGHT = ADDR_DoughnutFunc__Update_Right;
	static constexpr uint16_t DOUGHNUT_UP_UPDATE = ADDR_DoughnutFunc_Up__Update;
};

void Doughnut::aim()
{
	bool left = static_cast<uint8_t>(screen_x() + 0x2a) < static_cast<uint8_t>(mem_.wario_screen_x_pos() + 0x2a);
	set_update(left ? DOUGHNUT_UPDATE_LEFT : DOUGHNUT_UPDATE_RIGHT);
	var3() = 0;
}

void Doughnut::fly()
{
	flags() |= OBJFLAG_NO_COLLISION;
	moving(ADDR_Data_60510);
}

void Doughnut::up()
{
	set_update(DOUGHNUT_UP_UPDATE);
	mem_.cur_obj_action() = 0x8f;
	flags() |= OBJFLAG_NO_COLLISION;
	moving(ADDR_Data_60540);
}

void Doughnut::moving(uint16_t movement)
{
	uint8_t s = state();
	if (s == 0x18) {
		destroy();
		return;
	}
	if (s == 0x19) { // knocked back at Wario
		aim();
		return;
	}
	apply_y_movement(movement);
}

void Doughnut::at_wario(Side side)
{
	move(side);
	no_actions();
	apply_y_movement(ADDR_Data_60040);
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(DoughnuteerFunc), [](GB *gb) { Doughnuteer(gb).start(); }},
	{OBJECT_UPDATE(DoughnuteerFunc__Init), [](GB *gb) { Doughnuteer(gb).init(); }},
	{OBJECT_UPDATE(DoughnuteerFunc__Update), [](GB *gb) { Doughnuteer(gb).update(); }},
	{OBJECT_UPDATE(DoughnutFunc__Update_Left), [](GB *gb) { Doughnut(gb).at_wario(Doughnut::LEFT); }},
	{OBJECT_UPDATE(DoughnutFunc__Update_Right), [](GB *gb) { Doughnut(gb).at_wario(Doughnut::RIGHT); }},
	{OBJECT_UPDATE(DoughnutFunc_Left), [](GB *gb) { Doughnut(gb).fly_to(Doughnut::LEFT); }},
	{OBJECT_UPDATE(DoughnutFunc_Right), [](GB *gb) { Doughnut(gb).fly_to(Doughnut::RIGHT); }},
	{OBJECT_UPDATE(DoughnutFunc_Up), [](GB *gb) { Doughnut(gb).up(); }},
	{OBJECT_UPDATE(DoughnutFunc_Up__Update), [](GB *gb) { Doughnut(gb).moving(ADDR_Data_60540); }},
};

} // namespace wl3::level

using wl3::level::Doughnuteer;
using wl3::level::Doughnut;

PORT_LOCAL_EX(DoughnuteerFunc, Func_41b58, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41bae, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_2B); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41bdc, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_5B); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41c8b, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_2C); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41cc1, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_5C); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41cdb, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41d1a, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41d36, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41d56, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41e3a, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41e53, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_BUMP_LEFT); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41e7c, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41eae, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_BUMP_RIGHT); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41ed7, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41ef4, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f02, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f1f, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f2d, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f35, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f5d, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f6c, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f86, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41f94, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41fa1, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41fbd, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41fe9, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_41ff3, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_42020, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_4202a, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_42034, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_4203e, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_42064, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_42077, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_4208a, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_420a6, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_420b6, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_420d2, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(DoughnuteerFunc, Func_420e3, 0, ALL_REGISTERS) { Doughnuteer(gb).run(OBJSTATE_12); }

PORT_EX(DoughnutFunc_Destroy, 0, ALL_REGISTERS) { Doughnut(gb).destroy(); }
PORT_EX(DoughnutFunc, 0, ALL_REGISTERS) { Doughnut(gb).aim(); }
PORT_EX(DoughnutFunc_LeftRight, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Doughnut(gb).fly(); }
