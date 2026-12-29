// Omodonmeka (omodonmeka.asm): a flying machine that hovers, opens its
// mouth when Wario's close and above, swallows him and carries him up
// (flat Wario rides it instead). And the one carrying an Omodon, which
// swallows Wario and hands him to it, and the Omodon itself, which drops
// onto the ground as a block. See object.hpp.
#include "../object_engine/shared_states.hpp"
#include "../../data/level/bosses/omodonmeka.hpp"

namespace wl3::level {

namespace {

// .asm_42249's jumptable, by the substate's low nybble
constexpr uint16_t HANDLERS[] = {
	HOVER, HOVER, FALL_BACK, RISE_BACK, KNOCKED, CARRY_UP, CARRY_HOVER, CARRY_WAIT,
	MOUTH_OPEN,
};
constexpr uint8_t NUM_HANDLERS = sizeof(HANDLERS) / sizeof(HANDLERS[0]);

// .asm_42525's jumptable, by the substate's low nybble
constexpr uint16_t OWO_HANDLERS[] = {
	WAIT_STEP, WAIT_STEP, STEPPED, HAND_OVER, RISE,
};
constexpr uint8_t NUM_OWO_HANDLERS = sizeof(OWO_HANDLERS) / sizeof(OWO_HANDLERS[0]);

class Omodonmeka : public SharedStates {
public:
	explicit Omodonmeka(GB *gb) : SharedStates(gb, BANK_OmodonmekaFunc) {}

	void start(); // OmodonmekaFunc
	void got_on(); // .Func_42199
	void run(uint16_t handler);
	void with_omodon_start(uint16_t omodon); // OmodonmekaWithOmodon1Func, ...2Func
	void with_omodon(); // OmodonmekaWithOmodonFunc
	void run_owo(uint16_t handler);
	void omodon_start(); // Func_4279c
	void omodon(); // .Func_427a9
	void omodon_idle(); // Func_42767
	void omodon_fall(); // Func_42767.asm_4277f
	void owner_stepped(); // .Func_42894
	void find_owner_state(); // .Func_42935
	void bob(); // Func_42725
	void block(); // Func_42754

private:
	void set_substate(uint8_t mask, uint8_t v) { substate() = (substate() & mask) | v; }
	void dispatch(); // .asm_42249
	void knocked(uint16_t routine); // .asm_421fa
	bool hit(uint8_t s);
	bool auto_move_over();
	void wario_above(uint8_t offset);
	bool at_start() const;
	bool wario_near(uint8_t &dx);
	void swallow(); // .Func_42559
	void omodon_land(); // .asm_4283c
	void look_above_wario();
	ObjectSlot find(uint8_t mask, uint8_t want) const;
};

} // namespace

void Omodonmeka::start()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(UPDATE);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_sides(-13, -3);
	set_bottom(-7);
	var1() = object_.y().lo();
	var2() = object_.y().hi();
	run(START_HOVER);
}

void Omodonmeka::dispatch()
{
	uint8_t i = substate() & 0x0f;
	if (i >= NUM_HANDLERS) {
		impossible(gb_);
		return;
	}
	run(HANDLERS[i]);
}

// Wario got on (swallowed, or flat on top)
void Omodonmeka::got_on()
{
	state() = 0;
	set_frameset(frames::GOT_ON);
	uint8_t e, d;
	if (wario_.transformation() == TRANSFORMATION_FLAT_WARIO) {
		state_duration() = 24;
		e = 0x07;
		d = 0x07;
	} else {
		e = 0x05;
		d = 0x1a;
	}
	uint16_t wario_y = wario_.y();
	y() = static_cast<uint16_t>(wario_y - d);
	uint16_t wario_x = static_cast<uint16_t>(x() - 8);
	wario_.x() = wario_x;
	set_substate(0xf0, e);
	set_bottom(-7);
	dispatch();
}

