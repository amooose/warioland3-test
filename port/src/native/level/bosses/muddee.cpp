// Muddee (muddee.asm), the boss hiding under the turtle in the muddy pool:
// once Wario rides the turtle out and it dives, Muddee jumps out throwing
// stingers, then swims after him round the pool (a move table, by var1)
// until hit enough; then the turtle resurfaces. And the turtles: platforms
// that swim right, carrying Wario. See object.hpp.
#include "../object.hpp"
#include "../../../coop/coop.hpp"
#include "../../data/level/bosses/muddee.hpp"

#include <cstdlib>

namespace wl3::level {

namespace {

class Muddee : public Object {
public:
	explicit Muddee(GB *gb) : Object(gb, BANK_MuddeeFunc) {}

	void start(); // MuddeeFunc
	void hidden(); // .Func_5564e
	void surfacing(); // .Func_55676
	void lurking(); // .Func_55696
	void leaping(); // .Func_556f0
	void fighting(); // .Func_55711
	void swim_up(); // .Func_55861
	void swim_down(); // .Func_558d0
	void swim_side(bool right); // .Func_55942 / .Func_5599c
	void stop(); // .Func_559f6
	void sink(); // .Func_55a0b
	void follow(); // .Func_55a2b
	void charge_start(); // .Func_55a82
	void charging(); // .Func_55ad9
	void defeated(); // .Func_55ba7
	void sfx_0c1(); // .Func_55bd8
	void swim_sfx(); // .Func_55be7
	void set_frameset_raw(uint16_t frameset, uint8_t offset, uint8_t duration); // .Func_55c11: and the state duration
	bool level_with_wario() const; // .Func_55c2b: z
	void flicker(); // .Func_55c3a

private:
	void hit(); // .asm_557b1, muddee_hit_state 2
	bool waited(uint16_t frameset);
	void pos_to_h(int dy, int dx);
	bool swimming_slowly();
	void swim(Side side);
	void swim_vertically(bool up);
	bool wario_left() const;
	bool in_range(uint16_t x, uint8_t on_screen_y) const;
	void next(uint8_t move, uint16_t frameset, uint8_t offset);
	void spawn_stingers();
	void charge(); // .asm_55aa3
};

class Turtle : public Object {
public:
	explicit Turtle(GB *gb) : Object(gb, BANK_MuddeeFunc) {}

	void start1(); // Turtle1Func
	void start2(); // Turtle2Func
	void wait_stepped(uint16_t then); // .Func_55c7d / TurtleCommonFunc
	void swimming1(); // .Func_55c91
	void stopped1(); // .Func_55cdd
	void diving(); // .Func_55cf9
	void under(); // .Func_55d18
	void resurfacing(); // .Func_55d4c
	void swimming(); // .Func_55d90
	void stopped() { one_way_platform(); } // .Func_55de0
	void paddle_sfx(); // Func_55e33

private:
	void init_box();
	void carry_wario();
};

} // namespace

void Muddee::start()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(HIDDEN);
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	substate() = (substate() & OBJSUBFLAGS_MASK) | 0x05;
	set_sides(-8, 7);
	set_bottom(7);
	set_frameset(frames::START);
	state_duration() = 60;
	var2() = 112;
	move_right_by_var2();
	var2() = 4;
	move_up_by_var2();
}

// waits for the turtle to dive
void Muddee::hidden()
{
	no_actions();
	flicker();
	if (bosses_.muddee_ambush_state() != 1)
		return;
	room_.is_boss_battle() = TRUE;
	set_update(SURFACING);
	copy_and_apply_ob_pals(pals::HIDDEN, screen_.ob_pals(6), 1, 6);
}

void Muddee::surfacing()
{
	no_actions();
	flicker();
	if (!count_down())
		return;
	set_update(LURKING);
	set_frameset(frames::SURFACING);
	var3() = 0;
}

bool Muddee::in_range(uint16_t x, uint8_t on_screen_y) const
{
	if (x >> 8 >= 0x09 && (x & 0xff) >= 0x40)
		return false;
	const uint8_t dy = static_cast<uint8_t>(screen_y() - on_screen_y);
	return dy >= 0x48 && dy < 0x96;
}

