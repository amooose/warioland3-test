// Togeba (togeba.asm): a spiked shell that pops out its spikes when hit.
// A ground pound's shake flips it over: it falls, sinks slowly (carrying
// Wario down if he stands on it) and rights itself on reaching a wall.
// See object.hpp.
#include "../object.hpp"
#include "../../data/level/objects/togeba.hpp"

namespace wl3::level {

namespace {

class Togeba : public Object {
public:
	explicit Togeba(GB *gb) : Object(gb, BANK_TogebaFunc) {}

	void init(); // TogebaFunc
	void reset(); // .Func_48d9b
	void idle(); // .Func_48db7
	void flipped(); // .Func_48e02
	void right_itself(); // .Func_48e2b
	void righting(); // .Func_48e3e
	void sinking(); // .Func_48e46
	void rising(); // .Func_48ecc

private:
	bool wall(uint16_t x_pos);
	void sink();
};

} // namespace

void Togeba::init()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_sides(-12, 11);
	reset();
}

void Togeba::reset()
{
	set_frameset(frames::RESET);
	state_duration() = 0;
	state() = 0;
	set_update(IDLE);
	set_interaction(OBJ_INTERACTION_FULL_STING);
}

// spikes out for a while when hit; flipped by a strong ground shake
void Togeba::idle()
{
	if (camera_.ground_shake_counter() >= 0x10) {
		set_update(FLIPPED);
		set_frameset(frames::IDLE);
		state_duration() = 48;
		set_interaction(OBJ_INTERACTION_0B);
		var3() = 0;
		return;
	}
	if (state_duration()) {
		if (count_down())
			set_frameset(frames::RESET);
		return;
	}
	if (!state())
		return;
	state() = 0;
	set_frameset(frames::IDLE_2);
	state_duration() = 22;
	flags() &= ~OBJFLAG_NO_COLLISION;
}

// bounced up and down, then walkable
void Togeba::flipped()
{
	apply_y_movement(moves::FLIPPED);
	if (!count_down())
		return;
	set_update(SINKING);
	set_frameset(frames::FLIPPED);
	var3() = 0;
	state() = 0;
	set_interaction(OBJ_INTERACTION_WALKABLE);
}

void Togeba::right_itself()
{
	set_update(RIGHTING);
	set_frameset(frames::RIGHT_ITSELF);
	state_duration() = 16;
}

void Togeba::righting()
{
	if (count_down())
		reset();
}

bool Togeba::wall(uint16_t x_pos)
{
	blocks_state_.pos_x() = x_pos;
	return landing_floor();
}

// a pixel down every other frame, with Wario on it
void Togeba::sinking()
{
	blocks_state_.pos_y() = y();
	if (wall(static_cast<uint16_t>(x() - 0x0c)) || wall(static_cast<uint16_t>(x() + 0x0b))) {
		right_itself();
		return;
	}
	if (state_duration() && !--state_duration())
		set_frameset(frames::FLIPPED);
	uint8_t s = state();
	if (s == OBJSTATE_VANISH_TOUCH) { // pounded
		state() = 0;
		set_frameset(frames::SINKING);
		state_duration() = 27;
	} else if (s) { // hit from below: up a bit
		state() = 0;
		set_frameset(frames::SINKING_2);
		state_duration() = 10;
		if (object_.touched_side() & 0x80) {
			set_update(RISING);
			return;
		}
	}
	sink();
}

void Togeba::sink()
{
	if (!(game_.global_counter() & 1))
		return;
	if (flags() & OBJFLAG_STEPPED) {
		flags() &= ~OBJFLAG_STEPPED;
		move_wario_down(0x01);
		home::handle_downwards_floor_transition(gb_);
	}
	move_down();
}

void Togeba::rising()
{
	move_up_fast();
	if (!count_down())
		return;
	set_update(SINKING);
	set_frameset(frames::FLIPPED);
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(TogebaFunc), [](GB *gb) { Togeba(gb).init(); }},
	{OBJECT_UPDATE(TogebaFunc__Func_48db7), [](GB *gb) { Togeba(gb).idle(); }},
	{OBJECT_UPDATE(TogebaFunc__Func_48e02), [](GB *gb) { Togeba(gb).flipped(); }},
	{OBJECT_UPDATE(TogebaFunc__Func_48e3e), [](GB *gb) { Togeba(gb).righting(); }},
	{OBJECT_UPDATE(TogebaFunc__Func_48e46), [](GB *gb) { Togeba(gb).sinking(); }},
	{OBJECT_UPDATE(TogebaFunc__Func_48ecc), [](GB *gb) { Togeba(gb).rising(); }},
};

} // namespace wl3::level
