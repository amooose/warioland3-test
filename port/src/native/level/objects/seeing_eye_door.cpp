// The seeing eye door (seeing_eye_door.asm): an eye that follows Wario
// along its row, shut (and passable) only while it looks straight ahead;
// it looks around for him when he's out of its sight. Of two players it
// follows the nearest it can see. See object.hpp.
#include "../object.hpp"
#include "../../../coop/coop.hpp"
#include "../../data/level/objects/seeing_eye_door.hpp"

#include <cstdlib>

namespace wl3::level {

namespace {

// where it looks (var1)
constexpr uint8_t FAR_LEFT = 0x5a;
constexpr uint8_t NEAR_LEFT = 0x5b;
constexpr uint8_t AHEAD = 0x5c;
constexpr uint8_t NEAR_RIGHT = 0x2d;
constexpr uint8_t FAR_RIGHT = 0x2e;

class SeeingEyeDoor : public Object {
public:
	explicit SeeingEyeDoor(GB *gb) : Object(gb, BANK_SeeingEyeDoorFunc) {}

	void init(); // SeeingEyeDoorFunc
	void check_distance(); // .CheckWarioDistance
	void wait_for_wario(); // .WaitForWarioInRange
	void look_around(); // .LookAround
	void watching(); // .Default

private:
	bool in_sight(uint8_t transformation, uint8_t wario_y) const;
	bool wario_in_sight();
	bool wario_to_right() const;
	bool is_left_of(int offset) const;
	void set_look_around(); // .set_look_around
	void wait(); // .asm_45545
	void look(uint8_t where, uint16_t frameset, uint16_t sfx);

	std::optional<int> partner_; // how far to the right the other player is, if he's the one it follows
};

} // namespace

void SeeingEyeDoor::init()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(CHECK_DISTANCE);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	var2() = 24;
	move_down_by_var2();
	set_frameset(frames::INIT);
	set_sides(-3, 2);
	set_bottom(23);
}

bool SeeingEyeDoor::wario_to_right() const
{
	return partner_ ? *partner_ > 0 : left_of_wario();
}

// looking far to Wario's side
void SeeingEyeDoor::check_distance()
{
	set_update(WATCHING);
	if (wario_to_right()) {
		var1() = FAR_RIGHT;
		set_frameset(frames::CHECK_DISTANCE);
	} else {
		var1() = FAR_LEFT;
		set_frameset(frames::INIT);
	}
	watching();
}

// visible and in the eye's rows
bool SeeingEyeDoor::in_sight(uint8_t transformation, uint8_t wario_y) const
{
	if (transformation == TRANSFORMATION_INVISIBLE_WARIO)
		return false;
	uint8_t top = static_cast<uint8_t>(screen_y() - 0x19);
	return static_cast<uint8_t>(wario_y - top) < 0x36;
}

// Either player, and which one it follows
bool SeeingEyeDoor::wario_in_sight()
{
	const bool own = in_sight(wario_.transformation(), wario_.screen_y_pos());
	partner_.reset();
	if (const auto other = coop::partner_wario(gb_)) {
		const int right = other->x - x(), down = other->y - y();
		const bool near = std::abs(down) < SCREEN_HEIGHT_PX;
		if (near && in_sight(other->transformation, static_cast<uint8_t>(screen_y() + down))
			&& (!own || std::abs(right) < std::abs(wario_.x() - x())))
			partner_ = right;
	}
	return own || partner_;
}

// (the screen's positions wrap, as in the original; the other player may be
// off this one)
bool SeeingEyeDoor::is_left_of(int offset) const
{
	return partner_ ? offset < *partner_ : static_cast<uint8_t>(screen_x() + offset) < wario_.screen_x_pos();
}

void SeeingEyeDoor::wait_for_wario()
{
	no_actions();
	if (wario_in_sight())
		check_distance();
}

void SeeingEyeDoor::set_look_around()
{
	uint8_t where = var1();
	if (where == FAR_RIGHT || where == FAR_LEFT) {
		wait();
		return;
	}
	set_frameset(wario_to_right() ? frames::SET_LOOK_AROUND_RIGHT : frames::SET_LOOK_AROUND_LEFT);
	state_duration() = 8;
	set_update(LOOK_AROUND);
}

void SeeingEyeDoor::look_around()
{
	if (count_down())
		wait();
}

void SeeingEyeDoor::wait()
{
	set_frameset(frames::WAIT);
	set_update(WAIT_FOR_WARIO);
}

void SeeingEyeDoor::look(uint8_t where, uint16_t frameset, uint16_t sfx)
{
	play_sfx(sfx);
	var1() = where;
	set_frameset(frameset);
}

// following Wario a step at a time; solid unless looking ahead (closed
// to him only while he's right in front)
void SeeingEyeDoor::watching()
{
	if (!wario_in_sight()) {
		set_look_around();
		return;
	}
	if (state()) {
		state() = 0;
		flags() &= ~OBJFLAG_NO_COLLISION;
	}
	switch (var1()) {
	case AHEAD:
		if (is_left_of(0x17))
			look(NEAR_RIGHT, frames::SET_LOOK_AROUND_RIGHT, SFX_07A);
		else if (!is_left_of(-0x18))
			look(NEAR_LEFT, frames::SET_LOOK_AROUND_LEFT, SFX_07A);
		return;
	case NEAR_RIGHT:
		if (is_left_of(0x46))
			look(FAR_RIGHT, frames::CHECK_DISTANCE, SFX_07A);
		else if (!is_left_of(0x17))
			look(AHEAD, frames::WATCHING, SFX_07B);
		return;
	case FAR_RIGHT:
		no_actions();
		if (!is_left_of(0x46))
			look(NEAR_RIGHT, frames::SET_LOOK_AROUND_RIGHT, SFX_07A);
		return;
	case NEAR_LEFT:
		if (is_left_of(-0x18))
			look(AHEAD, frames::WATCHING, SFX_07B);
		else if (!is_left_of(-0x47))
			look(FAR_LEFT, frames::INIT, SFX_07A);
		return;
	case FAR_LEFT:
		no_actions();
		if (is_left_of(-0x47))
			look(NEAR_LEFT, frames::SET_LOOK_AROUND_LEFT, SFX_07A);
		return;
	}
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(SeeingEyeDoorFunc), [](GB *gb) { SeeingEyeDoor(gb).init(); }},
	{OBJECT_UPDATE(SeeingEyeDoorFunc__CheckWarioDistance), [](GB *gb) { SeeingEyeDoor(gb).check_distance(); }},
	{OBJECT_UPDATE(SeeingEyeDoorFunc__WaitForWarioInRange), [](GB *gb) { SeeingEyeDoor(gb).wait_for_wario(); }},
	{OBJECT_UPDATE(SeeingEyeDoorFunc__LookAround), [](GB *gb) { SeeingEyeDoor(gb).look_around(); }},
	{OBJECT_UPDATE(SeeingEyeDoorFunc__Default), [](GB *gb) { SeeingEyeDoor(gb).watching(); }},
};

} // namespace wl3::level

using SeeingEyeDoor = wl3::level::SeeingEyeDoor;