// leaps out once Wario's in range (either, of two players)
void Muddee::lurking()
{
	no_actions();
	flicker();
	const auto other = coop::partner_wario(gb_);
	if (!in_range(wario_.x(), wario_.screen_y_pos())
		&& !(other && std::abs(other->y - y()) < SCREEN_HEIGHT_PX && in_range(other->x, static_cast<uint8_t>(screen_y() + other->y - y()))))
		return;
	set_update(LEAPING);
	set_frameset(frames::LURKING);
	var3() = 0;
	flags() &= ~OBJFLAG_INVISIBLE;
	bosses_.boss_state() = BOSS_REGULAR;
	home::update_level_music(gb_);
	bosses_.muddee_hit_state() = 0;
	spawn_stingers();
}

void Muddee::leaping()
{
	no_actions();
	if (var3() != 14) {
		apply_y_movement(moves::LEAPING);
		return;
	}
	set_update(FIGHTING);
	var1() = 1;
}

// the interaction by frame, then the current move, or being hit
void Muddee::fighting()
{
	no_actions();
	uint8_t f = frame();
	if (f < 0x10) {
		uint8_t type;
		if (f >= 0x0c) {
			type = 0x0b;
		} else if (f >= 0x09) {
			substate() &= ~(1 << 7);
			type = 0x46;
		} else if (f >= 0x06) {
			type = 0x47;
		} else if (f >= 0x03) {
			substate() |= 1 << 7;
			type = 0x46;
		} else {
			type = 0x48;
		}
		set_interaction(type);
	}
	uint8_t hit_state = bosses_.muddee_hit_state();
	if (!hit_state) {
		switch (var1()) {
		case 0: swim_up(); return;
		case 1: swim_down(); return;
		case 2: swim_side(false); return;
		case 3: swim_side(true); return;
		case 4: stop(); return;
		case 5: sink(); return;
		case 6: follow(); return;
		case 7: charge_start(); return;
		case 8: charging(); return;
		default: impossible(gb_); return;
		}
	}
	if (hit_state == 0x02) {
		hit();
		return;
	}
	play_sfx(SFX_VANISH);
	bosses_.muddee_hit_state() = 0x02;
	uint8_t type = interaction();
	if (type == 0x48)
		set_frameset(frames::FIGHTING);
	else if (type == 0x47)
		set_frameset(frames::FIGHTING_2);
	else
		set_frameset(facing_right() ? frames::FIGHTING_RIGHT : frames::FIGHTING_LEFT);
	state_duration() = 60;
	var3() = 0;
	decrement_boss_hits();
}

// hit: sinks to the water (the turtle resurfacing when it's the last hit)
void Muddee::hit()
{
	if (state_duration()) {
		if (state_duration() == 40)
			play_sfx(SFX_0C0);
		if (!count_down())
			return;
		if ((substate() & 0x0f) != 0x02)
			return;
		set_frameset(frames::HIT);
		state_duration() = 40;
		var1() = 20;
		set_update(DEFEATED);
		substate() &= 0x80;
		if (left_of_wario())
			substate() &= ~(1 << 7);
		else
			substate() |= 1 << 7;
		var3() = 0;
		flags() |= OBJFLAG_PRIORITY;
		set_block_object(0x07);
		stop_music2(gb_);
		bosses_.muddee_ambush_state() = 2;
		return;
	}
	look_at(y(), x());
	landing_floor();
	if (!wario_.is_in_water_or_sand()) {
		apply_y_movement(moves::HIT);
		return;
	}
	bosses_.muddee_hit_state() = 0;
	set_frameset(frames::HIT_2);
	state_duration() = 44;
	var1() = 4;
	play_sfx(SFX_083);
}

// the state duration's countdown before a move, the frameset set as it ends;
// true when it's run out
bool Muddee::waited(uint16_t frameset)
{
	if (!state_duration())
		return true;
	if (count_down())
		set_frameset(frameset);
	return false;
}

void Muddee::pos_to_h(int dy, int dx)
{
	look_at(y() + dy, x() + dx);
}

// slow in the first round (substate 5)
bool Muddee::swimming_slowly() { return (substate() & 0x0f) == 0x05; }

void Muddee::swim(Side side)
{
	swim_sfx();
	swimming_slowly() ? move_slowly(side) : move(side);
}

