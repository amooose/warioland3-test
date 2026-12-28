// The water drops (water_drop.asm): each falls from where it started
// until it lands (or meets water), splashes, and rises back unseen to
// fall again. See object.hpp.
#include "../object.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t UPDATE = ADDR_WaterDropFunc__Func_49d83;

constexpr uint8_t FALLING = 0x00;
constexpr uint8_t SPLASHING = 0x5a;
constexpr uint8_t RISING = 0x5b;

class WaterDrop : public Object {
public:
	explicit WaterDrop(GB *gb) : Object(gb, BANK_WaterDropFunc) {}

	void init(); // WaterDropFunc
	void update(); // .Func_49d83

private:
	void reset(); // .asm_49ddd: a new drop, its start in var1 and var2
	void fall(); // .asm_49df7
	void splash(); // .asm_49d92
	void splashing(); // .asm_49da6
	void rising(); // .asm_49dbd
};

} // namespace

void WaterDrop::init()
{
	set_update(UPDATE);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_sides(-6, 4);
	set_bottom(-1);
	flags() |= OBJFLAG_NO_COLLISION;
	reset();
}

void WaterDrop::reset()
{
	set_frameset(ADDR_Frameset_69761);
	state_duration() = 65;
	var1() = mem_.cur_obj_y().lo();
	var2() = mem_.cur_obj_y().hi();
	var3() = 0;
	state() = FALLING;
	flags() &= ~OBJFLAG_INVISIBLE;
}

void WaterDrop::update()
{
	switch (state()) {
	case FALLING: fall(); return;
	case SPLASHING: splashing(); return;
	case RISING: rising(); return;
	default: splash(); return; // hit by something
	}
}

// forming for a while, then down until it lands
void WaterDrop::fall()
{
	if (state_duration()) {
		if (count_down())
			set_frameset(ADDR_Frameset_69772);
		return;
	}
	look_at(y(), x());
	if (!landing_floor() && !mem_.is_in_water_or_sand()) {
		apply_y_movement(ADDR_FallingYVel_Light);
		return;
	}
	stand_on_floor();
	splash();
}

void WaterDrop::splash()
{
	state() = SPLASHING;
	set_frameset(ADDR_Frameset_69775);
	state_duration() = 24;
	play_sfx(SFX_0A1);
	splashing();
}

void WaterDrop::splashing()
{
	no_actions();
	if (!count_down())
		return;
	flags() |= OBJFLAG_INVISIBLE;
	state() = RISING;
	state_duration() = 60;
	rising();
}

// back up to its start (and a wait there)
void WaterDrop::rising()
{
	no_actions();
	uint8_t wait = state_duration();
	if (wait)
		--state_duration();
	if (mem_.cur_obj_y().lo() != var1() || mem_.cur_obj_y().hi() != var2()) {
		move_up();
		return;
	}
	if (!wait)
		reset();
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(WaterDropFunc), [](GB *gb) { WaterDrop(gb).init(); }},
	{OBJECT_UPDATE(WaterDropFunc__Func_49d83), [](GB *gb) { WaterDrop(gb).update(); }},
};

} // namespace wl3::level

using WaterDrop = wl3::level::WaterDrop;

