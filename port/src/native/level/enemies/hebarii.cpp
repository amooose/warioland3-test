// Hebarii (hebarii.asm): crawls along the ceiling and stops to drop spikes.
// A ground shake brings it down, on its back; Wario can then throw it until
// it vanishes.
#include "enemy.hpp"

namespace wl3::level {

class Hebarii : public Enemy {
public:
	explicit Hebarii(GB *gb) : Enemy(gb, BANK_HebariiFunc, KIND) {}

	void start() { set_update(INIT); }
	void init()
	{
		Enemy::init(ATTACHED);
		set_sides(-7, 5);
		mem_.cur_obj_coll_box_bottom() = static_cast<uint8_t>(-12);
		show(CRAWL);
		state_duration() = 20;
		var1() = false;
		face_wario();
	}
	void attached(); // to the ceiling
	void detached() { run(state()); }
	void run(uint8_t state);

private:
	static constexpr uint8_t FALLING = OBJSTATE_SPECIAL_1;

	void crawl();
	void drop_spikes();
	void fall_off();
	void fall_to_floor();
	void knocked_down(Look look, uint16_t update);

	void walk() override // or rather, lie there for a while
	{
		if (!shaken() && count_down())
			start_lying();
	}
	void start_turning() override { walk(); }
	void own_state(uint8_t) override { fall_to_floor(); } // FALLING, the only one

	void become_harmless() override {} // it already is
	void start_bumped(Side from) override { start_wobble(from); }
	void start_wobble(Side side) override
	{
		Enemy::start_wobble(side);
		set_interaction(OBJ_INTERACTION_00);
	}
	void attacked(Side from) override
	{
		if (from == LEFT)
			knocked_down(ADDR_Frameset_6842a, ADDR_Func_3326);
		else
			knocked_down(ADDR_Frameset_6842d, ADDR_Func_3317);
	}
	void flung(Side to) override
	{
		if (to == LEFT)
			knocked_down(ADDR_Frameset_6842d, ADDR_Func_33f8);
		else
			knocked_down(ADDR_Frameset_6842a, ADDR_Func_3407);
	}
	void start_knocked_off(Side side) override
	{
		state() = by_side(side, OBJSTATE_44, OBJSTATE_45);
		var3() = 0;
		var2() = 2;
	}
	void start_picked_up(Side side) override
	{
		show(kind_.hit);
		Enemy::start_picked_up(side);
	}
	void start_fully_thrown(Side side) override
	{
		state() = by_side(side, OBJSTATE_FULL_THROW_LEFT, OBJSTATE_FULL_THROW_RIGHT);
		show(side == LEFT ? ADDR_Frameset_68421 : ADDR_Frameset_68418);
		fully_thrown(side);
	}
	void start_lying() override // vanishes
	{
		enter(OBJSTATE_3F, ADDR_Frameset_68430, 35);
		let_go();
		lying();
	}
	void lying() override
	{
		no_actions();
		if (count_down())
			despawn();
	}

