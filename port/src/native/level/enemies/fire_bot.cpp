// The fire bot (fire_bot.asm): charges with a flame, which sets Wario on
// fire. It leaves a burning Wario alone.
#include "charging_bot.hpp"

namespace wl3::level {

class FireBot : public ChargingBot {
public:
	explicit FireBot(GB *gb) : ChargingBot(gb, BANK_FireBotFunc, KIND, FLAME) {}

	void start() { set_update(INIT); }
	void init()
	{
		Enemy::init(UPDATE);
		reset();
	}

private:
	static constexpr uint16_t INIT = ADDR_FireBotFunc__Init, UPDATE = ADDR_FireBotFunc__Update;
	static constexpr Kind KIND{STATES, {ADDR_Frameset_6893d, ADDR_Frameset_68946}, {ADDR_Frameset_68983, ADDR_Frameset_68986},
		{ADDR_Frameset_68989, ADDR_Frameset_68992}, {ADDR_Frameset_6899b, ADDR_Frameset_689a0},
		{ADDR_Frameset_689a5, ADDR_Frameset_689ac}, 26, 9};
	static constexpr Weapon FLAME{{ADDR_Frameset_6894f, ADDR_Frameset_6895c}, {ADDR_Frameset_689c9, ADDR_Frameset_689d2},
		{ADDR_Frameset_689b3, ADDR_Frameset_689be}, {ADDR_Frameset_68969, ADDR_Frameset_68976},
		{ADDR_Frameset_689db, ADDR_Frameset_689e2}, 23, 61, OBJ_INTERACTION_FIRE_BOT};

	bool ignores_wario() const override { return mem_.transformation() == TRANSFORMATION_HOT_WARIO; }
	void draw_weapon() override
	{
		if (flags() & OBJFLAG_ON_SCREEN)
			play_sfx(SFX_073);
	}
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(FireBotFunc), [](GB *gb) { FireBot(gb).start(); }},
	{OBJECT_UPDATE(FireBotFunc__Init), [](GB *gb) { FireBot(gb).init(); }},
	{OBJECT_UPDATE(FireBotFunc__Update), [](GB *gb) { FireBot(gb).update(); }},
};

} // namespace wl3::level

using FireBot = wl3::level::FireBot;

PORT_LOCAL_EX(FireBotFunc, Func_46c42, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(FireBotFunc, Func_46c7e, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(FireBotFunc, Func_46cc6, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_STANDING_FALL); }
PORT_LOCAL_EX(FireBotFunc, Func_46ce4, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(FireBotFunc, Func_46d38, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(FireBotFunc, Func_46e02, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_5B); }
PORT_LOCAL_EX(FireBotFunc, Func_46e1e, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(FireBotFunc, Func_46e6f, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(FireBotFunc, Func_46e8d, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(FireBotFunc, Func_46f7c, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(FireBotFunc, Func_46f84, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(FireBotFunc, Func_46fb2, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(FireBotFunc, Func_46fd7, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(FireBotFunc, Func_46fe5, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(FireBotFunc, Func_4700a, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(FireBotFunc, Func_47018, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(FireBotFunc, Func_47020, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(FireBotFunc, Func_4704d, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(FireBotFunc, Func_4705c, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(FireBotFunc, Func_47076, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(FireBotFunc, Func_47084, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(FireBotFunc, Func_47091, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(FireBotFunc, Func_470ba, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(FireBotFunc, Func_470ea, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(FireBotFunc, Func_470f4, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(FireBotFunc, Func_47126, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_0B); }
PORT_LOCAL_EX(FireBotFunc, Func_4712d, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_0C); }
PORT_LOCAL_EX(FireBotFunc, Func_4713e, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_3B); }
PORT_LOCAL_EX(FireBotFunc, Func_47150, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_3C); }
PORT_LOCAL_EX(FireBotFunc, Func_4716c, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(FireBotFunc, Func_47176, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(FireBotFunc, Func_47180, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(FireBotFunc, Func_4718a, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(FireBotFunc, Func_471b0, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(FireBotFunc, Func_471c3, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(FireBotFunc, Func_471d6, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(FireBotFunc, Func_471f7, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(FireBotFunc, Func_47207, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(FireBotFunc, Func_47228, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(FireBotFunc, Func_47239, 0, ALL_REGISTERS) { FireBot(gb).run(OBJSTATE_12); }
