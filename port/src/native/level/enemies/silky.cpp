// Silky (silky.asm): a silkworm that spits string at Wario when he's level,
// which makes a ball of him.
#include "enemy.hpp"

namespace wl3::level {

class Silky : public Enemy {
public:
	explicit Silky(GB *gb) : Enemy(gb, BANK_SilkyFunc, KIND) {}

	void start() { set_update(INIT); }
	void init()
	{
		Enemy::init(UPDATE);
		reset();
	}

private:
	static constexpr uint8_t SPITTING = OBJSTATE_SPECIAL_1;

	void set_hit_box() override { set_sides(-6, 5); }
	void set_crawl_box()
	{
		if (facing_right())
			set_sides(-7, 7);
		else
			set_sides(-8, 6);
	}

	void reset() override
	{
		Enemy::reset();
		set_crawl_box();
	}
	void start_walking() override
	{
		Enemy::start_walking();
		set_crawl_box();
	}
	void walk() override
	{
		if (wario_.transformation() != TRANSFORMATION_BALL_O_STRING_WARIO && wario_level(15)) {
			if (wario_side() == facing())
				enter(SPITTING, SPIT, 35);
			else
				state() = OBJSTATE_TURN_AROUND_START;
			return;
		}
		crawl();
	}
	void crawl()
	{
		if (!shaken() && on_floor() && !walk_on(7))
			state() = OBJSTATE_TURN_AROUND_START;
	}

	void own_state(uint8_t which) override
	{
		switch (which) {
		case SPITTING:
			if (!state_duration()) { // crawls on with its string out
				crawl();
			} else if (!shaken() && count_down()) {
				set_interaction(OBJ_INTERACTION_SILKY);
				show(SPUN);
			}
			return;
		case OBJSTATE_3B: roll(RIGHT); return;
		case OBJSTATE_3C: roll(LEFT); return;
		}
		reset();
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

	void start_turning() override
	{
		enter(OBJSTATE_TURN_AROUND, kind_.turning, kind_.turn_frames);
		set_interaction(OBJ_INTERACTION_01);
	}
	void turning() override
	{
		if (shaken())
			return;
		if (!count_down()) {
			fall_if_no_floor(OBJSTATE_STANDING_FALL_START);
			return;
		}
		state() = OBJSTATE_LAND;
		turn_round();
	}

	// It only wobbles when bumped
	void start_bumped(Side from) override { start_wobble(from); }
	void start_wobble(Side side) override
	{
		Enemy::start_wobble(side);
		show(WOBBLING);
	}
	void start_lying() override
	{
		show(kind_.hit);
		Enemy::start_lying();
	}
	void start_fully_thrown(Side side) override
	{
		state() = by_side(side, OBJSTATE_FULL_THROW_LEFT, OBJSTATE_FULL_THROW_RIGHT);
		show(FLYING);
		fully_thrown(side);
	}

	static constexpr uint16_t INIT = ADDR_SilkyFunc__Init;
	static constexpr uint16_t UPDATE = ADDR_SilkyFunc__Update;
	static constexpr Kind KIND{STATES_WITH_FULL_THROW, {ADDR_Frameset_68744, ADDR_Frameset_6874d}, {},
		{ADDR_Frameset_6877a, ADDR_Frameset_68783}, ADDR_Frameset_687c6, {ADDR_Frameset_68768, ADDR_Frameset_68771}, 35, 0};
	static constexpr Look SPIT{ADDR_Frameset_687b0, ADDR_Frameset_687bb}, SPUN{ADDR_Frameset_68756, ADDR_Frameset_6875f},
		WOBBLING{ADDR_Frameset_6878c, ADDR_Frameset_68795}, FLYING{ADDR_Frameset_6879e, ADDR_Frameset_687a7};
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(SilkyFunc), [](GB *gb) { Silky(gb).start(); }},
	{OBJECT_UPDATE(SilkyFunc__Init), [](GB *gb) { Silky(gb).init(); }},
	{OBJECT_UPDATE(SilkyFunc__Update), [](GB *gb) { Silky(gb).update(); }},
};

} // namespace wl3::level
