// The sun and the moon (sun_moon.asm): they follow Wario about, keeping
// 32 pixels off him (faster off screen), turn to face him, and when he's
// close and none of his buttons is pressed for a while, they shoot a
// flame (the sun) or a star (the moon). The two are the same code over
// different framesets. See object.hpp.
#include "../object.hpp"
#include "../../data/level/objects/sun_moon.hpp"

namespace wl3::level {

namespace {

struct Kind {
	uint16_t routine; // SunFunc, MoonFunc
	uint16_t right, left; // facing
	uint16_t attack_right, attack_left;
	uint16_t turn_right, turn_left;
	uint8_t turn_time;
	uint16_t sfx;
	uint16_t shot_right, shot_left;
	uint16_t shot_routine; // SunFlameFunc, MoonStarFunc
	uint16_t shot_gone;
};

constexpr Kind SUN_KIND = {
	ADDR_SunFunc, ADDR_Frameset_68f6b, ADDR_Frameset_68f74, ADDR_Frameset_68f8f, ADDR_Frameset_68f9e,
	ADDR_Frameset_68fc0, ADDR_Frameset_68fb7, 35, SFX_068,
	ADDR_ObjParams_SunFlameRight, ADDR_ObjParams_SunFlameLeft, ADDR_SunFlameFunc, ADDR_Frameset_68fc9,
};
constexpr Kind MOON_KIND = {
	ADDR_MoonFunc, ADDR_Frameset_68fd0, ADDR_Frameset_68fd9, ADDR_Frameset_68ff4, ADDR_Frameset_69003,
	ADDR_Frameset_69036, ADDR_Frameset_6902b, 40, SFX_06E,
	ADDR_ObjParams_MoonStarRight, ADDR_ObjParams_MoonStarLeft, ADDR_MoonStarFunc, ADDR_Frameset_69024,
};

constexpr uint16_t CHECK_DIRECTION = 0x24; // .CheckDirection
constexpr uint16_t UPDATE = 0x58; // .Func_472a6, .Func_475c7
constexpr uint16_t SHOT_UPDATE = 0x20; // .Update

// var1: what it's doing
enum : uint8_t {
	FOLLOWING = 0, // .Func_4731e
	TURN_RIGHT = 1, // .Func_47378
	TURN_LEFT = 2, // .Func_4739c
	TURNING_RIGHT = 3, // .Func_47388
	TURNING_LEFT = 4, // .Func_473ac
	SHOOTING = 5, // .Func_472bb
};

class SunMoon : public Object {
public:
	SunMoon(GB *gb, const Kind &kind) : Object(gb), k_(kind) {}

	void init(); // SunFunc
	void check_direction(); // .CheckDirection
	void update(); // .Func_472a6
	void run(uint8_t action);
	void follow(); // SunMoon_GeneralMovement
	void follow_x(); // SunMoon_XMovement
	void move_x(bool right); // SunMoon_MoveRight, SunMoon_MoveLeft
	void move_down_(); // SunMoon_MoveDown
	void move_up_(); // SunMoon_MoveUp
	void shot(uint16_t movement); // SunFlameFunc, MoonStarFunc
	void shot_gone(); // .Update

private:
	uint16_t wario_x() const { return wario_.x(); }
	void hpos(int dy, int dx);
	void set_following(uint16_t frameset);
	void following();
	void shooting();
	void turn(uint16_t frameset, uint8_t next);
	void turning(uint16_t frameset);

	const Kind &k_;
};

} // namespace

void SunMoon::init()
{
	set_frameset(k_.right);
	set_update(static_cast<uint16_t>(k_.routine + CHECK_DIRECTION));
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	set_sides(-8, 7);
	set_bottom(-4);
	flags() |= OBJFLAG_NO_COLLISION;
}

void SunMoon::check_direction()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(static_cast<uint16_t>(k_.routine + UPDATE));
	bool right = left_of_wario();
	face(right ? RIGHT : LEFT);
	set_frameset(right ? k_.right : k_.left);
	state_duration() = 50;
	var1() = FOLLOWING;
	var2() = 1;
}

void SunMoon::update()
{
	no_actions();
	uint8_t action = var1();
	if (action > SHOOTING) {
		impossible(gb_);
		return;
	}
	run(action);
}

void SunMoon::run(uint8_t action)
{
	switch (action) {
	case FOLLOWING: following(); return;
	case TURN_RIGHT: turn(k_.turn_right, TURNING_RIGHT); return;
	case TURN_LEFT: turn(k_.turn_left, TURNING_LEFT); return;
	case TURNING_RIGHT: turning(k_.right); return;
	case TURNING_LEFT: turning(k_.left); return;
	case SHOOTING: shooting(); return;
	}
}

void SunMoon::hpos(int dy, int dx)
{
	look_at(y() + dy, x() + dx);
}

void SunMoon::set_following(uint16_t frameset)
{
	set_frameset(frameset);
	state_duration() = 50;
	var1() = FOLLOWING;
}

// shoots when Wario's near, after 50 frames of no buttons
void SunMoon::following()
{
	follow();
	if (input_.pressed() & (0xff ^ (PAD_SELECT | PAD_START)))
		state_duration() = 50;
	if (state_duration()) {
		--state_duration();
		return;
	}
	if (!(flags() & OBJFLAG_ON_SCREEN))
		return;
	uint8_t dx = dx_from_wario();
	if (dx >= 64 && dx < static_cast<uint8_t>(-64))
		return;
	uint8_t below = static_cast<uint8_t>(static_cast<uint8_t>(wario_.screen_y_pos() + 0x2a) - static_cast<uint8_t>(screen_y() + 0x2a));
	if (below >= 43)
		return;
	state_duration() = 82;
	var1() = SHOOTING;
	var3() = 0;
	set_frameset(facing_right() ? k_.attack_right : k_.attack_left);
}

