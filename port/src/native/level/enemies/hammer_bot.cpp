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
		if ((flags() & OBJFLAG_ON_SCREEN) && mem_.global_counter() % 32 == 0)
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
			if (mem_.global_counter() % 16 == 0)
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

using HammerBot = wl3::level::HammerBot;

PORT_LOCAL_EX(HammerBotFunc, Func_44317, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(HammerBotFunc, Func_4434f, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(HammerBotFunc, Func_4438b, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_443a7, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(HammerBotFunc, Func_443bf, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(HammerBotFunc, Func_4446c, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(HammerBotFunc, Func_4448c, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(HammerBotFunc, Func_445c1, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_445c9, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_445f7, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_4461c, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(HammerBotFunc, Func_4462a, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_4464f, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(HammerBotFunc, Func_4465d, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(HammerBotFunc, Func_44665, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(HammerBotFunc, Func_44692, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(HammerBotFunc, Func_446a1, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(HammerBotFunc, Func_446bb, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(HammerBotFunc, Func_446c9, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(HammerBotFunc, Func_446d6, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_44703, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(HammerBotFunc, Func_4472f, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_44739, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_4476b, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_0B); }
PORT_LOCAL_EX(HammerBotFunc, Func_44778, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_0C); }
PORT_LOCAL_EX(HammerBotFunc, Func_4479d, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_3B); }
PORT_LOCAL_EX(HammerBotFunc, Func_447af, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_3C); }
PORT_LOCAL_EX(HammerBotFunc, Func_447c1, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(HammerBotFunc, Func_447cb, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(HammerBotFunc, Func_447d5, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_447f9, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_44839, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_4484c, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(HammerBotFunc, Func_4485f, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(HammerBotFunc, Func_44880, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(HammerBotFunc, Func_44890, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(HammerBotFunc, Func_448b1, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(HammerBotFunc, Func_448c2, 0, ALL_REGISTERS) { HammerBot(gb).run(OBJSTATE_12); }
