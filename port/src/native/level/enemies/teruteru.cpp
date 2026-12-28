// Teruteru (teruteru.asm): a ghost that hovers back and forth and swoops
// down when Wario's below it, blinding him; then it sits on his head, and
// only shows while he can see. Being thrown takes one of its hits, which
// are its substate's low nibble, as a boss's are.
#include "enemy.hpp"

namespace wl3::level {

class Teruteru : public Enemy {
public:
	explicit Teruteru(GB *gb) : Enemy(gb, BANK_TeruteruFunc, KIND) {}

	void start() { set_update(INIT); }
	void init()
	{
		if (!blind())
			flags() &= ~OBJFLAG_INVISIBLE;
		set_update(UPDATE);
		substate() &= ~OBJSUBFLAG_UNINITIALISED;
		restore_hits();
		reset();
	}
	void update()
	{
		if (blind())
			flags() |= OBJFLAG_INVISIBLE;
		else
			flags() &= ~OBJFLAG_INVISIBLE;
		Enemy::update();
	}

private:
	enum : uint8_t {
		SWOOP_START = OBJSTATE_SPECIAL_1,
		SWOOPING = OBJSTATE_SPECIAL_2,
		RISING = OBJSTATE_SPECIAL_3,
		TURNING = OBJSTATE_5A,
		ON_WARIO = OBJSTATE_5B,
	};
	static constexpr uint8_t HITS = 8, FLIGHT = 100; // (frames from side to side)

	bool blind() const { return mem_.transformation() == TRANSFORMATION_BLIND; }
	void restore_hits() { substate() = (substate() & OBJSUBFLAGS_MASK) | HITS; }
	void set_height(int8_t top, int8_t bottom)
	{
		mem_.cur_obj_coll_box_top() = static_cast<uint8_t>(top);
		mem_.cur_obj_coll_box_bottom() = static_cast<uint8_t>(bottom);
	}
	void set_hit_box() override { set_height(-7, -1); }
	void set_flying_box() { set_height(-20, -15); }

	// -- Flying --
	void reset() override
	{
		set_sides(-7, 6);
		face_wario();
		start_walking();
	}
	void start_walking() override
	{
		hover();
		var3() = 0;
		var1() = FLIGHT / 2;
		set_interaction(OBJ_INTERACTION_01);
		set_flying_box();
	}
	void hover()
	{
		state() = OBJSTATE_WALK;
		show(kind_.standing);
	}
	bool wario_below() const
	{
		const uint8_t below = static_cast<uint8_t>(mem_.wario_screen_y_pos() - screen_y());
		return below >= 24 && below < 0x80 && wario_near(24);
	}
	void walk() override
	{
		if (!blind() && wario_below()) {
			enter(SWOOP_START, ADDR_Frameset_68b84, 20);
			return;
		}
		apply_y_movement_loop(ADDR_Data_604c0); // bobs
		var1() = facing_right() ? var1() + 1 : var1() - 1;
		if (var1() == (facing_right() ? FLIGHT : 0))
			enter(TURNING, kind_.turning, 26);
		else
			move_ahead();
	}
	void own_state(uint8_t which) override
	{
		switch (which) {
		case SWOOP_START:
			if (count_down()) {
				enter(SWOOPING, ADDR_Frameset_68b8b, 40);
				set_interaction(OBJ_INTERACTION_TERUTERU);
			}
			return;
		case SWOOPING: swoop(); return;
		case RISING:
			if (state_duration() == 60)
				show(ADDR_Frameset_68b90);
			if (count_down())
				hover();
			else
				move_up();
			return;
		case TURNING:
			apply_y_movement_loop(ADDR_Data_604c0);
			if (state_duration() == 9) {
				state_duration() = 8;
				turn_round();
			} else if (count_down()) {
				hover();
			}
			return;
		case ON_WARIO: sit_on_wario(); return;
		}
		reset();
	}
	void swoop() // after Wario
	{
		if (count_down()) {
			enter(RISING, ADDR_Frameset_68bae, 80);
			set_interaction(OBJ_INTERACTION_01);
			return;
		}
		if (wario_side() == RIGHT)
			move_right();
		else if (right_of_wario())
			move_left();
		move_down_fast();
	}
	void sit_on_wario()
	{
		no_actions();
		if (!blind()) {
			start_wobble(mem_.direction() ? RIGHT : LEFT);
			return;
		}
		flags() &= ~OBJFLAG_INVISIBLE;
		y() = static_cast<uint16_t>(mem_.wario_y() - 12);
		x() = mem_.wario_x();
	}

