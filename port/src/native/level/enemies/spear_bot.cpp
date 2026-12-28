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
