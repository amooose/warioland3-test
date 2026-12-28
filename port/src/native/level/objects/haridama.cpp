// Haridama (haridama.asm): a spiny ball crawling back and forth that
// curls up and rolls when Wario's near ahead of it; knocked into water
// it floats up and drifts about. See object.hpp.
#include "../object.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t INIT = ADDR_HaridamaFunc__Init;
constexpr uint16_t UPDATE = ADDR_HaridamaFunc__Update;
constexpr uint16_t IN_WATER = ADDR_HaridamaFunc__Func_490e8;

constexpr uint8_t TURNING = 0x5a;
constexpr uint8_t CURLING = 0x5b;
constexpr uint8_t ROLLING = 0x32;
constexpr uint8_t FLOATING = 0x38;

class Haridama : public Object {
public:
	explicit Haridama(GB *gb) : Object(gb, BANK_HaridamaFunc) {}

	void start() { set_update(INIT); } // HaridamaFunc
	void init(); // .Init
	void update(); // .Update
	void crawl(); // .Func_48f28
	void floating(); // .Func_49094
	void in_water(); // .Func_490e8
	void drift_right(); // .Func_49184
	bool wall(bool right); // .Func_49199, .Func_491b6

private:
	void turn(uint16_t frameset); // .asm_48f8e
	void curl(uint16_t frameset); // .asm_48fa2
	void uncurl(); // .Func_48fae
	void reset(); // .asm_49054
	void roll_on(bool right); // .asm_48ff6
	void hit_from(bool right_side); // .asm_49013 / .asm_49006
	void drift_left(); // .asm_4916a
};

} // namespace

void Haridama::init()
{
	flags() = (flags() & ~OBJFLAG_INVISIBLE) | OBJFLAG_NO_COLLISION;
	set_update(UPDATE);
	set_sides(-8, 7);
	set_bottom(-3);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	if (left_of_wario()) {
		face(RIGHT);
		set_frameset(ADDR_Frameset_69290);
	} else {
		face(LEFT);
		set_frameset(ADDR_Frameset_6927f);
	}
}

// a wall 8 pixels up and 9 to the left, or 8 to the right
bool Haridama::wall(bool right)
{
	look_at(y() - 8, right ? x() + 8 : x() - 9);
	return Object::wall();
}

void Haridama::turn(uint16_t frameset)
{
	set_frameset(frameset);
	state_duration() = 27;
	state() = TURNING;
	set_interaction(OBJ_INTERACTION_06);
}

void Haridama::curl(uint16_t frameset)
{
	set_frameset(frameset);
	state_duration() = 18;
	state() = CURLING;
}

// crawls slowly, turning at walls; curls up when Wario's level with it
// and close ahead
void Haridama::crawl()
{
	bool right = facing_right();
	uint8_t dy = dy_from_wario();
	if (dy < 0x08 || dy >= 0xe8) {
		uint8_t dx = dx_from_wario();
		if (right ? dx >= 0xc0 : dx < 0x40) {
			curl(right ? ADDR_Frameset_692ce : ADDR_Frameset_692c7);
			return;
		}
	}
	if (!wall(right)) {
		move_slowly(right ? RIGHT : LEFT);
		return;
	}
	turn(right ? ADDR_Frameset_692aa : ADDR_Frameset_692a1);
}

void Haridama::uncurl()
{
	if (!count_down())
		return;
	set_interaction(OBJ_INTERACTION_HARIDAMA);
	state() = ROLLING;
	set_frameset(facing_right() ? ADDR_Frameset_692c2 : ADDR_Frameset_692bd);
}

void Haridama::reset()
{
	state() = 0;
	set_frameset(facing_right() ? ADDR_Frameset_69290 : ADDR_Frameset_6927f);
}

void Haridama::roll_on(bool right)
{
	turn(right ? ADDR_Frameset_692aa : ADDR_Frameset_692a1);
}

// hit from the right (state 2) or left (3): rolls away, or turns if it
// was rolling that way
void Haridama::hit_from(bool right_side)
{
	state() = ROLLING;
	bool right = facing_right();
	if (right != right_side) {
		roll_on(right);
		return;
	}
	set_frameset(right_side ? ADDR_Frameset_692b8 : ADDR_Frameset_692b3);
}