void Muddee::swim_vertically(bool up)
{
	swim_sfx();
	if (up)
		swimming_slowly() ? move_up_slowly() : move_up();
	else
		swimming_slowly() ? move_down_slowly() : move_down();
}

bool Muddee::wario_left() const
{
	uint8_t hi = object_.x().hi();
	uint8_t w_hi = wario_.x().hi();
	if (w_hi != hi)
		return w_hi < hi;
	return wario_.x().lo() < static_cast<uint8_t>(object_.x().lo());
}

void Muddee::next(uint8_t move, uint16_t frameset, uint8_t offset)
{
	var1() = move;
	set_frameset_raw(frameset, offset, 0x7d);
}

void Muddee::spawn_stingers()
{
	play_sfx(SFX_0B2);
	create_object_here(rom::OBJ_PARAMS_MUDDEE_STINGER1);
	create_object_here(rom::OBJ_PARAMS_MUDDEE_STINGER2);
}

// up to Wario's height
void Muddee::swim_up()
{
	if (!waited(frames::SWIM_UP))
		return;
	pos_to_h(-0x1c, 0);
	if (!ceiling() && !level_with_wario()) {
		swim_vertically(true);
		return;
	}
	if (wario_left())
		next(0x02, frames::SWIM_UP_2, 0x0e);
	else
		next(0x03, frames::SWIM_UP_3, 0x0e);
}

// down to Wario's height
void Muddee::swim_down()
{
	if (!waited(frames::LURKING))
		return;
	pos_to_h(0x30, 0);
	landing_floor();
	if (!wario_.is_in_water_or_sand() && !level_with_wario()) {
		swim_vertically(false);
		return;
	}
	if (wario_left())
		next(0x02, frames::SWIM_UP_3, 0x02);
	else
		next(0x03, frames::SWIM_UP_2, 0x02);
}

// to a wall, then up or down
void Muddee::swim_side(bool right)
{
	if (!waited(right ? frames::SWIM_SIDE_LEFT : frames::SWIM_SIDE_RIGHT))
		return;
	pos_to_h(0, right ? 0x18 : -0x18);
	if (!solid()) {
		swim(right ? RIGHT : LEFT);
		return;
	}
	if (above_wario())
		next(0x01, right ? frames::SWIM_UP_3 : frames::SWIM_UP_2, 0x14);
	else
		next(0x00, right ? frames::SWIM_UP_2 : frames::SWIM_UP_3, 0x08);
}

void Muddee::stop()
{
	if (!count_down())
		return;
	set_frameset(frames::SURFACING);
	var1() = 5;
	var2() = 8;
	move_down_by_var2();
}

void Muddee::sink()
{
	pos_to_h(0x12, 0);
	if (!landing_floor()) {
		move_down();
		return;
	}
	var1() = 6;
}

// along the floor under Wario, then more stingers
void Muddee::follow()
{
	uint8_t lo = object_.x().lo(), hi = object_.x().hi();
	uint16_t y_pos = static_cast<uint16_t>(y() - 0x40);
	blocks_state_.pos_y() = y_pos;
	uint8_t w_hi = wario_.x().hi(), w_lo = wario_.x().lo();
	int dir = w_hi < hi ? -1 : w_hi > hi ? 1 : w_lo < lo ? -1 : w_lo > lo ? 1 : 0;
	if (!dir) {
		set_frameset(frames::SWIM_UP);
		var1() = 7;
		var3() = 0;
		spawn_stingers();
		return;
	}
	uint16_t x_pos = static_cast<uint16_t>(x() + (dir > 0 ? 0x08 : -0x08));
	blocks_state_.pos_x() = x_pos;
	if (solid())
		return;
	move_slowly(dir > 0 ? RIGHT : LEFT);
}

void Muddee::charge_start()
{
	if (var3() != 14) {
		apply_y_movement(moves::LEAPING);
		return;
	}
	if ((substate() & 0x0f) != 0x03) {
		var1() = 0;
		return;
	}
	state_duration() = 0;
	var1() = 8;
	charge();
}

void Muddee::charge()
{
	bool left = wario_left();
	var2() = left ? 0 : 1;
	var3() = 0;
	if (above_wario())
		substate() |= 1 << 6;
	else
		substate() &= ~(1 << 6);
	set_frameset(left ? frames::CHARGE_LEFT : frames::CHARGE_RIGHT);
}

