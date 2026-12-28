// Prince Froggy (prince_froggy.asm): the red one is stuck in the ground
// (and squeaks when stood on) until it's knocked loose; then, like the
// grey one, it sits, blowing a bubble (the prince froggy interaction:
// he gives Wario the frog gloves' ride). See object.hpp.
#include "../object_engine/shared_states.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t STUCK = ADDR_PrinceFroggyFunc__Update_Stuck;
constexpr uint16_t SITTING = ADDR_PrinceFroggyFunc__Update_Sitting;
constexpr uint16_t VANISHING = ADDR_PrinceFroggyFunc__Func_44220;

class PrinceFroggy : public SharedStates {
public:
	explicit PrinceFroggy(GB *gb) : SharedStates(gb, BANK_GreyPrinceFroggyFunc) {}

	void grey(); // GreyPrinceFroggyFunc
	void red(); // RedPrinceFroggyFunc
	// .Func_440c4 and the like: routine (Func_33f8...) takes over
	void hit(uint16_t routine);
	void stuck(); // .Update_Stuck
	void sitting(); // .Update_Sitting
	void sit(); // .Func_441dc
	void vanishing(); // .Func_44220

private:
	void set_up(uint16_t update);
	void shaken(); // .asm_44185
	void falling(); // .asm_44151
	void start_vanishing(); // .asm_4420a
	void settle(); // .asm_44166
};

} // namespace

void PrinceFroggy::set_up(uint16_t update)
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(update);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_sides(-20, 3);
	set_bottom(0);
}

void PrinceFroggy::grey()
{
	set_up(SITTING);
	sit();
}

void PrinceFroggy::red()
{
	set_up(STUCK);
	set_frameset(ADDR_Frameset_68ac6);
}

void PrinceFroggy::hit(uint16_t routine)
{
	set_update(routine);
	substate() &= OBJSUBFLAGS_MASK;
	var3() = 0;
	var2() = 1;
	no_actions();
	set_frameset(ADDR_Frameset_68ae6);
}

// a strong ground shake knocks it over
void PrinceFroggy::shaken()
{
	if (mem_.ground_shake_counter() < 0x10)
		return;
	state() = OBJSTATE_1B;
	var3() = 0;
	set_frameset(ADDR_Frameset_68ae6);
	state_duration() = 13;
	set_interaction(OBJ_INTERACTION_0B);
}

void PrinceFroggy::falling()
{
	state() = OBJSTATE_STANDING_FALL;
	var3() = 0;
}

void PrinceFroggy::start_vanishing()
{
	set_update(VANISHING);
	set_frameset(ADDR_Frameset_68ae6);
	state_duration() = 16;
	var3() = 0;
}

void PrinceFroggy::settle()
{
	state() = 0;
	set_frameset(ADDR_Frameset_68ac6);
	shaken();
}

void PrinceFroggy::stuck()
{
	uint8_t s = state();
	switch (s) {
	case 0: // squeaks when stood on
		if (!(flags() & OBJFLAG_STEPPED)) {
			shaken();
			return;
		}
		flags() &= ~OBJFLAG_STEPPED;
		state() = OBJSTATE_5A;
		set_frameset(ADDR_Frameset_68add);
		state_duration() = 111;
		return;
	case 0x1b: hop(); return;
	case 0x41: fall_standing(); return;
	case 0x13: // knocked loose
		set_update(SITTING);
		sit();
		return;
	case 0x11: falling(); return;
	case 0x5a: // until Wario steps off
		if (flags() & OBJFLAG_STEPPED) {
			flags() &= ~OBJFLAG_STEPPED;
			return;
		}
		settle();
		return;
	case 0x3b:
		if (!count_down())
			shaken();
		else
			settle();
		return;
	case 0x28: hit(KNOCKED_LEFT); return;
	case 0x29: hit(KNOCKED_RIGHT); return;
	case 0x04: hit(ATTACKED_RIGHT); return;
	case 0x05: hit(ATTACKED_LEFT); return;
	case 0x0a: start_vanishing(); return;
	default: // hit: wobbles
		state() = OBJSTATE_3B;
		set_frameset(ADDR_Frameset_68af2);
		state_duration() = 40;
		flags() &= ~OBJFLAG_NO_COLLISION;
		return;
	}
}

void PrinceFroggy::sitting()
{
	uint8_t s = state();
	switch (s) {
	case 0: shaken(); return;
	case 0x11: falling(); return;
	case 0x1b: hop(); return;
	case 0x41: fall_standing(); return;
	case 0x28: hit(KNOCKED_LEFT); return;
	case 0x29: hit(KNOCKED_RIGHT); return;
	case 0x04: hit(ATTACKED_RIGHT); return;
	case 0x05: hit(ATTACKED_LEFT); return;
	case 0x13: sit(); return;
	case 0x43: // blowing its bubble
		if (count_down()) {
			state() = 0;
			set_frameset(ADDR_Frameset_68ae9);
		}
		shaken();
		return;
	case 0x0a: start_vanishing(); return;
	default:
		state() = 0;
		sit();
		return;
	}
}

void PrinceFroggy::sit()
{
	state() = 0x43;
	set_frameset(ADDR_Frameset_68b01);
	state_duration() = 73;
	flags() &= ~OBJFLAG_NO_COLLISION;
	set_interaction(OBJ_INTERACTION_PRINCE_FROGGY);
	set_top(-26);
}

void PrinceFroggy::vanishing()
{
	no_actions();
	apply_y_movement(ADDR_Data_60040);
	if (!count_down())
		return;
	var2() = 8;
	move_left_by_var2();
	vanish(true);
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(GreyPrinceFroggyFunc), [](GB *gb) { PrinceFroggy(gb).grey(); }},
	{OBJECT_UPDATE(RedPrinceFroggyFunc), [](GB *gb) { PrinceFroggy(gb).red(); }},
	{OBJECT_UPDATE(PrinceFroggyFunc__Update_Stuck), [](GB *gb) { PrinceFroggy(gb).stuck(); }},
	{OBJECT_UPDATE(PrinceFroggyFunc__Update_Sitting), [](GB *gb) { PrinceFroggy(gb).sitting(); }},
	{OBJECT_UPDATE(PrinceFroggyFunc__Func_44220), [](GB *gb) { PrinceFroggy(gb).vanishing(); }},
};

} // namespace wl3::level

using PrinceFroggy = wl3::level::PrinceFroggy;

PORT_EX(PrinceFroggyFunc, 0, ALL_REGISTERS) { wl3::level::through_h(gb); PrinceFroggy(gb).hit(wl3::level::KNOCKED_LEFT); }
PORT_LOCAL_EX(PrinceFroggyFunc, Func_440ca, 0, ALL_REGISTERS) { wl3::level::through_h(gb); PrinceFroggy(gb).hit(wl3::level::KNOCKED_RIGHT); }
PORT_LOCAL_EX(PrinceFroggyFunc, Func_440d0, 0, ALL_REGISTERS) { wl3::level::through_h(gb); PrinceFroggy(gb).hit(wl3::level::ATTACKED_RIGHT); }
PORT_LOCAL_EX(PrinceFroggyFunc, Func_440d6, 0, ALL_REGISTERS) { wl3::level::through_h(gb); PrinceFroggy(gb).hit(wl3::level::ATTACKED_LEFT); }
PORT_LOCAL_EX(PrinceFroggyFunc, Func_441dc, 0, ALL_REGISTERS) { wl3::level::through_h(gb, wCurObjState); PrinceFroggy(gb).sit(); }