void Omodonmeka::knocked(uint16_t routine)
{
	set_update(routine);
	var3() = 0;
	var2() = 2;
	set_frameset(frames::KNOCKED);
	no_actions();
	state() = OBJSTATE_3A;
}

// the hits both handle: true if it's one
bool Omodonmeka::hit(uint8_t s)
{
	switch (s) {
	case 0x04:
		knocked(ATTACKED_RIGHT);
		return true;
	case 0x05:
		knocked(ATTACKED_LEFT);
		return true;
	case 0x28:
		knocked(KNOCKED_LEFT);
		return true;
	case 0x29:
		knocked(KNOCKED_RIGHT);
		return true;
	case 0x0a:
		vanish_for_good();
		return true;
	default:
		return false;
	}
}

// once the auto-move is over, back to state 1
bool Omodonmeka::auto_move_over()
{
	no_actions();
	if (wario_.auto_move_state())
		return false;
	state() = OBJSTATE_LAND;
	return true;
}

// its y position at the given offset above Wario's
void Omodonmeka::wario_above(uint8_t offset)
{
	uint16_t wario_y = wario_.y();
	y() = static_cast<uint16_t>(wario_y - offset);
}

// back at its starting position (var1/var2)
bool Omodonmeka::at_start() const
{
	return object_.y().hi() == var2() && object_.y().lo() == var1();
}

// Wario's within $28 pixels across (dx: its distance)
bool Omodonmeka::wario_near(uint8_t &dx)
{
	dx = static_cast<uint8_t>(static_cast<uint8_t>(screen_x() + 0x22) - static_cast<uint8_t>(wario_.screen_x_pos() + 0x2a));
	return dx < 0x28 || dx >= 0xd8;
}

void Omodonmeka::run(uint16_t handler)
{
	switch (handler) {
	case UPDATE: {
		uint8_t s = state();
		if (!s) {
			dispatch();
			return;
		}
		if (s == OBJSTATE_ACTIVATE) {
			got_on();
			return;
		}
		if (hit(s))
			return;
		state() = 0;
		set_substate(0xf0, 0x04);
		var3() = 0;
		var2() = 0;
		set_frameset(frames::RUN);
		dispatch();
		return;
	}
	case CARRY_WAIT: { // lines up with Wario
		if (auto_move_over())
			return;
		uint8_t d = --state_duration();
		if (d == 0x10)
			wario_above(0x0e);
		else if (d == 0x07)
			wario_above(0x16);
		return;
	}
	case CARRY_UP: { // rises with Wario until the ceiling or its top position
		if (auto_move_over())
			return;
		look_at(y() - 0x1d, x());
		bool stop = ceiling() & 0x0f;
		if (!stop)
			stop = y() == static_cast<uint16_t>((var1() | var2() << 8) - 0x40);
		if (stop) {
			set_substate(0xf0, 0x06);
			var3() = 0;
			set_frameset(frames::GOT_ON);
			return;
		}
		if (!(game_.global_counter() & 0x07))
			play_sfx(SFX_087);
		move_wario_up(0x01);
		home::handle_upwards_floor_transition(gb_);
		move_up();
		return;
	}
	case CARRY_HOVER: {
		if (auto_move_over())
			return;
		apply_y_movement_loop(moves::RUN);
		uint16_t wario_y = static_cast<uint16_t>(y() + 0x1a);
		wario_.y() = wario_y;
		return;
	}
	case HOVER: { // opens its mouth when Wario's close and above
		apply_y_movement_loop(moves::RUN);
		if (!(flags() & OBJFLAG_ON_SCREEN))
			return;
		if (wario_.transformation() == TRANSFORMATION_PUFFY_WARIO)
			return;
		uint8_t dx;
		if (!wario_near(dx))
			return;
		if (!above_wario())
			return;
		set_frameset(frames::RUN_HOVER);
		set_substate(0xf0, 0x08);
		play_sfx(SFX_08C);
		return;
	}
	case MOUTH_OPEN: { // closes it when Wario moves away, or swallows him
		if (!(game_.global_counter() & 0x1f))
			play_sfx(SFX_08C);
		apply_y_movement_loop(moves::RUN);
		uint8_t dx;
		if (wario_near(dx)) {
			bool above = above_wario();
			if (dx < 0x10 || dx >= 0xf0) {
				if (!above)
					return;
				set_frameset(frames::RUN_MOUTH_OPEN);
				set_substate(0xf0, 0x02);
				var3() = 0;
				set_bottom(0);
				play_sfx(SFX_088);
				return;
			}
			if (above)
				return;
		}
		set_substate(0xf0, 0x01);
		set_frameset(frames::RUN_MOUTH_OPEN_2);
		return;
	}
	case FALL_BACK: // falls back to the ground
		apply_y_movement(moves::RUN_FALL_BACK);
		look_at(y(), x());
		if (!landing_floor())
			return;
		stand_on_floor();
		set_interaction(OBJ_INTERACTION_01);
		set_bottom(-7);
		set_frameset(frames::GOT_ON);
		set_substate(0xf0, 0x03);
		return;
	case RISE_BACK: // rises back to its starting position
		if (!at_start()) {
			move_up();
			return;
		}
		run(START_HOVER);
		return;
	case START_HOVER:
		set_substate(OBJSUBFLAGS_MASK, 0x1);
		var3() = 0;
		set_frameset(frames::RUN_MOUTH_OPEN_2);
		set_interaction(OBJ_INTERACTION_OMODONMEKA);
		return;
	case KNOCKED:
		no_actions();
		apply_y_movement(moves::RUN_KNOCKED);
		apply_x_movement_loop(moves::RUN_KNOCKED_2);
		if (wario_.transformation() != TRANSFORMATION_FLAT_WARIO)
			return;
		if (!at_start())
			return;
		set_bottom(-7);
		run(START_HOVER);
		return;
	default:
		impossible(gb_);
		return;
	}
}

