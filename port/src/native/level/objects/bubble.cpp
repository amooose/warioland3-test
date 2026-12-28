// The bubbles (bubble.asm): a hole releases one now and then (while few
// are about), which rises swaying from side to side until it leaves the
// water or bumps the ceiling, and bursts. See object.hpp.
#include "../object.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t HOLE_UPDATE = ADDR_BubbleHoleFunc__Update;
constexpr uint16_t RISING = ADDR_BubbleFunc__Update;
constexpr uint16_t BURST = ADDR_BubbleFunc__Burst;

// the sway's speeds, one a frame until a $80 ends the list, read from
// wherever's mapped at $4020 + var2 (left) or $4050 + var2 (right)
constexpr uint16_t SWAY_LEFT = 0x4000;
constexpr uint8_t SWAY_LEFT_START = 0x20;
constexpr uint8_t SWAY_RIGHT_START = 0x50;

class Bubble : public Object {
public:
	explicit Bubble(GB *gb) : Object(gb, BANK_BubbleHoleFunc) {}

	void hole(); // BubbleHoleFunc
	void hole_update(); // .Update
	void bubble(); // BubbleFunc
	void rising(); // .Update
	void burst(); // .Burst
	void rise(); // .Func_47c88

private:
	void spawn(); // .asm_47c08
	void set_burst(); // .set_burst
	bool in_water_at(uint8_t dy);
	void sway(); // .asm_47ce0
	bool blocked(bool right); // a wall ahead
	void turn(bool right);
};

} // namespace

void Bubble::hole()
{
	set_update(HOLE_UPDATE);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	flags() |= OBJFLAG_NO_COLLISION;
	spawn();
}

void Bubble::hole_update()
{
	no_actions();
	frame_duration() = 2;
	if (count_down())
		spawn();
}

// every 208 frames, unless there's already 2 objects about (1, with
// Wario in a bubble); else tries again next frame
void Bubble::spawn()
{
	uint8_t limit = mem_.transformation() == TRANSFORMATION_BUBBLE ? 1 : 2;
	if (active_transient_objects() >= limit) {
		state_duration() = 1;
		return;
	}
	state_duration() = 208;
	play_sfx(SFX_069);
	create_object_here(ADDR_ObjParams_Bubble);
}

void Bubble::bubble()
{
	no_actions();
	flags() |= OBJFLAG_NO_COLLISION;
	if (!count_down()) {
		rise();
		return;
	}
	set_frameset(ADDR_Frameset_690f4);
	set_update(RISING);
}

// popped when touched
void Bubble::rising()
{
	if (state())
		flags() = 0;
	else
		rise();
}

void Bubble::set_burst()
{
	set_frameset(ADDR_Frameset_6910c);
	state_duration() = 16;
	set_update(BURST);
	play_sfx(SFX_072);
}

void Bubble::burst()
{
	no_actions();
	if (count_down())
		flags() = 0;
}

bool Bubble::in_water_at(uint8_t dy)
{
	look_at(y() - dy, x());
	return ceiling();
}

// up a pixel (on screen, every other frame; the others sway)
void Bubble::rise()
{
	if ((flags() & OBJFLAG_ON_SCREEN) && (mem_.global_counter() & 1)) {
		sway();
		return;
	}
	y() = static_cast<uint16_t>(y() - 1);
	if (in_water_at(0x18)) { // the ceiling
		set_burst();
		return;
	}
	mem_.is_in_water_or_sand_backup() = mem_.is_in_water_or_sand();
	in_water_at(0x0c);
	if (mem_.is_in_water_or_sand() || mem_.is_in_water_or_sand_backup())
		return; // still underwater
	set_burst();
}

void Bubble::turn(bool right)
{
	face(right ? RIGHT : LEFT);
	var1() = 48;
	var2() = 0;
}

bool Bubble::blocked(bool right)
{
	look_at(y() - 0x18, right ? x() + 0x0b : x() - 0x0c);
	if (wall())
		return true;
	mem_.pos_y() = static_cast<uint16_t>(y() - 7);
	return wall();
}

// 48 frames each way, easing along the speed list; turns at walls
void Bubble::sway()
{
	if (!--var1()) {
		turn_round();
		var1() = 48;
		var2() = 0;
		return;
	}
	bool right = facing_right();
	if (blocked(right)) {
		turn(!right);
		return;
	}
	uint8_t start = right ? SWAY_RIGHT_START : SWAY_LEFT_START;
	uint8_t c = static_cast<uint8_t>(var2() + start);
	uint8_t speed = mem_[static_cast<uint16_t>(SWAY_LEFT | c)];
	if (speed == 0x80)
		speed = mem_[static_cast<uint16_t>(SWAY_LEFT | static_cast<uint8_t>(c - 1))];
	else
		++var2();
	if (!speed)
		return;
	unsigned sum = mem_.cur_obj_x().lo() + speed;
	mem_.cur_obj_x().lo() = static_cast<uint8_t>(sum);
	if (right) {
		if (sum > 0xff)
			++mem_.cur_obj_x().hi();
	} else if (sum <= 0xff) {
		--mem_.cur_obj_x().hi();
	}
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(BubbleHoleFunc), [](GB *gb) { Bubble(gb).hole(); }},
	{OBJECT_UPDATE(BubbleHoleFunc__Update), [](GB *gb) { Bubble(gb).hole_update(); }},
	{OBJECT_UPDATE(BubbleFunc), [](GB *gb) { Bubble(gb).bubble(); }},
	{OBJECT_UPDATE(BubbleFunc__Update), [](GB *gb) { Bubble(gb).rising(); }},
	{OBJECT_UPDATE(BubbleFunc__Burst), [](GB *gb) { Bubble(gb).burst(); }},
};

} // namespace wl3::level

using Bubble = wl3::level::Bubble;

PORT_LOCAL_EX(BubbleFunc, Func_47c88, 0, ALL_REGISTERS) { Bubble(gb).rise(); }
