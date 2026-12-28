// The brrr bear (brrr_bear.asm): breathes a snowflake at Wario, which makes
// a snowman of him. It takes garlic to hurt it.
#include "enemy.hpp"

namespace wl3::level {

class BrrrBear : public Enemy {
public:
	explicit BrrrBear(GB *gb) : Enemy(gb, BANK_BrrrBearFunc, KIND) {}

	void start() { set_update(INIT); }
	void init()
	{
		Enemy::init(UPDATE);
		set_sides(-9, 8);
		mem_.cur_obj_coll_box_bottom() = static_cast<uint8_t>(-7);
		reset();
	}

	// -- The snowflake, an object of its own --
	void snowflake()
	{
		flags() |= OBJFLAG_NO_COLLISION;
		if (!state())
			return;
		set_frameset(ADDR_Frameset_6916e); // it hit him
		state_duration() = 12;
		set_update(FLAKE_GONE);
	}
	void snowflake_gone()
	{
		no_actions();
		if (count_down())
			flags() = 0;
	}

private:
	static constexpr uint8_t BREATHING = OBJSTATE_SPECIAL_1;

	void walk() override
	{
		if (shaken() || notices_wario(24, 72, BREATHING, BREATHE, 57))
			return;
		if (on_floor() && !walk_on(7))
			state() = OBJSTATE_TURN_AROUND_START;
	}

	void own_state(uint8_t which) override
	{
		if (which != BREATHING) {
			reset();
			return;
		}
		if (shaken())
			return;
		if (count_down()) {
			state() = OBJSTATE_TURN_AROUND_START;
		} else if (state_duration() == 34) {
			play_sfx(SFX_07E);
			create_object_at_offset(facing_right() ? ADDR_ObjParams_SnowflakeRight : ADDR_ObjParams_SnowflakeLeft);
		}
	}

	void start_getting_up() override
	{
		face_wario();
		enter(OBJSTATE_40, GET_UP, 40);
		set_interaction(OBJ_INTERACTION_01);
	}
	void getting_up() override
	{
		if (count_down())
			state() = OBJSTATE_LAND;
	}

	static constexpr uint16_t INIT = ADDR_BrrrBearFunc + 0x0a; // .Init
	static constexpr uint16_t UPDATE = ADDR_BrrrBearFunc + 0x29; // .Update
	static constexpr uint16_t FLAKE_GONE = ADDR_SnowflakeFunc + 0x1c; // .Update
	static constexpr Kind KIND{STATES, {ADDR_Frameset_69115, ADDR_Frameset_69126}, {ADDR_Frameset_69137, ADDR_Frameset_6913a},
		ADDR_Frameset_6915b, ADDR_Frameset_69164, {ADDR_Frameset_69175, ADDR_Frameset_6917c}, 22, 6, true};
	static constexpr Look BREATHE{ADDR_Frameset_6913d, ADDR_Frameset_6914c}, GET_UP{ADDR_Frameset_69183, ADDR_Frameset_6918e};
};

} // namespace wl3::level

using BrrrBear = wl3::level::BrrrBear;

PORT_EX(BrrrBearFunc, 0, ALL_REGISTERS) { BrrrBear(gb).start(); }
PORT_LOCAL_EX(BrrrBearFunc, Init, 0, ALL_REGISTERS) { BrrrBear(gb).init(); }
PORT_LOCAL_EX(BrrrBearFunc, Update, 0, ALL_REGISTERS) { BrrrBear(gb).update(); }
PORT_LOCAL_EX(BrrrBearFunc, Func_480e7, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(BrrrBearFunc, Func_4811f, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48153, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_4816f, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(BrrrBearFunc, Func_481aa, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(BrrrBearFunc, Func_481ca, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(BrrrBearFunc, Func_482b2, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_482ba, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_482e0, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_482f3, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48301, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48314, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48322, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48326, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48341, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48350, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(BrrrBearFunc, Func_4836a, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48399, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(BrrrBearFunc, Func_483a4, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_483c5, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(BrrrBearFunc, Func_483f5, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_483ff, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48420, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(BrrrBearFunc, Func_4842a, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48434, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_48458, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_4848e, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484a1, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484b4, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484c3, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484d3, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484e2, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(BrrrBearFunc, Func_484f3, 0, ALL_REGISTERS) { BrrrBear(gb).run(OBJSTATE_12); }
PORT_EX(SnowflakeFunc_Left, 0, ALL_REGISTERS) { gb_call(gb, ADDR_MoveObjectLeft_Fast); BrrrBear(gb).snowflake(); }
PORT_EX(SnowflakeFunc_Right, 0, ALL_REGISTERS) { gb_call(gb, ADDR_MoveObjectRight_Fast); BrrrBear(gb).snowflake(); }
PORT_EX(SnowflakeFunc, 0, ALL_REGISTERS) { BrrrBear(gb).snowflake(); }
PORT_LOCAL_EX(SnowflakeFunc, Update, 0, ALL_REGISTERS) { BrrrBear(gb).snowflake_gone(); }