// spawns the Omodon riding it (unless it's already about)
void Omodonmeka::with_omodon_start(uint16_t omodon)
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(rom::OMODONMEKA_WITH_OMODON_FUNC);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_sides(-13, -3);
	set_bottom(-7);
	if (same_transient_objects()) {
		swallow();
		return;
	}
	create_object_at_offset(omodon);
	set_frameset(frames::GOT_ON);
	state_duration() = 0;
	var3() = 0;
	run_owo(WAIT_STEP);
}

void Omodonmeka::with_omodon()
{
	uint8_t s = state();
	if (!s) {
		uint8_t i = substate() & 0x0f;
		if (i >= NUM_OWO_HANDLERS) {
			impossible(gb_);
			return;
		}
		run_owo(OWO_HANDLERS[i]);
		return;
	}
	if (hit(s))
		return;
	state() = OBJSTATE_3A;
	var3() = 0;
	var2() = 0;
	set_frameset(frames::RUN);
	state_duration() = 2;
	set_update(OWO_KNOCKED);
	run_owo(OWO_KNOCKED);
}

void Omodonmeka::swallow()
{
	set_substate(OBJSUBFLAGS_MASK, 0x3);
	set_frameset(frames::RUN_MOUTH_OPEN);
	state_duration() = 40;
}

// the active object (flags & mask == want) whose OBJ_UNK_01/02 match its
// own (the one that spawned it), if any
ObjectSlot Omodonmeka::find(uint8_t mask, uint8_t want) const
{
	uint8_t lo = object_.map_spot_lo(), hi = object_.map_spot_hi();
	return object_.find([&](ObjectSlot o) { return (o.flags() & mask) == want && o.map_spot_lo() == lo && o.map_spot_hi() == hi; });
}

