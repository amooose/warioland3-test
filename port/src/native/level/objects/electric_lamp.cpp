// The electric lamps (electric_lamp.asm): every 256 frames one charges up
// and drops a spark, which runs along the floor towards Wario. See
// object.hpp.
#include "../object.hpp"
#include "../../data/level/objects/electric_lamp.hpp"

namespace wl3::level {

namespace {

class ElectricLamp : public Object {
public:
	explicit ElectricLamp(GB *gb) : Object(gb, BANK_ElectricLampFunc) {}

	void init(); // ElectricLampFunc
	void discharged(); // .Discharged
	void charging(); // .Charging
	void spark(); // ElectricLampSparkFunc: falling
	void spark_run(bool right); // .GoLeft, .GoRight

private:
	void pos_to_hram();
};

} // namespace

void ElectricLamp::init()
{
	flags() = (flags() & ~OBJFLAG_INVISIBLE) | OBJFLAG_NO_COLLISION;
	set_update(DISCHARGED);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_frameset(frames::INIT);
}

void ElectricLamp::discharged()
{
	no_actions();
	if (game_.global_counter())
		return;
	set_frameset(frames::DISCHARGED);
	state_duration() = 30;
	set_update(CHARGING);
}

void ElectricLamp::charging()
{
	no_actions();
	if (!(state_duration() & 0b11))
		play_sfx(SFX_06A);
	if (!count_down())
		return;
	set_frameset(frames::INIT);
	set_update(DISCHARGED);
	play_sfx(SFX_06B);
	create_object_here(rom::OBJ_PARAMS_ELECTRIC_LAMP_SPARK);
}

void ElectricLamp::pos_to_hram()
{
	look_at(y(), x());
}

// down to the floor, then towards Wario
void ElectricLamp::spark()
{
	flags() |= OBJFLAG_NO_COLLISION;
	apply_y_movement(moves::SPARK);
	pos_to_hram();
	if (!landing_floor())
		return;
	stand_on_floor();
	set_top(-6);
	set_bottom(5);
	set_frameset(frames::SPARK);
	set_update(left_of_wario() ? GO_RIGHT : GO_LEFT);
	play_sfx(SFX_06C);
}

// 2 pixels a frame, gone when hit, off the floor's edge or at a wall
void ElectricLamp::spark_run(bool right)
{
	x() = static_cast<uint16_t>(x() + (right ? 2 : -2));
	if (!state()) {
		pos_to_hram();
		if (floor()) {
			uint16_t y_pos = static_cast<uint16_t>(y() - 4);
			blocks_state_.pos_y() = y_pos;
			if (!solid())
				return;
		}
	}
	flags() = 0;
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(ElectricLampFunc), [](GB *gb) { ElectricLamp(gb).init(); }},
	{OBJECT_UPDATE(ElectricLampFunc__Discharged), [](GB *gb) { ElectricLamp(gb).discharged(); }},
	{OBJECT_UPDATE(ElectricLampFunc__Charging), [](GB *gb) { ElectricLamp(gb).charging(); }},
	{OBJECT_UPDATE(ElectricLampSparkFunc), [](GB *gb) { ElectricLamp(gb).spark(); }},
	{OBJECT_UPDATE(ElectricLampSparkFunc__GoLeft), [](GB *gb) { ElectricLamp(gb).spark_run(false); }},
	{OBJECT_UPDATE(ElectricLampSparkFunc__GoRight), [](GB *gb) { ElectricLamp(gb).spark_run(true); }},
};

} // namespace wl3::level

using ElectricLamp = wl3::level::ElectricLamp;

