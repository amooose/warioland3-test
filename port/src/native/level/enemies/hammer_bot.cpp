// The hammer bot (hammer_bot.asm): runs at Wario swinging its hammer, which
// makes him bounce. Hit on it, stars come out and it slides back.
#include "enemy.hpp"

namespace wl3::level {

class HammerBot : public Enemy {
public:
	explicit HammerBot(GB *gb) : Enemy(gb, BANK_HammerBotFunc, KIND) {}

	void start() { set_update(INIT); }
	void init()
	{
		Enemy::init(UPDATE);
		reset();
	}

private:
	enum : uint8_t { RAISING = OBJSTATE_SPECIAL_1, RUNNING = OBJSTATE_SPECIAL_2 };

	void set_hit_box() override { set_sides(-8, 7); }
	bool shaken() override { return Enemy::shaken(OBJSTATE_1A); } // it hops

	void walk() override
	{
		if ((flags() & OBJFLAG_ON_SCREEN) && game_.global_counter() % 32 == 0)
			play_sfx(SFX_107);
		if (shaken() || !on_floor())
			return;
		if (wario_level(24) && wario_ahead(64)) {
			enter(RAISING, SWING, 20);
			if (facing_right())
				set_sides(-8, 15);
			else
				set_sides(-16, 7);
			set_interaction(OBJ_INTERACTION_BOUNCY);
		} else if (!walk_on(7)) {
			state() = OBJSTATE_TURN_AROUND_START;
		}
	}

	void own_state(uint8_t which) override
	{
		switch (which) {
		case RAISING:
			if (!shaken() && count_down())
				state() = RUNNING;
			return;
		case RUNNING:
			if (game_.global_counter() % 16 == 0)
				play_sfx(SFX_107);
			if (shaken() || !on_floor())
				return;
			if (at_edge(15) || at_wall(15))
				state() = OBJSTATE_TURN_AROUND_START;
			else
				move_ahead();
			return;
		case OBJSTATE_3B: recoil(RIGHT); return;
		case OBJSTATE_3C: recoil(LEFT); return;
		}
		reset();
	}

	void start_turning() override
	{
		Enemy::start_turning();
		flags() |= OBJFLAG_PRIORITY;
	}

	// By the hammer
	void touched(uint8_t side_state) override
	{
		if (side_state != OBJSTATE_0B && side_state != OBJSTATE_0C) {
			reset();
			return;
		}
		const bool right = side_state == OBJSTATE_0B;
		state() = right ? OBJSTATE_3B : OBJSTATE_3C;
		set_frameset(right ? ADDR_Frameset_68b5e : ADDR_Frameset_68b61);
		state_duration() = 20;
		var2() = 2;
		flags() &= ~OBJFLAG_PRIORITY;
		play_sfx(SFX_049);
		create_object_at_offset(right ? ADDR_ObjParams_StarsLeft : ADDR_ObjParams_StarsRight);
	}
	void recoil(Side side)
	{
		if (var2())
			slide(side);
		else if (count_down())
			state() = OBJSTATE_TURN_AROUND_START;
	}

	static constexpr uint16_t INIT = ADDR_HammerBotFunc__Init;
	static constexpr uint16_t UPDATE = ADDR_HammerBotFunc__Update;
	static constexpr Kind KIND{STATES, {ADDR_Frameset_68b12, ADDR_Frameset_68b17}, {ADDR_Frameset_68b58, ADDR_Frameset_68b5b},
		{ADDR_Frameset_68b2e, ADDR_Frameset_68b37}, {ADDR_Frameset_68b40, ADDR_Frameset_68b45},
		{ADDR_Frameset_68b4a, ADDR_Frameset_68b51}, 26, 9, true};
	static constexpr Look SWING{ADDR_Frameset_68b1c, ADDR_Frameset_68b25};
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(HammerBotFunc), [](GB *gb) { HammerBot(gb).start(); }},
	{OBJECT_UPDATE(HammerBotFunc__Init), [](GB *gb) { HammerBot(gb).init(); }},
	{OBJECT_UPDATE(HammerBotFunc__Update), [](GB *gb) { HammerBot(gb).update(); }},
};

} // namespace wl3::level