	// -- What's done to it --
	void touched(uint8_t side_state) override
	{
		if (side_state == OBJSTATE_0E)
			state() = ON_WARIO;
		else
			reset();
	}
	void start_bumped(Side from) override { start_wobble(from); }
	void start_stunned(Side side) override
	{
		state() = by_side(side, OBJSTATE_STUN_LEFT, OBJSTATE_STUN_RIGHT);
		decrement_boss_hits();
		if ((substate() & 0x0f) == 1) {
			vanish(true);
			return;
		}
		show(kind_.hit);
		become_harmless();
		stunned(side);
	}
	void start_lying() override
	{
		restore_hits();
		Enemy::start_lying();
	}
	void start_carried(Side side) override
	{
		if (side == RIGHT)
			restore_hits();
		Enemy::start_carried(side);
	}
	void start_getting_up() override // flies up
	{
		enter(OBJSTATE_40, ADDR_Frameset_68b99, 80);
		var3() = 0;
		set_interaction(OBJ_INTERACTION_01);
		set_flying_box();
		getting_up();
	}
	void getting_up() override
	{
		if (count_down())
			state() = OBJSTATE_00;
		else
			move_up();
	}
	// (it doesn't walk)
	void start_standing_fall() override { reset(); }
	void start_turning() override { reset(); }
	void turning() override { reset(); }

	static constexpr uint16_t INIT = ADDR_TeruteruFunc__Init;
	static constexpr uint16_t UPDATE = ADDR_TeruteruFunc__Update;
	static constexpr Kind KIND{.num_states = STATES, .standing = {ADDR_Frameset_68b64, ADDR_Frameset_68b6d},
		.hit = ADDR_Frameset_68ba5, .knocked = ADDR_Frameset_68ba2, .turning = {ADDR_Frameset_68b76, ADDR_Frameset_68b7d}};
};

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(TeruteruFunc), [](GB *gb) { Teruteru(gb).start(); }},
	{OBJECT_UPDATE(TeruteruFunc__Init), [](GB *gb) { Teruteru(gb).init(); }},
	{OBJECT_UPDATE(TeruteruFunc__Update), [](GB *gb) { Teruteru(gb).update(); }},
};

} // namespace wl3::level

using Teruteru = wl3::level::Teruteru;

PORT_LOCAL_EX(TeruteruFunc, Func_449d1, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_0E); }
PORT_LOCAL_EX(TeruteruFunc, Func_449d7, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_5B); }
PORT_LOCAL_EX(TeruteruFunc, Func_44a09, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(TeruteruFunc, Func_44a25, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(TeruteruFunc, Func_44a5d, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_SPECIAL_3); }
PORT_LOCAL_EX(TeruteruFunc, Func_44a72, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(TeruteruFunc, Func_44a97, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(TeruteruFunc, Func_44ac1, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_WALK); }
PORT_LOCAL_EX(TeruteruFunc, Func_44b2d, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_5A); }
PORT_LOCAL_EX(TeruteruFunc, Func_44b61, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44b7f, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(TeruteruFunc, Func_44b8d, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44bab, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(TeruteruFunc, Func_44bb9, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(TeruteruFunc, Func_44bc0, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(TeruteruFunc, Func_44be1, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(TeruteruFunc, Func_44bf8, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c12, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_10); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c32, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_40); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c3f, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c49, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c70, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c7a, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c84, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44c8e, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44caa, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44cbd, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(TeruteruFunc, Func_44cd0, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(TeruteruFunc, Func_44cef, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(TeruteruFunc, Func_44cff, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(TeruteruFunc, Func_44d16, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(TeruteruFunc, Func_44d27, 0, ALL_REGISTERS) { Teruteru(gb).run(OBJSTATE_12); }