	static constexpr uint16_t INIT = ADDR_HebariiFunc + 0x0a; // .Init
	static constexpr uint16_t ATTACHED = ADDR_HebariiFunc + 0x73; // .AttachedUpdate
	static constexpr uint16_t DETACHED = ADDR_HebariiFunc + 0x157; // .DetachedUpdate
	static constexpr Look CRAWL{ADDR_Frameset_683e4}, STOP{ADDR_Frameset_683ed};
	static constexpr Kind KIND{.num_states = STATES_WITH_FULL_THROW, .hit = ADDR_Frameset_683fb};
};

void Hebarii::run(uint8_t which)
{
	switch (which) {
	// What would leave it on its feet makes it vanish
	case OBJSTATE_00:
	case OBJSTATE_LAND:
	case OBJSTATE_VANISH_TOUCH:
	case OBJSTATE_0B:
	case OBJSTATE_0C:
	case OBJSTATE_0D:
	case OBJSTATE_0E:
	case OBJSTATE_10:
	case OBJSTATE_STANDING_FALL_START:
	case OBJSTATE_1A:
	case OBJSTATE_1B:
	case OBJSTATE_1C:
	case OBJSTATE_1D:
	case OBJSTATE_1E:
	case OBJSTATE_1F:
	case OBJSTATE_ACTIVATE:
	case OBJSTATE_2B:
	case OBJSTATE_2C:
	case OBJSTATE_SPECIAL_2:
	case OBJSTATE_SPECIAL_3:
	case OBJSTATE_FALL:
	case OBJSTATE_ATTACKED_LEFT:
	case OBJSTATE_ATTACKED_RIGHT:
	case OBJSTATE_3A:
	case OBJSTATE_3B:
	case OBJSTATE_3C:
	case OBJSTATE_3D:
	case OBJSTATE_3E:
	case OBJSTATE_40:
	case OBJSTATE_STANDING_FALL:
	case OBJSTATE_TURN_AROUND:
	case OBJSTATE_58:
	case OBJSTATE_59:
	case OBJSTATE_5A:
	case OBJSTATE_5B:
	case OBJSTATE_5C:
	case OBJSTATE_5D: vanish(true); return;
	default: Enemy::run(which); return;
	}
}

// -- On the ceiling ---------------------------------------------------------

void Hebarii::attached()
{
	if (shaken(OBJSTATE_00)) {
		fall_off();
		return;
	}
	const uint8_t done_to_it = state();
	switch (done_to_it) {
	case OBJSTATE_ATTACKED_LEFT_START:
	case OBJSTATE_ATTACKED_RIGHT_START:
	case OBJSTATE_28:
	case OBJSTATE_29:
		set_update(DETACHED);
		run(done_to_it);
		return;
	case OBJSTATE_VANISH_TOUCH: vanish(true); return;
	case OBJSTATE_00: break;
	default:
		state() = OBJSTATE_00;
		flags() &= ~OBJFLAG_NO_COLLISION;
	}
	if (var1() == true)
		drop_spikes();
	else
		crawl();
}

void Hebarii::fall_off()
{
	set_update(DETACHED);
	show(ADDR_Frameset_683f8);
	set_sides(-6, 5);
	mem_.cur_obj_coll_box_bottom() = static_cast<uint8_t>(-1);
	mem_.cur_obj_coll_box_top() = static_cast<uint8_t>(-14);
	set_interaction(OBJ_INTERACTION_01);
	state() = FALLING;
	var3() = 0;
}

// A pixel every 4 frames, as long as there's ceiling and no wall
void Hebarii::crawl()
{
	if (count_down()) {
		show(STOP);
		state_duration() = 41;
		var1() = true; // stopped
		return;
	}
	if (mem_.global_counter() % 4)
		return;
	const uint16_t ahead = static_cast<uint16_t>(facing_right() ? x() + 9 : x() - 11);
	look_at(y() - 18, ahead);
	bool blocked = !hpos_block_unk4();
	if (!blocked) {
		look_at(y() - 8, ahead);
		blocked = hpos_block_unk4();
	}
	if (blocked)
		turn_round();
	else
		move_ahead();
}

void Hebarii::drop_spikes()
{
	if (state_duration() == 30) {
		state_duration() = 29;
		if (flags() & OBJFLAG_ON_SCREEN)
			create_object_at_offset(ADDR_ObjParams_HebariiProjectile);
	} else if (count_down()) {
		state_duration() = 126;
		var1() = false;
		show(CRAWL);
	}
}

// -- Off it -----------------------------------------------------------------

void Hebarii::fall_to_floor()
{
	look_at(y(), x());
	if (landing_floor()) {
		y() = mem_.pos_y();
		enter(OBJSTATE_WALK, kind_.hit, 160);
		set_interaction(OBJ_INTERACTION_00);
	} else if (mem_.is_in_water_or_sand()) {
		vanish(true);
	} else {
		apply_y_movement(ADDR_FallingYVel_Light);
	}
}

// Flies off for good: that's its update function from now on
void Hebarii::knocked_down(Look look, uint16_t update)
{
	knock(state(), look, 2);
	set_update(update);
}

// -- The spikes, objects of their own ---------------------------------------

class HebariiSpike : public Object {
public:
	explicit HebariiSpike(GB *gb) : Object(gb, BANK_HebariiFunc) {}

