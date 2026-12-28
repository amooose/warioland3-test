// The stove (stove.asm): a heavy block Wario can push along the floor;
// it falls off edges (shaking the ground as it lands) and lights Wario
// on fire unless he's already transformed. See object.hpp.
#include "../object_engine/shared_states.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t UPDATE = ADDR_StoveFunc__Update;

class Stove : public SharedStates {
public:
	explicit Stove(GB *gb) : SharedStates(gb, BANK_StoveFunc) {}

	void init(); // StoveFunc
	void update(); // .Update

private:
	void set_fall(); // .set_fall
	void fall(); // .Fall
	void set_land(); // .set_land
	void land(); // .Land
	void pushed(bool right); // .State34, .AttackedRightStart
	void start_push(uint8_t state); // .AttackedLeftStart, .State05
	bool ground_at(uint16_t x_pos); // Func_35a3 at x, at its height
};

} // namespace

void Stove::init()
{
	flags() = (flags() & ~OBJFLAG_INVISIBLE) | OBJFLAG_NO_COLLISION;
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_update(UPDATE);
	set_sides(-9, 10);
	set_bottom(-9);
	set_frameset(ADDR_Frameset_69615);
	var1() = 0;
}

void Stove::update()
{
	switch (state()) {
	case OBJSTATE_FALL: fall(); return;
	case 0: set_fall(); return;
	case OBJSTATE_LAND: land(); return;
	case OBJSTATE_ATTACKED_LEFT: pushed(true); return;
	case OBJSTATE_ATTACKED_LEFT_START: start_push(OBJSTATE_ATTACKED_LEFT); return;
	case OBJSTATE_ATTACKED_RIGHT: pushed(false); return;
	case OBJSTATE_ATTACKED_RIGHT_START: start_push(OBJSTATE_ATTACKED_RIGHT); return;
	case OBJSTATE_VANISH_TOUCH: // .VanishTouch: Wario's set on fire
		if (mem_.transformation()) {
			vanish_for_good();
			return;
		}
		state() = OBJSTATE_3A;
		set_frameset(ADDR_Frameset_69625);
		state_duration() = 44;
		return;
	case OBJSTATE_3A:
		if (count_down())
			set_land();
		return;
	default: set_fall(); return;
	}
}

void Stove::set_fall()
{
	state() = OBJSTATE_FALL;
	var3() = 0;
	set_frameset(ADDR_Frameset_69615);
}

// shaking the ground on landing, unless it's just been placed
void Stove::fall()
{
	apply_y_movement(ADDR_Data_605e0);
	look_at(y(), x());
	if (!landing_floor())
		return;
	stand_on_floor();
	state() = OBJSTATE_LAND;
	if (!var1())
		return;
	play_sfx(SFX_063);
	ground_shake(24);
}

void Stove::set_land()
{
	state() = OBJSTATE_LAND;
	set_frameset(ADDR_Frameset_69615);
}

void Stove::start_push(uint8_t s)
{
	state() = s;
	var2() = 2;
	set_frameset(ADDR_Frameset_69618);
}

// pushed var2 pixels a frame, slowing every 8 frames, until it stops or
// meets a wall
void Stove::pushed(bool right)
{
	if (!(mem_.global_counter() & 0b111)) {
		play_sfx(SFX_078);
		if (!--var2()) {
			set_land();
			return;
		}
	}
	look_at(y() - 4, right ? x() + 10 : x() - 9);
	if (wall()) {
		set_land();
		return;
	}
	right ? move_right_by_var2() : move_left_by_var2();
}

bool Stove::ground_at(uint16_t x_pos)
{
	mem_.pos_x() = x_pos;
	return ground_ahead();
}

// on the floor; with nothing under either side, it'll fall (and shake
// the ground when it lands)
void Stove::land()
{
	look_at(y(), x());
	bool on_floor = floor() == 0x10;
	stand_on_floor();
	if (on_floor)
		return;
	if (ground_at(static_cast<uint16_t>(x() - 7)))
		return;
	if (ground_at(static_cast<uint16_t>(x() + 8)))
		return;
	state() = OBJSTATE_00;
	var1() = 1;
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(StoveFunc), [](GB *gb) { Stove(gb).init(); }},
	{OBJECT_UPDATE(StoveFunc__Update), [](GB *gb) { Stove(gb).update(); }},
};

} // namespace wl3::level

using Stove = wl3::level::Stove;