void Omodonmeka::run_owo(uint16_t handler)
{
	switch (handler) {
	case WAIT_STEP: // waits for Wario to step on it
		if (wario_.transformation() == TRANSFORMATION_FLAT_WARIO) {
			bob();
			return;
		}
		set_substate(OBJSUBFLAGS_MASK, 0x2);
		set_frameset(frames::OWO);
		state_duration() = 60;
		flags() &= ~OBJFLAG_STEPPED;
		return;
	case STEPPED:
		if (!count_down())
			return;
		swallow();
		return;
	case SWALLOW:
		swallow();
		return;
	case HAND_OVER: { // lines up with its Omodon, then hands Wario to it
		if (state_duration() == 40) {
			ObjectSlot omodon = find(0x41, 0x41);
			if (!omodon)
				return;
			uint8_t sy = omodon.screen_y();
			if (static_cast<uint8_t>(sy - 0x10) != screen_y() && static_cast<uint8_t>(sy - 0x0f) != screen_y()) {
				move_down();
				return;
			}
		}
		if (!count_down())
			return;
		set_substate(0xf0, 0x04);
		set_frameset(frames::GOT_ON);
		state_duration() = 50;
		ObjectSlot omodon = find(0x41, 0x41);
		if (!omodon)
			return;
		omodon.state() = OBJSTATE_SPECIAL_1;
		omodon.state_duration() = 51;
		omodon.frameset_offset() = 0;
		omodon.frame_duration() = 0;
		omodon.frameset_ptr() = 0x4f42;
		omodon.coll_box_bottom() = 0x10;
		--omodon.coll_box_left();
		++omodon.coll_box_right();
		return;
	}
	case RISE: { // rises, carrying Wario if he's on it
		if (flags() & OBJFLAG_STEPPED) {
			if (game_.global_counter() & 1)
				return;
			move_wario_up(0x01);
			home::handle_upwards_floor_transition(gb_);
		}
		if (--state_duration()) {
			move_up();
			return;
		}
		set_substate(0xf0, 0x01);
		var3() = 0;
		return;
	}
	case OWO_KNOCKED:
		no_actions();
		apply_y_movement(moves::RUN_KNOCKED);
		apply_x_movement_loop(moves::RUN_KNOCKED_2);
		return;
	default:
		impossible(gb_);
		return;
	}
}

// bobs up and down along Data_40000 (flat Wario on it)
void Omodonmeka::bob()
{
	uint8_t i = var3();
	uint8_t a = mem_[static_cast<uint16_t>((tables::BOB & 0xff00) | static_cast<uint8_t>(i + tables::BOB))];
	if (a == 0x80) {
		uint8_t c = static_cast<uint8_t>(static_cast<uint8_t>(i + tables::BOB) - 0x3f);
		a = mem_[static_cast<uint16_t>((tables::BOB & 0xff00) | c)];
		var3() = 1;
		--state_duration();
	} else {
		++var3();
	}
	if (!a)
		return;
	y() = static_cast<uint16_t>(y() + static_cast<int8_t>(a));
}

// a block for a while, then stands again
void Omodonmeka::block()
{
	flags() &= ~OBJFLAG_STEPPED;
	if (!state_duration())
		return;
	if (!count_down())
		return;
	set_frameset(frames::BLOCK);
}

void Omodonmeka::omodon_start()
{
	flags() |= OBJFLAG_NO_COLLISION;
	set_update(OMODON_UPDATE);
	omodon();
}

void Omodonmeka::look_above_wario()
{
	wario_above(0x18);
}

// a block on the ground
void Omodonmeka::omodon_land()
{
	state_duration() = 28;
	set_interaction(OBJ_INTERACTION_SOLID);
	state() = OBJSTATE_SPECIAL_3;
}

