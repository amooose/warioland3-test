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

	bool ignores_wario() const override { return wario_.transformation() == TRANSFORMATION_HOT_WARIO; }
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