// round the pool, bouncing off walls, floor and surface; three laps of
// frames, then a pause
void Muddee::charging()
{
	if (var3() != 255 && !frame_duration() && object_.frameset_offset() == 0x18 && ++var3() == 3) {
		var3() = 255;
		set_frameset(frames::LURKING);
		state_duration() = 60;
		return;
	}
	if (state_duration()) {
		if (!count_down())
			return;
		if (var3() != 255)
			return;
		var3() = 0;
		charge();
		return;
	}
	sfx_0c1();
	bool right = var2() & 1;
	pos_to_h(0, right ? 0x18 : -0x18);
	if (!solid()) {
		move_slowly(right ? RIGHT : LEFT);
	} else {
		var2() ^= 0x01;
		state_duration() = 40;
	}
	if (!(substate() & (1 << 6))) {
		pos_to_h(-0x1c, 0);
		if (!ceiling()) {
			move_up_slowly();
			return;
		}
	} else {
		pos_to_h(0x30, 0);
		landing_floor();
		if (!wario_.is_in_water_or_sand()) {
			move_down_slowly();
			return;
		}
	}
	substate() ^= OBJSUBFLAG_VDIR;
	state_duration() = 40;
}

// floats off
void Muddee::defeated()
{
	no_actions();
	if (var1()) {
		--var1();
	} else if (state_duration()) {
		if (count_down())
			play_sfx(SFX_0A3);
		return;
	}
	apply_y_movement(moves::DEFEATED);
	move(other(facing()));
}

void Muddee::sfx_0c1()
{
	if (!(game_.global_counter() & 0x0f))
		play_sfx(SFX_0C1);
}

// faster in the later rounds
void Muddee::swim_sfx()
{
	uint8_t round = substate() & 0x0f;
	uint8_t mask = round == 0x05 ? 0x1f : round == 0x04 ? 0x0f : 0x07;
	if (!(game_.global_counter() & mask))
		play_sfx(SFX_085);
}

void Muddee::set_frameset_raw(uint16_t frameset, uint8_t offset, uint8_t duration)
{
	object_.current().frameset_ptr() = frameset;
	frame_duration() = 0;
	object_.frameset_offset() = offset;
	state_duration() = duration;
}

bool Muddee::level_with_wario() const
{
	return (screen_y() & 0xf8) == (static_cast<uint8_t>(wario_.screen_y_pos() - 0x10) & 0xf8);
}

void Muddee::flicker()
{
	if (game_.global_counter() & 0x03)
		flags() &= ~(1 << 4);
	else
		flags() |= 1 << 4;
}

void Turtle::init_box()
{
	set_sides(-11, 10);
	set_bottom(4);
	set_frameset(frames::BOX);
}

// the turtle Muddee hides under
void Turtle::start1()
{
	bosses_.muddee_ambush_state() = 0;
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(T1_WAITING);
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	init_box();
	state_duration() = 160;
	var2() = 16;
	move_up_by_var2();
}

// destroyed while a turtle 1 is about
void Turtle::start2()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(rom::TURTLE_COMMON_FUNC);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	init_box();
	var2() = 16;
	move_up_by_var2();
	if (object_.active(TURTLE1))
		flags() = 0;
}

// once Wario stands on it
void Turtle::wait_stepped(uint16_t then)
{
	one_way_platform();
	if (!(flags() & OBJFLAG_STEPPED))
		return;
	flags() &= ~OBJFLAG_STEPPED;
	set_update(then);
}

void Turtle::carry_wario()
{
	if (!(flags() & OBJFLAG_STEPPED))
		return;
	flags() &= ~OBJFLAG_STEPPED;
	if (wario_bottom_collision(true))
		return;
	move_wario_right(0x01);
}

// out across the pool, then stops
void Turtle::swimming1()
{
	one_way_platform();
	paddle_sfx();
	if (!(game_.global_counter() & 1))
		return;
	if (!count_down()) {
		move_right();
		carry_wario();
		return;
	}
	set_update(T1_STOPPED);
	set_frameset(frames::SWIMMING1);
	state_duration() = 60;
	play_sfx(SFX_0CA);
}

void Turtle::stopped1()
{
	one_way_platform();
	if (!count_down())
		return;
	state_duration() = 40;
	var1() = 64;
	set_update(T1_DIVING);
	bosses_.muddee_ambush_state() = 1;
}

