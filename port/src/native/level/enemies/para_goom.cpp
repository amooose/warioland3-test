// The Para-Goom (para_goom.asm): comes down on a parachute, whose top
// stings, and walks with a spear ahead of it; every so often it swaps one
// for the other.
#include "enemy.hpp"

namespace wl3::level {

class ParaGoom : public Enemy {
public:
	explicit ParaGoom(GB *gb) : Enemy(gb, BANK_ParaGoomFunc, KIND) {}

	void start() { set_update(INIT); }
	void init()
	{
		Enemy::init(UPDATE);
		reset();
	}

private:
	enum : uint8_t {
		RAISING = OBJSTATE_SPECIAL_1, // the spear, over its head
		LOWERING = OBJSTATE_SPECIAL_2,
		OPENING = OBJSTATE_5A, // the parachute
		FLOATING = OBJSTATE_5B,
		LANDED = OBJSTATE_5C,
	};
	// Its box's top, which also tells whether something sharp is over it
	static constexpr uint8_t TOP = static_cast<uint8_t>(-12), SHARP_TOP = static_cast<uint8_t>(-17);

	bool sharp_top() const { return mem_.cur_obj_coll_box_top() == SHARP_TOP; }
	void set_top(uint8_t interaction, uint8_t top)
	{
		set_interaction(interaction);
		mem_.cur_obj_coll_box_top() = top;
	}
	void sting_above() { set_top(OBJ_INTERACTION_TOP_STING, SHARP_TOP); }
	void become_harmless() override { set_top(OBJ_INTERACTION_00, TOP); }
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
		var1() = 0;
		Enemy::reset();
		set_top(OBJ_INTERACTION_01, TOP);
		set_spear_box();
		look_at(y(), x());
		if (landing_floor())
			return;
		state() = OBJSTATE_STANDING_FALL;
		state_duration() = 0;
		open_parachute();
	}
	void open_parachute()
	{
		show(FLOAT);
		sting_above();
	}

	// -- Walking --
	void start_walking() override
	{
		set_interaction(OBJ_INTERACTION_01);
		walk_with_spear();
	}
	void walk_with_spear()
	{
		set_spear_box();
		enter(OBJSTATE_WALK, kind_.standing, 10);
	}
	void walk_with_spear_up()
	{
		enter(OBJSTATE_WALK, SPEAR_UP, 0);
		sting_above();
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
		var1() = var1() + 1;
		if (!var1())
			swap();
		else if (on_floor())
			walk_ahead();
	}
	void swap()
	{
		if (sharp_top()) {
			enter(LOWERING, LOWER_SPEAR, 163);
			set_top(OBJ_INTERACTION_01, TOP);
		} else {
			enter(RAISING, RAISE_SPEAR, 163);
			set_interaction(OBJ_INTERACTION_01);
			set_hit_box();
		}
	}
	void walk_ahead()
	{
		const uint8_t reach = facing_right() ? mem_.cur_obj_coll_box_right() : -mem_.cur_obj_coll_box_left();
		if (at_edge_by(reach) || at_wall_by(reach))
			state() = OBJSTATE_TURN_AROUND_START;
		else
			move_ahead_slowly();
	}
	void start_turning() override { enter(OBJSTATE_TURN_AROUND, sharp_top() ? TURN_SPEAR_UP : kind_.turning, 68); }
	void turning() override
	{
		if (shaken())
			return;
		if (state_duration() == 39)
			set_interaction(OBJ_INTERACTION_01);
		if (!turned(39))
			return;
		if (sharp_top())
			walk_with_spear_up();
		else
			state() = OBJSTATE_LAND;
	}

	void own_state(uint8_t which) override
	{
		switch (which) {
		case RAISING:
			if (!shaken() && count_down())
				walk_with_spear_up();
			return;
		case LOWERING:
			if (!shaken() && count_down())
				walk_with_spear();
			return;
		case OBJSTATE_3B: roll(RIGHT); return;
		case OBJSTATE_3C: roll(LEFT); return;
		case OPENING:
			if (count_down()) {
				state() = FLOATING;
				var3() = 0;
				show(FLOAT);
			}
			return;
		case FLOATING: float_down(); return;
		case LANDED:
			if (!shaken() && count_down())
				state() = OBJSTATE_00;
			return;
		}
		reset();
	}