void Haridama::update()
{
	uint8_t s = state();
	if (!s) {
		crawl();
		return;
	}
	if (s == TURNING) { // turns round halfway through
		if (state_duration() == 13) {
			--state_duration();
			turn_round();
			return;
		}
		if (count_down())
			reset();
		return;
	}
	if (s == CURLING) {
		uncurl();
		return;
	}
	if (s == OBJSTATE_BUMP_LEFT_START) {
		hit_from(true);
		return;
	}
	if (s == OBJSTATE_BUMP_RIGHT_START) {
		hit_from(false);
		return;
	}
	switch (s & 0xfe) {
	case 0x08: // pounded
		if (!(mem_.cur_obj_unk1d() & 0x80)) {
			hit_from(facing_right());
			return;
		}
		set_interaction(OBJ_INTERACTION_06);
		state() = FLOATING;
		set_frameset(facing_right() ? ADDR_Frameset_692de : ADDR_Frameset_692d5);
		return;
	case ROLLING: {
		bool right = facing_right();
		if (!wall(right)) {
			move_fast(right ? RIGHT : LEFT);
			return;
		}
		turn(right ? ADDR_Frameset_692aa : ADDR_Frameset_692a1);
		return;
	}
	case FLOATING:
		floating();
		return;
	default:
		roll_on(facing_right());
		return;
	}
}

// up through water until its top's out of it
void Haridama::floating()
{
	uint16_t y_pos = static_cast<uint16_t>(y() - 0x11);
	mem_.pos_y() = y_pos;
	uint16_t x_pos = static_cast<uint16_t>(x() - 8);
	mem_.pos_x() = x_pos;
	if (!ceiling() && mem_.is_in_water_or_sand()) {
		mem_.pos_y() = y_pos;
		x_pos = static_cast<uint16_t>(x() + 7);
		mem_.pos_x() = x_pos;
		if (!ceiling()) {
			move_up_slowly();
			return;
		}
	}
	set_update(IN_WATER);
	state_duration() = 100;
	state() = 0;
}

// drifting for a while (a pixel every 4 frames), pushed by hits
void Haridama::in_water()
{
	uint8_t s = state();
	if (!s) {
		if (count_down()) {
			set_update(UPDATE);
			bool right = facing_right();
			uint8_t f = frame();
			if (right ? f >= 0x1a : f < 0x1a) {
				reset();
				return;
			}
			face(right ? LEFT : RIGHT);
			turn(right ? ADDR_Frameset_692a1 : ADDR_Frameset_692aa);
			return;
		}
		if (mem_.global_counter() & 0b11)
			return;
		bool right = facing_right();
		if (!wall(right)) {
			move(right ? RIGHT : LEFT);
			return;
		}
		substate() ^= 0x80;
		return;
	}
	if (s == OBJSTATE_BUMP_LEFT) {
		drift_left();
		return;
	}
	if (s == OBJSTATE_BUMP_RIGHT) {
		drift_right();
		return;
	}
	if (left_of_wario()) {
		state() = OBJSTATE_BUMP_LEFT;
		face(LEFT);
	} else {
		state() = OBJSTATE_BUMP_RIGHT;
		face(RIGHT);
	}
	var1() = 60;
}

void Haridama::drift_left()
{
	if (!--var1()) {
		state() = 0;
		return;
	}
	if (!wall(false)) {
		move_left();
		return;
	}
	state() = OBJSTATE_BUMP_RIGHT;
	face(RIGHT);
}

void Haridama::drift_right()
{
	if (!--var1()) {
		state() = 0;
		return;
	}
	if (!wall(true)) {
		move_right();
		return;
	}
	state() = OBJSTATE_BUMP_LEFT;
	face(LEFT);
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(HaridamaFunc), [](GB *gb) { Haridama(gb).start(); }},
	{OBJECT_UPDATE(HaridamaFunc__Init), [](GB *gb) { Haridama(gb).init(); }},
	{OBJECT_UPDATE(HaridamaFunc__Update), [](GB *gb) { Haridama(gb).update(); }},
	{OBJECT_UPDATE(HaridamaFunc__Func_490e8), [](GB *gb) { Haridama(gb).in_water(); }},
};

} // namespace wl3::level

using Haridama = wl3::level::Haridama;

PORT_LOCAL_EX(HaridamaFunc, Func_48f28, 0, ALL_REGISTERS) { Haridama(gb).crawl(); }
PORT_LOCAL_EX(HaridamaFunc, Func_49094, 0, ALL_REGISTERS) { Haridama(gb).floating(); }
PORT_LOCAL_EX(HaridamaFunc, Func_49184, 0, ALL_REGISTERS) { Haridama(gb).drift_right(); }
PORT_LOCAL_EX(HaridamaFunc, Func_49199, 0, ALL_REGISTERS) { Haridama(gb).wall(false); }
PORT_LOCAL_EX(HaridamaFunc, Func_491b6, 0, ALL_REGISTERS) { Haridama(gb).wall(true); }
