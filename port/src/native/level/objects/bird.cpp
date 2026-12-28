// The birds (bird.asm): perched, turning now and then; when Wario's level
// with one and in front of it, it swoops at him. Knocked out of the air
// it's stunned (with stars; the blue bird recovers and flies off). See
// object.hpp.
#include "../object_engine/shared_states.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t INIT = ADDR_BirdFunc__Init;
constexpr uint16_t STUNNED = ADDR_BirdFunc__Func_43353;
constexpr uint16_t UPDATE = ADDR_BirdFunc__Update;
constexpr uint16_t BLUE_STUNNED = ADDR_BirdFunc__Func_4340b;
constexpr uint16_t BLUE_RECOVER = ADDR_BirdFunc__Func_43427;

constexpr uint8_t SWOOPING = 0x2f;

class Bird : public SharedStates {
public:
	explicit Bird(GB *gb) : SharedStates(gb, BANK_BirdFunc) {}

	void start() { set_update(INIT); } // BirdFunc
	void init(); // .Init
	void update(); // .Update
	void perched(); // .Func_432c2
	void swoop(); // .Func_43342
	void stunned(); // .Func_43353
	void blue_stunned(); // .Func_4340b
	void blue_recover(); // .Func_43427

private:
	void fly(); // .asm_43358
	void knocked(uint16_t routine); // .asm_433e8
	void hit(uint16_t stars); // .asm_43397
};

} // namespace

// facing Wario
void Bird::init()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(UPDATE);
	set_sides(-7, 6);
	set_bottom(-6);
	state_duration() = 0;
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	if (left_of_wario()) {
		face(RIGHT);
		set_frameset(ADDR_Frameset_687e4);
	} else {
		face(LEFT);
		set_frameset(ADDR_Frameset_687d3);
	}
}

void Bird::update()
{
	uint8_t s = state();
	switch (s) {
	case 0: perched(); return;
	case SWOOPING: swoop(); return;
	case 0x0b: hit(ADDR_ObjParams_BirdStars1); return;
	case 0x0c: hit(ADDR_ObjParams_BirdStars2); return;
	case 0x0a: vanish_for_good(); return;
	case 0x28: knocked(KNOCKED_LEFT); return;
	case 0x29: knocked(KNOCKED_RIGHT); return;
	case 0x04: knocked(ATTACKED_RIGHT); return;
	case 0x05: knocked(ATTACKED_LEFT); return;
	default: knocked((s & 1) ? KNOCKED_LEFT : KNOCKED_RIGHT); return;
	}
}

// on screen: turns when its time's up; swoops when Wario's within $18
// rows and less than $70 pixels in front (or turns to him, behind it)
void Bird::perched()
{
	if (!(flags() & OBJFLAG_ON_SCREEN))
		return;
	if (state_duration()) {
		if (!count_down())
			return;
		turn_round();
		set_frameset(facing_right() ? ADDR_Frameset_687e4 : ADDR_Frameset_687d3);
	}
	uint8_t dy = dy_from_wario();
	if (dy >= 0x18 && dy < 0xe8)
		return;
	uint8_t bird_x = static_cast<uint8_t>(screen_x() + 0x2a);
	uint8_t wario_x = static_cast<uint8_t>(mem_.wario_screen_x_pos() + 0x2a);
	uint8_t dx = static_cast<uint8_t>(bird_x - wario_x);
	bool wario_right = bird_x < wario_x;
	if (facing_right() != wario_right) { // facing away: turns to him
		set_frameset(ADDR_Frameset_687ff);
		state_duration() = 12;
		return;
	}
	if (wario_right ? dx < 0x90 : dx >= 0x70)
		return;
	set_frameset(wario_right ? ADDR_Frameset_687ce : ADDR_Frameset_687c9);
	state_duration() = 35;
	state() = SWOOPING;
	play_sfx(SFX_06F);
}

// after a wind-up, flies straight at speed
void Bird::swoop()
{
	if (state_duration()) {
		if (count_down())
			play_sfx(SFX_070);
		return;
	}
	fly();
}

void Bird::fly()
{
	move_fast(facing());
}

void Bird::stunned()
{
	no_actions();
	fly();
}

// hit while flying: knocked away (the way it faces); else stunned
void Bird::hit(uint16_t stars)
{
	state() = 0;
	if (flags() & OBJFLAG_NO_COLLISION) {
		knocked(facing_right() ? KNOCKED_LEFT : KNOCKED_RIGHT);
		return;
	}
	flags() |= OBJFLAG_NO_COLLISION;
	if (mem_.cur_obj_id() == BLUE_BIRD) {
		set_update(BLUE_STUNNED);
		state_duration() = 20;
		return;
	}
	set_update(STUNNED);
	create_object_at_offset(stars);
}

void Bird::knocked(uint16_t routine)
{
	flags() |= OBJFLAG_NO_COLLISION;
	set_update(routine);
	var2() = 2;
	var3() = 0;
	no_actions();
	set_frameset(facing_right() ? ADDR_Frameset_687fa : ADDR_Frameset_687f5);
}

void Bird::blue_stunned()
{
	no_actions();
	if (!count_down())
		return;
	set_frameset(ADDR_Frameset_687ff);
	state_duration() = 12;
	set_update(BLUE_RECOVER);
}

// turns round and flies off the other way
void Bird::blue_recover()
{
	no_actions();
	if (state()) {
		swoop();
		return;
	}
	if (!count_down())
		return;
	state() = OBJSTATE_LAND;
	if (facing_right()) {
		face(LEFT);
		set_frameset(ADDR_Frameset_687c9);
	} else {
		face(RIGHT);
		set_frameset(ADDR_Frameset_687ce);
	}
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(BirdFunc), [](GB *gb) { Bird(gb).start(); }},
	{OBJECT_UPDATE(BirdFunc__Init), [](GB *gb) { Bird(gb).init(); }},
	{OBJECT_UPDATE(BirdFunc__Update), [](GB *gb) { Bird(gb).update(); }},
	{OBJECT_UPDATE(BirdFunc__Func_43353), [](GB *gb) { Bird(gb).stunned(); }},
	{OBJECT_UPDATE(BirdFunc__Func_4340b), [](GB *gb) { Bird(gb).blue_stunned(); }},
	{OBJECT_UPDATE(BirdFunc__Func_43427), [](GB *gb) { Bird(gb).blue_recover(); }},
};

} // namespace wl3::level

using Bird = wl3::level::Bird;

PORT_LOCAL_EX(BirdFunc, Func_432c2, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Bird(gb).perched(); }
PORT_LOCAL_EX(BirdFunc, Func_43342, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Bird(gb).swoop(); }
