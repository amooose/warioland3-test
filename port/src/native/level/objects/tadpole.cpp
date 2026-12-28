// The tadpoles (tadpole.asm): a spawner releases one when Wario's to its
// left and a bit below; it shows itself, leaps out to the left and falls
// until it splashes into water. See object.hpp.
#include "../object_engine/shared_states.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t SPAWNER_WAIT = ADDR_TadpoleSpawnerFunc__Func_49e4b;
constexpr uint16_t SPAWNER_DONE = ADDR_TadpoleSpawnerFunc__Func_49e7f;
constexpr uint16_t HIDDEN = ADDR_TadpoleFunc__Func_49eb3;
constexpr uint16_t READY = ADDR_TadpoleFunc__Func_49ece;
constexpr uint16_t LEAPING = ADDR_TadpoleFunc__Func_49f34;
constexpr uint16_t SPLASHED = ADDR_TadpoleFunc__Func_49fb5;

class Tadpole : public SharedStates {
public:
	explicit Tadpole(GB *gb) : SharedStates(gb, BANK_TadpoleSpawnerFunc) {}

	void spawner(); // TadpoleSpawnerFunc
	void spawner_wait(); // .Func_49e4b
	void spawner_done(); // .Func_49e7f
	void init(); // TadpoleFunc
	void hidden(); // .Func_49eb3
	void ready(); // .Func_49ece
	void leaping(); // .Func_49f34
	void splashed(); // .Func_49fb5

private:
	void knocked(uint16_t routine); // .asm_49f1c
	void hold() { no_actions(); }
};

} // namespace

void Tadpole::spawner()
{
	set_update(SPAWNER_WAIT);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	state_duration() = 180;
	flags() |= OBJFLAG_NO_COLLISION;
}

void Tadpole::spawner_wait()
{
	hold();
	frame_duration() = 2;
	if (left_of_wario())
		return;
	uint8_t below = static_cast<uint8_t>(screen_y() - mem_.wario_screen_y_pos());
	if (below >= 0x50 || below < 0x28)
		return;
	set_update(SPAWNER_DONE);
	create_object_at_offset(ADDR_ObjParams_Tadpole);
}

void Tadpole::spawner_done()
{
	hold();
	frame_duration() = 2;
	if (count_down())
		despawn();
}

void Tadpole::init()
{
	hold();
	set_update(HIDDEN);
	flags() |= OBJFLAG_INVISIBLE;
}

void Tadpole::hidden()
{
	hold();
	if (!(flags() & OBJFLAG_ON_SCREEN))
		return;
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(READY);
	set_frameset(ADDR_Frameset_69a33);
}

void Tadpole::ready()
{
	hold();
	if (state_duration()) {
		if (count_down())
			set_frameset(ADDR_Frameset_69a3d);
		return;
	}
	set_frameset(ADDR_Frameset_69a1a);
	state_duration() = 32;
	var1() = 0;
	set_update(LEAPING);
	play_sfx(SFX_07F);
}

void Tadpole::knocked(uint16_t routine)
{
	flags() |= OBJFLAG_NO_COLLISION;
	set_update(routine);
	var3() = 0;
	var2() = 2;
	hold();
	set_frameset(ADDR_Frameset_69a30);
}

// up and left for 32 frames, then falling and left, until in water
void Tadpole::leaping()
{
	uint8_t s = state();
	switch (s) {
	case 0: break;
	case 0x0b: // .asm_49efe
		set_update(KNOCKED_RIGHT);
		var3() = 0;
		var2() = 1;
		return;
	case 0x08: case 0x29: case 0x04: knocked(KNOCKED_RIGHT); return;
	case 0x09: case 0x28: case 0x05: knocked(KNOCKED_LEFT); return;
	case 0x0a: vanish_for_good(); return;
	default: state() = 0; break;
	}
	if (!var1()) {
		if (state_duration()) {
			--state_duration();
			apply_y_movement(ADDR_Data_60a20);
			move_fast(LEFT);
			return;
		}
		var3() = 0;
		var1() = 1;
		set_frameset(ADDR_Frameset_69a1d);
		return;
	}
	look_at(y(), x());
	landing_floor();
	if (!mem_.is_in_water_or_sand()) {
		apply_y_movement(ADDR_Data_60a40);
		move_fast(LEFT);
		return;
	}
	set_frameset(ADDR_Frameset_69a26);
	state_duration() = 9;
	set_update(SPLASHED);
}

void Tadpole::splashed()
{
	hold();
	if (count_down())
		flags() = 0;
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(TadpoleSpawnerFunc), [](GB *gb) { Tadpole(gb).spawner(); }},
	{OBJECT_UPDATE(TadpoleSpawnerFunc__Func_49e4b), [](GB *gb) { Tadpole(gb).spawner_wait(); }},
	{OBJECT_UPDATE(TadpoleSpawnerFunc__Func_49e7f), [](GB *gb) { Tadpole(gb).spawner_done(); }},
	{OBJECT_UPDATE(TadpoleFunc), [](GB *gb) { Tadpole(gb).init(); }},
	{OBJECT_UPDATE(TadpoleFunc__Func_49eb3), [](GB *gb) { Tadpole(gb).hidden(); }},
	{OBJECT_UPDATE(TadpoleFunc__Func_49ece), [](GB *gb) { Tadpole(gb).ready(); }},
	{OBJECT_UPDATE(TadpoleFunc__Func_49f34), [](GB *gb) { Tadpole(gb).leaping(); }},
	{OBJECT_UPDATE(TadpoleFunc__Func_49fb5), [](GB *gb) { Tadpole(gb).splashed(); }},
};

} // namespace wl3::level

using Tadpole = wl3::level::Tadpole;