void Turtle::diving()
{
	one_way_platform();
	if (state_duration()) {
		--state_duration();
		return;
	}
	no_actions();
	if (--var1()) {
		move_down();
		return;
	}
	set_update(T1_UNDER);
}

// until Muddee's beaten
void Turtle::under()
{
	no_actions();
	if (bosses_.muddee_ambush_state() != 2)
		return;
	set_frameset(frames::BOX);
	state_duration() = 60;
	var1() = 64;
	set_update(T1_RESURFACING);
	set_block_object(0x06);
}

// then the boss fight's over, and it's a turtle like the others
void Turtle::resurfacing()
{
	one_way_platform();
	if (!(game_.global_counter() & 1))
		return;
	if (state_duration()) {
		if (!count_down())
			return;
		bosses_.boss_state() = BOSS_DEFEATED;
		home::update_level_music(gb_);
		room_.is_boss_battle() = 0;
		return;
	}
	if (--var1()) {
		move_up();
		return;
	}
	set_update(rom::TURTLE_COMMON_FUNC);
	flags() &= ~(1 << 5);
}

// right to a wall, carrying Wario
void Turtle::swimming()
{
	one_way_platform();
	paddle_sfx();
	if (!(game_.global_counter() & 1))
		return;
	uint16_t x_pos = static_cast<uint16_t>(x() + 0x30);
	blocks_state_.pos_y() = y();
	blocks_state_.pos_x() = x_pos;
	if (solid()) {
		set_update(TC_STOPPED);
		return;
	}
	move_right();
	carry_wario();
}

void Turtle::paddle_sfx()
{
	if (!frame_duration() && object_.frameset_offset() == 0x04)
		play_sfx(SFX_084);
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(MuddeeFunc), [](GB *gb) { Muddee(gb).start(); }},
	{OBJECT_UPDATE(MuddeeFunc__Func_5564e), [](GB *gb) { Muddee(gb).hidden(); }},
	{OBJECT_UPDATE(MuddeeFunc__Func_55676), [](GB *gb) { Muddee(gb).surfacing(); }},
	{OBJECT_UPDATE(MuddeeFunc__Func_55696), [](GB *gb) { Muddee(gb).lurking(); }},
	{OBJECT_UPDATE(MuddeeFunc__Func_556f0), [](GB *gb) { Muddee(gb).leaping(); }},
	{OBJECT_UPDATE(MuddeeFunc__Func_55711), [](GB *gb) { Muddee(gb).fighting(); }},
	{OBJECT_UPDATE(MuddeeFunc__Func_55ba7), [](GB *gb) { Muddee(gb).defeated(); }},
	{OBJECT_UPDATE(Turtle1Func), [](GB *gb) { Turtle(gb).start1(); }},
	{OBJECT_UPDATE(Turtle1Func__Func_55c7d), [](GB *gb) { Turtle(gb).wait_stepped(T1_SWIMMING); }},
	{OBJECT_UPDATE(Turtle1Func__Func_55c91), [](GB *gb) { Turtle(gb).swimming1(); }},
	{OBJECT_UPDATE(Turtle1Func__Func_55cdd), [](GB *gb) { Turtle(gb).stopped1(); }},
	{OBJECT_UPDATE(Turtle1Func__Func_55cf9), [](GB *gb) { Turtle(gb).diving(); }},
	{OBJECT_UPDATE(Turtle1Func__Func_55d18), [](GB *gb) { Turtle(gb).under(); }},
	{OBJECT_UPDATE(Turtle1Func__Func_55d4c), [](GB *gb) { Turtle(gb).resurfacing(); }},
	{OBJECT_UPDATE(Turtle2Func), [](GB *gb) { Turtle(gb).start2(); }},
	{OBJECT_UPDATE(TurtleCommonFunc), [](GB *gb) { Turtle(gb).wait_stepped(TC_SWIMMING); }},
	{OBJECT_UPDATE(TurtleCommonFunc__Func_55d90), [](GB *gb) { Turtle(gb).swimming(); }},
	{OBJECT_UPDATE(TurtleCommonFunc__Func_55de0), [](GB *gb) { Turtle(gb).stopped(); }},
};

} // namespace wl3::level
