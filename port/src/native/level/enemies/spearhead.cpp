// Spearhead (spearhead.asm): walks with its spear out, which stings, and
// puts it away to turn round. At night it sleeps until Wario's near. Once
// it gets up again it's angry, with the spear straight out.
#include "enemy.hpp"

namespace wl3::level {

class Spearhead : public Enemy {
public:
	explicit Spearhead(GB *gb) : Enemy(gb, BANK_SpearheadFunc, KIND) {}

	void start()
	{
		set_update(INIT);
		var1() = 0;
	}
	void init()
	{
		Enemy::init(UPDATE);
		if (progress_.day_night() & 1)
			fall_asleep();
		else
			reset();
	}
	void fall_asleep()
	{
		set_interaction(OBJ_INTERACTION_01);
		state() = SLEEPING;
		show(ADDR_Frameset_68234);
		set_hit_box();
	}
	void land_angry()
	{
		set_interaction(OBJ_INTERACTION_FRONT_STING);
		set_spear_box();
		enter(ANGRY, SPEAR_OUT, 32);
	}

private:
	enum : uint8_t { SLEEPING = OBJSTATE_SPECIAL_1, ANGRY = OBJSTATE_SPECIAL_2, WAKING = OBJSTATE_SPECIAL_3 };
	static constexpr uint8_t GOT_UP = 0xff; // var1: it'll be angry when it lands

	void set_hit_box() override { set_sides(-6, 5); }
	void set_spear_box()
	{
		if (facing_right())
			set_sides(-7, 9);
		else
			set_sides(-10, 6);
	}

	void reset() override
	{
		Enemy::reset();
		set_spear_box();
	}
	void start_walking() override
	{
		if (var1() == GOT_UP) {
			land_angry();
			return;
		}
		set_interaction(OBJ_INTERACTION_01);
		set_spear_box();
		enter(OBJSTATE_WALK, kind_.standing, 10);
	}
	void walk() override
	{
		if (shaken())
			return;
		if (state_duration()) {
			if (count_down())
				set_interaction(OBJ_INTERACTION_FRONT_STING);
			return;
		}
		if (on_floor() && !walk_on(9))
			state() = OBJSTATE_TURN_AROUND_START;
	}

	void own_state(uint8_t which) override
	{
		switch (which) {
		case SLEEPING: sleep(); return;
		case WAKING:
			if (count_down())
				start_turning();
			return;
		case ANGRY:
			if (shaken() || !count_down())
				return;
			var1() = 0;
			state() = OBJSTATE_WALK;
			show(kind_.standing);
			return;
		case OBJSTATE_3B: roll(RIGHT); return;
		case OBJSTATE_3C: roll(LEFT); return;
		}
		reset();
	}
	void sleep() // with its back to Wario
	{
		face(other(wario_side()));
		if (wario_level(32) && wario_near(32)) {
			enter(WAKING, WAKE, 32);
			if (facing_right())
				set_spear_box();
		} else if (!shaken()) {
			on_floor();
		}
	}

	// The spear away first (wCurObjStateDuration), then round (wCurObjVar1)
	void start_turning() override
	{
		enter(OBJSTATE_TURN_AROUND, kind_.turning, 48);
		var1() = 28;
	}
	void turning() override
	{
		if (shaken())
			return;
		if (state_duration()) {
			if (count_down()) {
				set_hit_box();
				set_interaction(OBJ_INTERACTION_01);
				show(TURN);
			}
		} else {
			var1() = var1() - 1;
			if (!var1()) {
				state() = OBJSTATE_LAND;
				turn_round();
				return;
			}
		}
		fall_if_no_floor(OBJSTATE_STANDING_FALL_START);
	}

	// -- What's done to it --
	void start_bumped(Side from) override
	{
		Enemy::start_bumped(from);
		show(from == LEFT ? BUMPED_LEFT : BUMPED_RIGHT);
	}
	void touched(uint8_t side_state) override
	{
		if (!start_rolling(side_state))
			reset();
	}
	void roll(Side side)
	{
		if (rolled(side))
			state() = OBJSTATE_TURN_AROUND_START;
	}
	void getting_up() override
	{
		if (!count_down()) {
			rise();
			return;
		}
		state() = OBJSTATE_00;
		var1() = GOT_UP;
	}
	void start_fully_thrown(Side side) override
	{
		state() = by_side(side, OBJSTATE_FULL_THROW_LEFT, OBJSTATE_FULL_THROW_RIGHT);
		show(FLYING);
		fully_thrown(side);
	}

	static constexpr uint16_t INIT = ADDR_SpearheadFunc__Init;
	static constexpr uint16_t UPDATE = ADDR_SpearheadFunc__Update;
	static constexpr Look SPEAR_OUT{ADDR_Frameset_68208, ADDR_Frameset_68213}, WAKE{ADDR_Frameset_6827c, ADDR_Frameset_68287},
		TURN{ADDR_Frameset_6821e, ADDR_Frameset_68229}, BUMPED_LEFT{ADDR_Frameset_6826e, ADDR_Frameset_681f6},
		BUMPED_RIGHT{ADDR_Frameset_681ff, ADDR_Frameset_68265}, FLYING{ADDR_Frameset_68292, ADDR_Frameset_6829b};
	static constexpr Kind KIND{.num_states = STATES_WITH_FULL_THROW, .standing = {ADDR_Frameset_681d2, ADDR_Frameset_681db},
		.hit = {ADDR_Frameset_681e4, ADDR_Frameset_681ed}, .knocked = ADDR_Frameset_68277,
		.turning = {ADDR_Frameset_6824f, ADDR_Frameset_6825a}};
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(SpearheadFunc), [](GB *gb) { Spearhead(gb).start(); }},
	{OBJECT_UPDATE(SpearheadFunc__Init), [](GB *gb) { Spearhead(gb).init(); }},
	{OBJECT_UPDATE(SpearheadFunc__Update), [](GB *gb) { Spearhead(gb).update(); }},
};

} // namespace wl3::level
