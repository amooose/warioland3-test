// The spear bot (spear_bot.asm): charges with its spear, which stings.
#include "charging_bot.hpp"

namespace wl3::level {

class SpearBot : public ChargingBot {
public:
	explicit SpearBot(GB *gb) : ChargingBot(gb, BANK_SpearBotFunc, KIND, SPEAR) {}

	void start() { set_update(INIT); }
	void init()
	{
		Enemy::init(UPDATE);
		reset();
	}

private:
	static constexpr uint16_t INIT = ADDR_SpearBotFunc__Init, UPDATE = ADDR_SpearBotFunc__Update;
	static constexpr Kind KIND{STATES, {ADDR_Frameset_68ddf, ADDR_Frameset_68de8}, {ADDR_Frameset_68e11, ADDR_Frameset_68e14},
		{ADDR_Frameset_68e17, ADDR_Frameset_68e20}, {ADDR_Frameset_68e29, ADDR_Frameset_68e2e},
		{ADDR_Frameset_68e33, ADDR_Frameset_68e3a}, 26, 9};
	static constexpr Weapon SPEAR{{ADDR_Frameset_68df1, ADDR_Frameset_68df8}, {ADDR_Frameset_68e57, ADDR_Frameset_68e60},
		{ADDR_Frameset_68e41, ADDR_Frameset_68e4c}, {ADDR_Frameset_68dff, ADDR_Frameset_68e08},
		{ADDR_Frameset_68e69, ADDR_Frameset_68e70}, 20, 38, OBJ_INTERACTION_FRONT_STING};
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(SpearBotFunc), [](GB *gb) { SpearBot(gb).start(); }},
	{OBJECT_UPDATE(SpearBotFunc__Init), [](GB *gb) { SpearBot(gb).init(); }},
	{OBJECT_UPDATE(SpearBotFunc__Update), [](GB *gb) { SpearBot(gb).update(); }},
};

} // namespace wl3::level

using SpearBot = wl3::level::SpearBot;

PORT_LOCAL_EX(SpearBotFunc, Func_45fbf, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(SpearBotFunc, Func_45ffb, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_46043, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_STANDING_FALL); }
PORT_LOCAL_EX(SpearBotFunc, Func_4605f, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(SpearBotFunc, Func_460a6, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(SpearBotFunc, Func_46170, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_5B); }
PORT_LOCAL_EX(SpearBotFunc, Func_4618c, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(SpearBotFunc, Func_461db, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(SpearBotFunc, Func_461fb, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(SpearBotFunc, Func_462e3, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_462eb, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_46319, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_4633e, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(SpearBotFunc, Func_4634c, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_46371, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(SpearBotFunc, Func_4637f, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(SpearBotFunc, Func_46387, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(SpearBotFunc, Func_463b4, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(SpearBotFunc, Func_463c3, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(SpearBotFunc, Func_463dd, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(SpearBotFunc, Func_463eb, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(SpearBotFunc, Func_463f8, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_46421, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(SpearBotFunc, Func_46451, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_4645b, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_4648d, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_0B); }
PORT_LOCAL_EX(SpearBotFunc, Func_46494, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_0C); }
PORT_LOCAL_EX(SpearBotFunc, Func_464a5, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_3B); }
PORT_LOCAL_EX(SpearBotFunc, Func_464b7, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_3C); }
PORT_LOCAL_EX(SpearBotFunc, Func_464d3, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(SpearBotFunc, Func_464dd, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(SpearBotFunc, Func_464e7, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_464f1, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_46517, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_4652a, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(SpearBotFunc, Func_4653d, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(SpearBotFunc, Func_4655e, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(SpearBotFunc, Func_4656e, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(SpearBotFunc, Func_4658f, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(SpearBotFunc, Func_465a0, 0, ALL_REGISTERS) { SpearBot(gb).run(OBJSTATE_12); }