void Omodonmeka::omodon()
{
	find_owner_state();
	switch (state()) {
	case 0x00:
		omodon_idle();
		return;
	case 0x2d: // rises with Wario in it
		owner_stepped();
		if (state_duration() == 51) {
			--state_duration();
			return;
		}
		if ((flags() & OBJFLAG_STEPPED) && (game_.global_counter() & 1))
			return;
		if (!count_down()) {
			move_up();
			return;
		}
		set_frameset(frames::BLOCK);
		state() = 0;
		var3() = 0;
		set_bottom(11);
		return;
	case 0x2e: { // falls, and shakes the ground when it lands
		apply_y_movement(moves::OMODON);
		look_at(y() + 0x0f, x());
		if (!landing_floor())
			return;
		y() = static_cast<uint16_t>(blocks_state_.pos_y() - 0x0f);
		play_sfx(SFX_063);
		ground_shake(0x18);
		set_frameset(frames::OMODON);
		omodon_land();
		return;
	}
	case 0x2f:
		block();
		return;
	case 0x2a: // .Func_4284d
		set_frameset(frames::OMODON);
		state_duration() = 20;
		state() = OBJSTATE_5A;
		look_above_wario();
		return;
	case 0x5a: // .Func_4286b
		if (state_duration() == 20) {
			if (wario_.auto_move_state()) {
				move_down_fast();
				return;
			}
			look_above_wario();
		}
		if (!count_down())
			return;
		no_actions_for(31); // no_actions_for 31
		omodon_land();
		return;
	default:
		state() = 0;
		omodon_idle();
		return;
	}
}

void Omodonmeka::omodon_idle()
{
	flags() |= OBJFLAG_NO_COLLISION;
	if (wario_.transformation() == TRANSFORMATION_FLAT_WARIO) {
		bob();
		owner_stepped();
		flags() &= ~OBJFLAG_STEPPED;
		return;
	}
	omodon_fall();
}

void Omodonmeka::omodon_fall()
{
	state() = OBJSTATE_SPECIAL_2;
	var3() = 0;
	set_frameset(frames::OMODON_FALL);
	set_interaction(OBJ_INTERACTION_OMODON);
	++object_.coll_box_left();
	--object_.coll_box_right();
}

// passes being stepped on to the Omodonmeka it rides; falls if that's
// knocked
void Omodonmeka::owner_stepped()
{
	ObjectSlot owner = find(0x43, 0x03);
	if (!owner)
		return;
	owner.flags() = (owner.flags() & ~OBJFLAG_STEPPED) | (flags() & OBJFLAG_STEPPED);
	if (owner.state() != OBJSTATE_3A)
		return;
	omodon_fall();
}

// substate $10 while the Omodonmeka it rides is about, else 0
void Omodonmeka::find_owner_state()
{
	substate() = find(0x41, 0x01) ? 0x10 : 0;
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(OmodonmekaFunc), [](GB *gb) { Omodonmeka(gb).start(); }},
	{OBJECT_UPDATE(OmodonmekaFunc__Func_42218), [](GB *gb) { Omodonmeka(gb).run(UPDATE); }},
	{OBJECT_UPDATE(OmodonmekaWithOmodon1Func), [](GB *gb) { Omodonmeka(gb).with_omodon_start(ADDR_ObjParams_Omodon1); }},
	{OBJECT_UPDATE(OmodonmekaWithOmodon2Func), [](GB *gb) { Omodonmeka(gb).with_omodon_start(ADDR_ObjParams_Omodon2); }},
	{OBJECT_UPDATE(OmodonmekaWithOmodonFunc), [](GB *gb) { Omodonmeka(gb).with_omodon(); }},
	{OBJECT_UPDATE(OmodonmekaWithOmodonFunc__Func_42714), [](GB *gb) { Omodonmeka(gb).run_owo(OWO_KNOCKED); }},
	{OBJECT_UPDATE(Func_4279c), [](GB *gb) { Omodonmeka(gb).omodon_start(); }},
	{OBJECT_UPDATE(Func_4279c__Func_427a9), [](GB *gb) { Omodonmeka(gb).omodon(); }},
};

} // namespace wl3::level
