// Appleby (appleby.asm): pops out of the ground when on screen, and when
// Wario's in range throws an apple at him, then hides again; the apple
// rolls along and bounces off when hit. See object.hpp.
#include "../object.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t UPDATE = ADDR_ApplebyFunc__Update;
constexpr uint16_t ROLL_START_LEFT = ADDR_AppleFunc__Update1_Left;
constexpr uint16_t ROLL_START_RIGHT = ADDR_AppleFunc__Update1_Right;
constexpr uint16_t ROLL_LEFT = ADDR_AppleFunc__Update2_Left;
constexpr uint16_t ROLL_RIGHT = ADDR_AppleFunc__Update2_Right;
constexpr uint16_t BOUNCE_LEFT = ADDR_AppleFunc__Func_47bd3;
constexpr uint16_t BOUNCE_RIGHT = ADDR_AppleFunc__Func_47bd8;

class Appleby : public Object {
public:
	explicit Appleby(GB *gb) : Object(gb, BANK_ApplebyFunc) {}

	void init(); // ApplebyFunc
	void update(); // .Update
	void hidden(); // .Func_479e0
	void hit(uint8_t s); // .Func_47ab0
	void apple(uint16_t update); // AppleFunc
	void roll_start(bool right); // .Update1_Left, .Update1_Right
	void roll(bool right, bool fast); // .Update2_Left, .Update2_Right
	void bounce(bool right); // .Func_47bd8, .Func_47bd3

private:
	void aim(); // .asm_47a6b
	void knocked(uint16_t routine); // .asm_47af6
	void hide(); // .asm_47ac4
};

} // namespace

void Appleby::init()
{
	flags() = (flags() & ~OBJFLAG_INVISIBLE) | OBJFLAG_NO_COLLISION;
	set_update(UPDATE);
	set_frameset(ADDR_Frameset_689e9);
	state_duration() = 5;
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_sides(-8, 7);
	set_bottom(-1);
}

void Appleby::update()
{
	uint8_t s = state();
	if (!s) {
		hidden();
		return;
	}
	if (s < 0x2a) {
		hit(s);
		return;
	}
	switch (s) {
	case 0x5a: // popping up
		no_actions();
		if (!count_down())
			return;
		set_frameset(ADDR_Frameset_68a12);
		state() = OBJSTATE_5B;
		return;
	case 0x5b:
		aim();
		return;
	case 0x5c: // throwing (the apple at $46 frames left)
		if (state_duration() == 70) {
			create_object_at_offset(facing_right() ? ADDR_ObjParams_AppleRight : ADDR_ObjParams_AppleLeft);
		}
		if (count_down())
			hide();
		return;
	case 0x2d: // hiding
		no_actions();
		if (!count_down())
			return;
		set_frameset(ADDR_Frameset_689e9);
		state_duration() = 60;
		state() = 0;
		return;
	}
}

// pops up once its time's up on screen
void Appleby::hidden()
{
	no_actions();
	if (!(flags() & OBJFLAG_ON_SCREEN))
		return;
	if (!count_down())
		return;
	set_frameset(ADDR_Frameset_68a00);
	state_duration() = 29;
	state() = OBJSTATE_5A;
	flags() &= ~OBJFLAG_NO_COLLISION;
}

// waits, then turns to Wario if he's below it and within $40 pixels
void Appleby::aim()
{
	if (state_duration()) {
		--state_duration();
		return;
	}
	uint8_t below = static_cast<uint8_t>(static_cast<uint8_t>(mem_.wario_screen_y_pos() + 0x2a) - static_cast<uint8_t>(screen_y() + 0x2a));
	if (below < 0x04 || below >= 0x46)
		return;
	uint8_t dx = dx_from_wario();
	if (dx < 0x40) {
		face(LEFT);
		set_frameset(ADDR_Frameset_68a1f);
	} else if (dx >= 0xc0) {
		face(RIGHT);
		set_frameset(ADDR_Frameset_68a3a);
	} else {
		return;
	}
	state_duration() = 122;
	state() = OBJSTATE_5C;
}

void Appleby::hit(uint8_t s)
{
	switch (s) {
	case 0x0a: vanish_for_now(); return;
	case 0x04: knocked(ATTACKED_RIGHT); return;
	case 0x05: knocked(ATTACKED_LEFT); return;
	case 0x28: knocked(KNOCKED_LEFT); return;
	case 0x29: knocked(KNOCKED_RIGHT); return;
	default: hide(); return;
	}
}

