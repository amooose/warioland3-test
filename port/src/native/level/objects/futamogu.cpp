// Futamogu (futamogu.asm): a mole that climbs back to where it started
// (carrying Wario up if he's on it), shakes when hit or the ground
// shakes, and is knocked down by a ground pound (or out, with the super
// jump slam overalls). See object.hpp.
#include "../object.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t UPDATE = ADDR_FutamoguFunc__Update;

class Futamogu : public Object {
public:
	explicit Futamogu(GB *gb) : Object(gb, BANK_FutamoguFunc) {}

	void init(); // FutamoguFunc
	void update(); // .Update

private:
	bool at_start();
	void idle(); // .Idle
	void climb(); // .Climb
	void angry(); // .Angry
	void set_idle(); // .set_idle
	void set_shake(); // .set_shake
	void pounded(); // .asm_407bf
	void fall(); // .Fall
	void knocked_out(); // .vanish
};

} // namespace

void Futamogu::init()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(UPDATE);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_frameset(ADDR_Frameset_68319);
	var1() = mem_.cur_obj_y().lo(); // its start
	var2() = mem_.cur_obj_y().hi();
	set_sides(-21, 5);
	set_bottom(4);
}

void Futamogu::update()
{
	uint8_t s = state();
	if (!s)
		idle();
	else if (s == OBJSTATE_SPECIAL_3)
		climb();
	else if (s == OBJSTATE_SPECIAL_2)
		angry();
	else if (s == OBJSTATE_ATTACKED_LEFT) { // .Shake
		if (count_down())
			set_idle();
	} else if (s == OBJSTATE_VANISH_TOUCH)
		pounded();
	else if (s == OBJSTATE_3A)
		fall();
	else if ((s & 0xfe) == OBJSTATE_ATTACKED_LEFT_START) { // .Attacked
		state() = OBJSTATE_ATTACKED_LEFT;
		set_frameset(ADDR_Frameset_68351);
		state_duration() = 16;
	} else
		set_idle();
}

bool Futamogu::at_start()
{
	return mem_.cur_obj_y().lo() == var1() && mem_.cur_obj_y().hi() == var2();
}

void Futamogu::set_shake()
{
	state() = OBJSTATE_ATTACKED_LEFT;
	set_frameset(ADDR_Frameset_68348);
	state_duration() = 32;
}

void Futamogu::set_idle()
{
	set_frameset(ADDR_Frameset_68319);
	flags() &= ~OBJFLAG_NO_COLLISION;
	state() = 0;
}

// at its start, annoyed when stood on; else climbs back
void Futamogu::idle()
{
	if (mem_.ground_shake_counter() >= 0x10) {
		set_shake();
		return;
	}
	if (!at_start()) {
		state() = OBJSTATE_SPECIAL_3;
		face(LEFT);
		set_frameset(ADDR_Frameset_68336);
		return;
	}
	if (!(flags() & OBJFLAG_STEPPED))
		return;
	state() = OBJSTATE_SPECIAL_2;
	set_frameset(ADDR_Frameset_68343);
}

// a pixel a frame (half that, with Wario on it)
void Futamogu::climb()
{
	if (mem_.ground_shake_counter() >= 0x10) {
		set_shake();
		return;
	}
	if (at_start()) {
		set_idle();
		return;
	}
	if (flags() & OBJFLAG_STEPPED) {
		flags() &= ~OBJFLAG_STEPPED;
		if (!(mem_.global_counter() & 1))
			return;
		move_wario_up(1);
		home::handle_upwards_floor_transition(gb_);
		move_up();
		return;
	}
	if (frame_duration()) // the animation at double speed
		--frame_duration();
	move_up();
}

void Futamogu::angry()
{
	if (flags() & OBJFLAG_STEPPED)
		flags() &= ~OBJFLAG_STEPPED;
	else
		set_idle();
}

void Futamogu::pounded()
{
	if (facing_right()) { // already as low as it goes
		knocked_out();
		return;
	}
	state() = OBJSTATE_3A;
	var3() = 0;
	set_frameset(ADDR_Frameset_68348);
	state_duration() = 48;
}

// pushed down until it lands (as low as it goes from then on)
void Futamogu::fall()
{
	if (count_down()) {
		set_idle();
		return;
	}
	if (facing_right())
		return;
	bool super_jump_slam = mem_.effective_power_up() >= SUPER_JUMP_SLAM_OVERALLS;
	apply_y_movement(super_jump_slam ? ADDR_Data_60490 : ADDR_Data_603f0);
	look_at(y(), x());
	if (!landing_floor())
		return;
	if (super_jump_slam) {
		knocked_out();
		return;
	}
	stand_on_floor();
	face(RIGHT);
}

void Futamogu::knocked_out()
{
	var2() = 8;
	move_left_by_var2();
	vanish_for_now();
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(FutamoguFunc), [](GB *gb) { Futamogu(gb).init(); }},
	{OBJECT_UPDATE(FutamoguFunc__Update), [](GB *gb) { Futamogu(gb).update(); }},
};

} // namespace wl3::level

using Futamogu = wl3::level::Futamogu;