void SunMoon::turn(uint16_t frameset, uint8_t next)
{
	follow();
	set_frameset(frameset);
	state_duration() = k_.turn_time;
	var1() = next;
}

void SunMoon::turning(uint16_t frameset)
{
	follow();
	if (count_down())
		set_following(frameset);
}

// keeps level with Wario (bobbing, unless on the floor), shooting at
// 52 frames left
void SunMoon::shooting()
{
	follow_x();
	hpos(0, 0);
	wario_.touched_floor() = 0;
	if (!landing_floor() || wario_.touched_floor()) {
		apply_y_movement(moves::SHOOTING);
	}
	if (count_down()) {
		set_following(facing_right() ? k_.right : k_.left);
		return;
	}
	if (state_duration() != 52)
		return;
	play_sfx(k_.sfx);
	create_object_at_offset(facing_right() ? k_.shot_right : k_.shot_left);
}

// 32 pixels off Wario (var2 pixels a frame: 2 off screen), turning to
// him; and towards his height
void SunMoon::follow()
{
	if (!(flags() & OBJFLAG_ON_SCREEN))
		var2() = 2;
	uint16_t wario = wario_x(), obj = x();
	if (wario >= obj) {
		if (wario < static_cast<uint16_t>(obj + 32))
			var2() = 1;
		else
			move_x(true);
		if (!facing_right()) {
			face(RIGHT);
			var1() = TURN_RIGHT;
		}
	} else {
		if (wario >= static_cast<uint16_t>(obj - 32))
			var2() = 1;
		else
			move_x(false);
		if (facing_right()) {
			face(LEFT);
			var1() = TURN_LEFT;
		}
	}
	uint16_t level = static_cast<uint16_t>(y() + 0x2a);
	uint16_t wario_y = wario_.y();
	if (wario_y < level)
		move_up_();
	else if (wario_y > level)
		move_down_();
}

void SunMoon::follow_x()
{
	var2() = (flags() & OBJFLAG_ON_SCREEN) ? 1 : 2;
	uint16_t wario = wario_x(), obj = x();
	if (wario >= obj) {
		if (wario >= static_cast<uint16_t>(obj + 32))
			move_x(true);
	} else if (wario < static_cast<uint16_t>(obj - 32)) {
		move_x(false);
	}
}

// unless a wall's in the way, 12 pixels ahead (at two heights)
void SunMoon::move_x(bool right)
{
	hpos(-6, right ? 12 : -12);
	if (solid())
		return;
	uint16_t y_pos = static_cast<uint16_t>(y() - 20);
	blocks_state_.pos_y() = y_pos;
	if (solid())
		return;
	right ? move_right_by_var2() : move_left_by_var2();
}

void SunMoon::move_down_()
{
	hpos(0, 0);
	wario_.touched_floor() = 0;
	if (landing_floor() && !wario_.touched_floor())
		return;
	move_down_by_var2();
}

void SunMoon::move_up_()
{
	hpos(-24, 0);
	if (ceiling())
		return;
	move_up_by_var2();
}

// flies along movement until it hits something
void SunMoon::shot(uint16_t movement)
{
	apply_x_movement(movement);
	flags() |= OBJFLAG_NO_COLLISION;
	if (!state())
		return;
	set_update(static_cast<uint16_t>(k_.shot_routine + SHOT_UPDATE));
	set_frameset(k_.shot_gone);
	state_duration() = 14;
}

void SunMoon::shot_gone()
{
	no_actions();
	if (count_down())
		flags() = 0;
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(SunFunc), [](GB *gb) { SunMoon(gb, SUN_KIND).init(); }},
	{OBJECT_UPDATE(SunFunc__CheckDirection), [](GB *gb) { SunMoon(gb, SUN_KIND).check_direction(); }},
	{OBJECT_UPDATE(SunFunc__Func_472a6), [](GB *gb) { SunMoon(gb, SUN_KIND).update(); }},
	{OBJECT_UPDATE(MoonFunc), [](GB *gb) { SunMoon(gb, MOON_KIND).init(); }},
	{OBJECT_UPDATE(MoonFunc__CheckDirection), [](GB *gb) { SunMoon(gb, MOON_KIND).check_direction(); }},
	{OBJECT_UPDATE(MoonFunc__Func_475c7), [](GB *gb) { SunMoon(gb, MOON_KIND).update(); }},
	{OBJECT_UPDATE(SunFlameFunc_Left), [](GB *gb) { SunMoon(gb, SUN_KIND).shot(ADDR_Data_606e0); }},
	{OBJECT_UPDATE(SunFlameFunc_Right), [](GB *gb) { SunMoon(gb, SUN_KIND).shot(ADDR_Data_606f0); }},
	{OBJECT_UPDATE(SunFlameFunc__Update), [](GB *gb) { SunMoon(gb, SUN_KIND).shot_gone(); }},
	{OBJECT_UPDATE(MoonStarFunc_Left), [](GB *gb) { SunMoon(gb, MOON_KIND).shot(ADDR_Data_606e0); }},
	{OBJECT_UPDATE(MoonStarFunc_Right), [](GB *gb) { SunMoon(gb, MOON_KIND).shot(ADDR_Data_606f0); }},
	{OBJECT_UPDATE(MoonStarFunc__Update), [](GB *gb) { SunMoon(gb, MOON_KIND).shot_gone(); }},
};

} // namespace wl3::level
