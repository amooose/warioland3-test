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

	static constexpr uint16_t INIT = ADDR_BrrrBearFunc__Init;
	static constexpr uint16_t UPDATE = ADDR_BrrrBearFunc__Update;
	static constexpr uint16_t FLAKE_GONE = ADDR_SnowflakeFunc__Update;
	static constexpr Kind KIND{STATES, {ADDR_Frameset_69115, ADDR_Frameset_69126}, {ADDR_Frameset_69137, ADDR_Frameset_6913a},
		ADDR_Frameset_6915b, ADDR_Frameset_69164, {ADDR_Frameset_69175, ADDR_Frameset_6917c}, 22, 6, true};
	static constexpr Look BREATHE{ADDR_Frameset_6913d, ADDR_Frameset_6914c}, GET_UP{ADDR_Frameset_69183, ADDR_Frameset_6918e};
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(BrrrBearFunc), [](GB *gb) { BrrrBear(gb).start(); }},
	{OBJECT_UPDATE(BrrrBearFunc__Init), [](GB *gb) { BrrrBear(gb).init(); }},
	{OBJECT_UPDATE(BrrrBearFunc__Update), [](GB *gb) { BrrrBear(gb).update(); }},
	{OBJECT_UPDATE(SnowflakeFunc_Left), [](GB *gb) { home::move_object_x(gb, -2); BrrrBear(gb).snowflake(); }},
	{OBJECT_UPDATE(SnowflakeFunc_Right), [](GB *gb) { home::move_object_x(gb, 2); BrrrBear(gb).snowflake(); }},
	{OBJECT_UPDATE(SnowflakeFunc__Update), [](GB *gb) { BrrrBear(gb).snowflake_gone(); }},
};

} // namespace wl3::level