void Appleby::hide()
{
	state() = 0x2d;
	set_frameset(ADDR_Frameset_68a09);
	state_duration() = 29;
	flags() |= OBJFLAG_NO_COLLISION;
}

void Appleby::knocked(uint16_t routine)
{
	set_update(routine);
	set_frameset(ADDR_Frameset_68a63);
	substate() &= OBJSUBFLAGS_MASK;
	var3() = 0;
	var2() = 2;
	no_actions();
}

// AppleFunc_Left / Right
void Appleby::apple(uint16_t update)
{
	set_update(update);
	flags() |= OBJFLAG_NO_COLLISION;
	play_sfx(SFX_067);
}

// rolls fast if Wario's at least $10 pixels ahead
void Appleby::roll_start(bool right)
{
	set_update(right ? ROLL_RIGHT : ROLL_LEFT);
	uint8_t apple_x = static_cast<uint8_t>(screen_x() + 0x2a);
	uint8_t wario_x = static_cast<uint8_t>(mem_.wario_screen_x_pos() + 0x2a);
	uint8_t from = right ? wario_x : apple_x, to = right ? apple_x : wario_x;
	if (from < to || static_cast<uint8_t>(from - to) < 0x10)
		return;
	var1() = 1;
	var2() = 2;
}

// var2 pixels a frame if fast, else every other frame; gone once
// collected, bounced off when hit
void Appleby::roll(bool right, bool fast)
{
	bool odd = mem_.global_counter() & 1;
	if (fast || (right ? odd : !odd)) {
		uint16_t step = var2();
		x() = static_cast<uint16_t>(right ? x() + step : x() - step);
	}
	uint8_t s = state();
	if (s == OBJSTATE_18) {
		flags() = 0;
		return;
	}
	if (s != OBJSTATE_19) {
		apply_y_movement(ADDR_Data_60670);
		return;
	}
	set_update(left_of_wario() ? BOUNCE_LEFT : BOUNCE_RIGHT);
	var3() = 0;
}

void Appleby::bounce(bool right)
{
	move(right ? RIGHT : LEFT);
	no_actions();
	apply_y_movement(ADDR_Data_60040);
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(ApplebyFunc), [](GB *gb) { Appleby(gb).init(); }},
	{OBJECT_UPDATE(ApplebyFunc__Update), [](GB *gb) { Appleby(gb).update(); }},
	{OBJECT_UPDATE(AppleFunc_Left), [](GB *gb) { Appleby(gb).apple(ROLL_START_LEFT); }},
	{OBJECT_UPDATE(AppleFunc_Right), [](GB *gb) { Appleby(gb).apple(ROLL_START_RIGHT); }},
	{OBJECT_UPDATE(AppleFunc__Update1_Left), [](GB *gb) { Appleby(gb).roll_start(false); }},
	{OBJECT_UPDATE(AppleFunc__Update1_Right), [](GB *gb) { Appleby(gb).roll_start(true); }},
	{OBJECT_UPDATE(AppleFunc__Update2_Left), [](GB *gb) { Appleby(gb).roll(false, true); }},
	{OBJECT_UPDATE(AppleFunc__Update2_Right), [](GB *gb) { Appleby(gb).roll(true, Memory(gb).cur_obj_var1()); }},
	{OBJECT_UPDATE(AppleFunc__Func_47bd3), [](GB *gb) { Appleby(gb).bounce(false); }},
	{OBJECT_UPDATE(AppleFunc__Func_47bd8), [](GB *gb) { Appleby(gb).bounce(true); }},
};

} // namespace wl3::level

using Appleby = wl3::level::Appleby;

PORT_LOCAL_EX(ApplebyFunc, Func_479e0, 0, ALL_REGISTERS) { wl3::level::through_h(gb); Appleby(gb).hidden(); }
PORT_LOCAL_EX(ApplebyFunc, Func_47ab0, 0, ALL_REGISTERS) { wl3::level::through_h(gb, wCurObjState); Appleby(gb).hit(gb->cpu.a); }
PORT_EX(AppleFunc, 0, ALL_REGISTERS) { Appleby(gb).apple(static_cast<uint16_t>(gb->cpu.a << 8 | gb->cpu.b)); }
// the asm tests the Z flag it's entered with (NZ from UpdateObject's
// `or BANK`) where it means var1
PORT_LOCAL_EX(AppleFunc, Update2_Left, 0, ALL_REGISTERS) { Appleby(gb).roll(false, !(gb->cpu.f & FLAG_Z)); }