	// -- The parachute --
	void start_standing_fall() override
	{
		var3() = 0;
		if (sharp_top())
			enter(OBJSTATE_STANDING_FALL, OPEN_SPEAR_UP, 41);
		else
			enter(OBJSTATE_STANDING_FALL, OPEN, 56);
	}
	void standing_fall() override
	{
		if (!state_duration())
			float_down();
		else if (count_down())
			open_parachute();
	}
	void float_down()
	{
		if (!(mem_.global_counter() & 1))
			move_down();
		look_at(y(), x());
		mem_.obj_slope_interaction() = 0;
		if (landing_floor()) {
			y() = mem_.pos_y();
			enter(LANDED, ADDR_Frameset_6855f, 10);
		} else if (mem_.is_in_water_or_sand()) {
			state() = OBJSTATE_VANISH_TOUCH;
		}
	}
	// It gets up by jumping, and opens the parachute
	void start_getting_up() override
	{
		enter(OBJSTATE_40, ADDR_Frameset_684b4, 8);
		var3() = 0;
		sting_above();
		getting_up();
	}
	void getting_up() override
	{
		if (!count_down()) {
			look_at(y() - 8, x());
			if (!(ceiling() & 0x0f)) {
				apply_y_movement(ADDR_Data_60530);
				return;
			}
		}
		enter(OPENING, ADDR_Frameset_684b7, 4);
	}

	// -- What's done to it --
	void start_bumped(Side from) override
	{
		Enemy::start_bumped(from);
		show(sharp_top() ? SPEAR_UP : kind_.standing);
	}
	void touched(uint8_t side_state) override
	{
		if (side_state == OBJSTATE_0D)
			start_wobble(wario_side());
		else if (!start_rolling(side_state))
			reset();
	}
	void roll(Side side)
	{
		if (rolled(side))
			state() = OBJSTATE_TURN_AROUND_START;
	}
	void start_fully_thrown(Side side) override
	{
		state() = by_side(side, OBJSTATE_FULL_THROW_LEFT, OBJSTATE_FULL_THROW_RIGHT);
		show(ADDR_Frameset_684a1);
		fully_thrown(side);
	}

	static constexpr uint16_t INIT = ADDR_ParaGoomFunc__Init;
	static constexpr uint16_t UPDATE = ADDR_ParaGoomFunc__Update;
	static constexpr Look SPEAR_UP{ADDR_Frameset_6844b, ADDR_Frameset_68454}, RAISE_SPEAR{ADDR_Frameset_6845d, ADDR_Frameset_6847f},
		LOWER_SPEAR{ADDR_Frameset_6846e, ADDR_Frameset_68490}, TURN_SPEAR_UP{ADDR_Frameset_684d9, ADDR_Frameset_684e0},
		OPEN{ADDR_Frameset_684e7, ADDR_Frameset_6850a}, OPEN_SPEAR_UP{ADDR_Frameset_6852d, ADDR_Frameset_68546},
		FLOAT{ADDR_Frameset_684ba};
	static constexpr Kind KIND{.num_states = STATES_WITH_FULL_THROW, .standing = {ADDR_Frameset_68439, ADDR_Frameset_68442},
		.hit = {ADDR_Frameset_684aa, ADDR_Frameset_684af}, .knocked = {ADDR_Frameset_684aa, ADDR_Frameset_684af},
		.turning = {ADDR_Frameset_684cb, ADDR_Frameset_684d2}};
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(ParaGoomFunc), [](GB *gb) { ParaGoom(gb).start(); }},
	{OBJECT_UPDATE(ParaGoomFunc__Init), [](GB *gb) { ParaGoom(gb).init(); }},
	{OBJECT_UPDATE(ParaGoomFunc__Update), [](GB *gb) { ParaGoom(gb).update(); }},
};

} // namespace wl3::level

using wl3::level::ParaGoom;

PORT_LOCAL_EX(ParaGoomFunc, Func_41439, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_FULL_THROW_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41447, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_FULL_THROW_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Default, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(ParaGoomFunc, Func_414c0, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_414fb, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STANDING_FALL); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41517, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4152f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41567, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41598, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(ParaGoomFunc, Func_416b0, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_416b8, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_416fb, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41723, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41731, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41759, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41767, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4176f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(ParaGoomFunc, Func_417a2, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(ParaGoomFunc, Func_417b1, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(ParaGoomFunc, Func_417cb, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(ParaGoomFunc, Func_417e8, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4181c, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41830, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_5B); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4186f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_5C); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4188b, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_418c4, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_TURN_AROUND); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41904, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_0D); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41912, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_WOBBLE_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4191c, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_WOBBLE_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41954, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_0B); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4195b, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_0C); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4196c, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_3B); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4197f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_3C); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41992, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(ParaGoomFunc, Func_4199c, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(ParaGoomFunc, Func_419a6, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_419b0, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_419d5, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_419e8, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(ParaGoomFunc, Func_419fb, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41a1f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41a2f, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41a53, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(ParaGoomFunc, Func_41a64, 0, ALL_REGISTERS) { ParaGoom(gb).run(OBJSTATE_12); }