	void wait() // then falls, towards Wario if he's off to a side
	{
		flags() |= OBJFLAG_NO_COLLISION;
		state_duration() = state_duration() - 1;
		if (state_duration())
			return;
		state_duration() = 100;
		const uint8_t left_of_it = static_cast<uint8_t>(screen_x() - mem_.wario_screen_x_pos());
		if (left_of_it < 24 || left_of_it >= static_cast<uint8_t>(-24)) {
			set_update(SPIKE_DOWN);
			return;
		}
		set_update(SPIKE_LATERAL);
		if (left_of_it >= 0x80)
			substate() |= OBJSUBFLAG_HDIR;
		else
			substate() &= ~OBJSUBFLAG_HDIR;
	}
	void fall(bool sideways)
	{
		const bool odd_frame = mem_.global_counter() & 1;
		if (sideways && facing_right() && !odd_frame)
			move_right();
		else if (sideways && !facing_right() && odd_frame)
			move_left();
		if (!odd_frame)
			move_down();
		state_duration() = state_duration() - 1;
		if (state_duration() && !state()) { // nor did it hit him
			mem_.pos_y() = mem_.cur_obj_y();
			mem_.pos_x() = mem_.cur_obj_x();
			if (!hpos_block_unk1())
				return;
			y() = mem_.pos_y();
		}
		set_update(SPIKE_GONE);
		set_frameset(ADDR_Frameset_6840d);
		state_duration() = 24;
	}
	void break_up()
	{
		no_actions();
		state_duration() = state_duration() - 1;
		if (!state_duration())
			flags() = 0;
	}

private:
	static constexpr uint16_t SPIKE_LATERAL = ADDR_HebariiProjectileFunc + 0x3f; // .MoveWithLateral
	static constexpr uint16_t SPIKE_DOWN = ADDR_HebariiProjectileFunc + 0x4d; // .MoveWithoutLateral
	static constexpr uint16_t SPIKE_GONE = ADDR_HebariiProjectileFunc + 0x8c; // .Destroy
};

} // namespace wl3::level

using HebariiSpike = wl3::level::HebariiSpike;
using Hebarii = wl3::level::Hebarii;

PORT_EX(HebariiFunc, 0, ALL_REGISTERS) { Hebarii(gb).start(); }
PORT_LOCAL_EX(HebariiFunc, Init, 0, ALL_REGISTERS) { Hebarii(gb).init(); }
PORT_LOCAL_EX(HebariiFunc, AttachedUpdate, 0, ALL_REGISTERS) { Hebarii(gb).attached(); }
PORT_LOCAL_EX(HebariiFunc, DetachedUpdate, 0, ALL_REGISTERS) { Hebarii(gb).detached(); }
PORT_LOCAL_EX(HebariiFunc, Vanish, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(HebariiFunc, FallFromCeiling, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(HebariiFunc, Func_4a224, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_TURN_AROUND_START); }
PORT_LOCAL_EX(HebariiFunc, State0f, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_0F); }
PORT_LOCAL_EX(HebariiFunc, State3f, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(HebariiFunc, Func_4a26d, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(HebariiFunc, Func_4a277, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(HebariiFunc, StunLeftStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(HebariiFunc, StunLeft, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(HebariiFunc, StunRightStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(HebariiFunc, StunRight, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(HebariiFunc, State14, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(HebariiFunc, State15, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(HebariiFunc, PickedUpLeftStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(HebariiFunc, PickedUpRightStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(HebariiFunc, State19, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(HebariiFunc, State49, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(HebariiFunc, State18, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(HebariiFunc, State48, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(HebariiFunc, State12, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_12); }
PORT_LOCAL_EX(HebariiFunc, FullThrowLeftStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_FULL_THROW_LEFT_START); }
PORT_LOCAL_EX(HebariiFunc, FullThrowRightStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_FULL_THROW_RIGHT_START); }
PORT_LOCAL_EX(HebariiFunc, State28, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(HebariiFunc, State29, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(HebariiFunc, AttackedRightStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(HebariiFunc, AttackedLeftStart, 0, ALL_REGISTERS) { Hebarii(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_EX(HebariiProjectileFunc, 0, ALL_REGISTERS) { HebariiSpike(gb).wait(); }
PORT_LOCAL_EX(HebariiProjectileFunc, MoveWithLateral, 0, ALL_REGISTERS) { HebariiSpike(gb).fall(true); }
PORT_LOCAL_EX(HebariiProjectileFunc, MoveWithoutLateral, 0, ALL_REGISTERS) { HebariiSpike(gb).fall(false); }
PORT_LOCAL_EX(HebariiProjectileFunc, Destroy, 0, ALL_REGISTERS) { HebariiSpike(gb).break_up(); }
