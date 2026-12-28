// Scowler (scowler.asm), the boss in the flooded room: it walks the floor
// with two tentacles, shoots ink when level with Wario, and sinks into the
// water to come up under him; hit from below while it's up it's hurt, and
// the palettes flash (Func_54c07). And its tentacles, the ink, the
// floating rings (with their spawner). See object.hpp.
#include "../object.hpp"

namespace wl3::level {

namespace {


constexpr uint16_t START = ADDR_ScowlerFunc__Func_54520;
constexpr uint16_t LEAVING = ADDR_ScowlerFunc__Func_54542;
constexpr uint16_t WALKING = ADDR_ScowlerFunc__Func_5458a;
constexpr uint16_t SINKING = ADDR_ScowlerFunc__Func_546e0;
constexpr uint16_t UNDERWATER = ADDR_ScowlerFunc__Func_54770;
constexpr uint16_t HURT = ADDR_ScowlerFunc__Func_54806;
constexpr uint16_t HURT_SINKING = ADDR_ScowlerFunc__Func_54853;
constexpr uint16_t RISING = ADDR_ScowlerFunc__Func_5487d;
constexpr uint16_t DEFEATED_RISING = ADDR_ScowlerFunc__Func_548c5;
constexpr uint16_t DEFEATED_SINKING = ADDR_ScowlerFunc__Func_5490b;
constexpr uint16_t DEFEATED_GONE = ADDR_ScowlerFunc__Func_54931;

constexpr uint16_t RING_SPAWN = ADDR_FloatingRingSpawnerFunc__Func_54997;
constexpr uint16_t RING_RISING = ADDR_FloatingRingFunc__Func_549c7;
constexpr uint16_t RING_WAITING = ADDR_FloatingRingFunc__Func_549ee;
constexpr uint16_t RING_UP = ADDR_FloatingRingFunc__Func_54a02;
constexpr uint16_t RING_DOWN = ADDR_FloatingRingFunc__Func_54a2d;
constexpr uint16_t TENTACLE_UPDATE = ADDR_ScrowlerTentacleFunc__Func_54a97;
constexpr uint16_t INK_VANISH = ADDR_InkFunc__Func_54bf8;

class Scowler : public Object {
public:
	explicit Scowler(GB *gb) : Object(gb, BANK_ScowlerFunc) {}

	void start(); // ScowlerFunc
	void begin(); // .Func_54520
	void leaving(); // .Func_54542
	void walking(); // .Func_5458a
	void down(bool tail); // .Func_5469d
	void up(bool tail); // .Func_546bd
	void sinking(); // .Func_546e0
	void underwater(); // .Func_54770
	void hurt(); // .Func_54806
	void hurt_sinking(); // .Func_54853
	void rising(); // .Func_5487d
	void defeated_rising(); // .Func_548c5
	void defeated_sinking(); // .Func_5490b
	void defeated_gone(); // .Func_54931
	void flashes(); // Func_54c07
	void ob_pals(uint16_t pals); // WriteScowlerOBPals
	void bg_pals(uint16_t pals); // WriteScowlerBGPals

private:
	void hpos(int dy);
	void reset_var3(); // var3 from the substate's hits
	bool walk(); // false: moved
	void stand(); // .asm_54895
	void surface(); // .asm_547e9
};

class ScowlerHelper : public Object {
public:
	explicit ScowlerHelper(GB *gb) : Object(gb, BANK_ScowlerFunc) {}

	void ring_spawner(); // FloatingRingSpawnerFunc
	void ring(); // FloatingRingFunc
	void ring_rising(); // .Func_549c7
	void ring_waiting(); // .Func_549ee
	void ring_up(); // .Func_54a02
	void ring_down(); // .Func_54a2d
	void tentacle(); // ScrowlerTentacleFunc
	void tentacle_update(); // .Func_54a97
	void ink(bool right); // InkFunc / .Right
	void ink_vanish(); // .Func_54bf8

private:
	void tentacle_follow(uint16_t body_y, uint16_t body_x, bool other_side);
	void tentacle_interaction(uint8_t type, uint8_t top, uint8_t bottom);
};

} // namespace

void Scowler::hpos(int dy)
{
	look_at(y() + dy, x());
}

// and $0f / swap a / add a / add $48
void Scowler::reset_var3()
{
	var3() = static_cast<uint8_t>(((substate() & 0x0f) << 5) + 0x48);
}

void Scowler::start()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(START);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	substate() = (substate() & 0xf0) | 0x04;
	reset_var3();
	set_sides(-9, 8);
	set_bottom(-8);
	set_frameset(ADDR_Frameset_69a5f);
	state_duration() = 0;
	var1() = 0;
	var2() = 0;
	mem_.doll_boy_active_barrels() = 0;
	mem_.unk_1d147() = 0;
}

void Scowler::begin()
{
	mem_.is_boss_battle() = TRUE;
	mem_.boss_state() = BOSS_REGULAR;
	home::update_level_music(gb_);
	set_update(WALKING);
	create_object_here(ADDR_ObjParams_ScrowlerTentacleRight);
	create_object_here(ADDR_ObjParams_ScrowlerTentacleLeft);
}

// the room left: Wario held where it is
void Scowler::leaving()
{
	if (!state_duration())
		return;
	if (!count_down())
		return;
	set_frameset(ADDR_Frameset_69b03);
	mem_.wario_y() = mem_.cur_obj_y();
	mem_.wario_x() = mem_.cur_obj_x();
}

bool Scowler::walk()
{
	bool right = facing_right();
	look_at(y() - 0x04, right ? x() + 0x10 : x() - 0x11);
	if (solid())
		return true;
	move(right ? RIGHT : LEFT);
	return false;
}

// down to the floor
void Scowler::down(bool tail)
{
	(void)tail;
	hpos(0x05);
	if (!landing_floor()) {
		move_down();
		return;
	}
	substate() &= ~OBJSUBFLAG_VDIR;
}

// up to the water's surface
void Scowler::up(bool tail)
{
	(void)tail;
	hpos(-0x2c);
	ceiling();
	if (mem_.is_in_water_or_sand()) {
		move_up();
		return;
	}
	substate() |= OBJSUBFLAG_VDIR;
}

void Scowler::stand()
{
	reset_var3();
	var1() = 0;
	state() = 0;
	if (left_of_wario()) {
		substate() |= 1 << 7;
		set_frameset(ADDR_Frameset_69a68);
		return;
	}
	substate() &= ~(1 << 7);
	set_frameset(ADDR_Frameset_69a5f);
}

// walks the floor (turning at walls); shoots ink when Wario's above at
// times; hit, it sinks
void Scowler::walking()
{
	flashes();
	uint8_t s = state();
	if (s == OBJSTATE_ACTIVATE) {
		state() = OBJSTATE_5A;
		play_sfx(SFX_040);
		stop_music2(mem_);
		return;
	}
	if (mem_.room_transition_param()) {
		set_update(LEAVING);
		state_duration() = 30;
		return;
	}
	if (!s) {
		if (var1()) {
			if (--var1()) { // to Wario's height
				uint8_t wario = mem_.wario_screen_y_pos() & 0xfe;
				uint8_t own = screen_y() & 0xfe;
				if (own == wario)
					return;
				if (own >= wario)
					up(true);
				else
					down(true);
				return;
			}
			set_frameset(facing_right() ? ADDR_Frameset_69a68 : ADDR_Frameset_69a5f);
			return;
		}
		if (!mem_.unk_1d147() && !--var3()) {
			reset_var3();
			if (screen_y() >= mem_.wario_screen_y_pos()) {
				state() = OBJSTATE_SPECIAL_3;
				set_frameset(ADDR_Frameset_69a7a);
				state_duration() = 72;
				var1() = 254;
				return;
			}
		}
		if (!walk())
			return;
		set_frameset(ADDR_Frameset_69a71);
		var1() = 43;
		turn_round();
		return;
	}
	if (s == OBJSTATE_SPECIAL_3) { // the ink out partway
		if (count_down()) {
			stand();
			return;
		}
		if (state_duration() != 32)
			return;
		play_sfx(SFX_07E);
		create_object_at_offset(facing_right() ? ADDR_ObjParams_InkRight : ADDR_ObjParams_InkLeft);
		return;
	}
	if ((s & ~1) != OBJSTATE_WOBBLE_LEFT_START)
		return;
	set_frameset(ADDR_Frameset_69a95);
	state_duration() = 68;
	var1() = 253;
	var3() = 0;
	set_interaction(OBJ_INTERACTION_07);
	set_update(SINKING);
	play_sfx(SFX_0B3);
}

void Scowler::sinking()
{
	flashes();
	hpos(0x05);
	if (!landing_floor()) {
		apply_y_movement(ADDR_Data_60a60);
	}
	if (!count_down())
		return;
	set_frameset(ADDR_Frameset_69ab3);
	state_duration() = 255;
	var1() = 252;
	var2() = 2;
	set_interaction(OBJ_INTERACTION_06);
	set_update(UNDERWATER);
	state() = 0;
	substate() |= 1 << 6;
	substate() &= ~(1 << 6);
}

void Scowler::surface()
{
	set_frameset(ADDR_Frameset_69aa8);
	state_duration() = 40;
	var1() = 254;
	set_interaction(OBJ_INTERACTION_07);
	set_update(RISING);
}

// under the water, up and down after Wario; hit from below, it's hurt
void Scowler::underwater()
{
	flashes();
	uint8_t s = state();
	if (s) {
		if ((s & ~1) == OBJSTATE_WOBBLE_LEFT_START) {
			if (screen_y() < mem_.wario_screen_y_pos()) {
				play_sfx(SFX_0B4);
				set_frameset(ADDR_Frameset_69abc);
				state_duration() = 30;
				set_update(HURT);
				set_interaction(OBJ_INTERACTION_07);
				decrement_boss_hits();
				return;
			}
			state() = 0;
			substate() |= 1 << 6;
			var2() = 2;
		} else {
			state() = 0;
		}
	}
	if (!(mem_.global_counter() & 0x07))
		play_sfx(SFX_0AB);
	if (!--state_duration() && !--var2()) {
		surface();
		return;
	}
	if (substate() & OBJSUBFLAG_VDIR)
		down(false);
	else
		up(false);
	if (!walk())
		return;
	turn_round();
}

// hurt: beaten on the last hit
void Scowler::hurt()
{
	flashes();
	if (!count_down())
		return;
	var3() = 0;
	if ((substate() & 0x0f) == 1) {
		substate() &= 0x80;
		set_update(DEFEATED_RISING);
		set_frameset(ADDR_Frameset_69ac3);
		var1() = 255;
		var2() = 20;
		move_up_by_var2();
		stop_music2(mem_);
		return;
	}
	set_update(HURT_SINKING);
	set_frameset(ADDR_Frameset_69b08);
	state_duration() = 120;
}

void Scowler::hurt_sinking()
{
	flashes();
	if (count_down()) {
		surface();
		return;
	}
	hpos(-0x2c);
	ceiling();
	if (!mem_.is_in_water_or_sand())
		return;
	apply_y_movement(ADDR_Data_60a70);
}

void Scowler::rising()
{
	flashes();
	if (!count_down())
		return;
	set_interaction(OBJ_INTERACTION_SCOWLER);
	set_update(WALKING);
	stand();
}

void Scowler::defeated_rising()
{
	no_actions();
	flashes();
	hpos(-0x18);
	ceiling();
	if (mem_.is_in_water_or_sand()) {
		apply_y_movement(ADDR_Data_60a70);
		return;
	}
	state_duration() = 15;
	var2() = 0;
	flags() |= OBJFLAG_PRIORITY;
	set_update(DEFEATED_SINKING);
	play_sfx(SFX_0AC);
}

void Scowler::defeated_sinking()
{
	no_actions();
	flashes();
	move_down_slowly();
	apply_x_movement(ADDR_Data_60a80);
	if (!count_down())
		return;
	state_duration() = 180;
	var2() = 0;
	set_update(DEFEATED_GONE);
}

void Scowler::defeated_gone()
{
	no_actions();
	flashes();
	if (state_duration() && !--state_duration()) {
		set_block_object(0x05);
		mem_.boss_state() = BOSS_DEFEATED;
		home::update_level_music(gb_);
		mem_.is_boss_battle() = 0;
		if (mem_.unk_1d147()) {
			mem_.unk_1d147() = 0;
			ob_pals(ADDR_Pals_54c87);
			bg_pals(ADDR_Pals_54cb7);
		}
	}
	move_down_slowly();
	apply_x_movement_loop(ADDR_Data_60a90);
}

// the palettes' flashes after a hit, timed by w1d147 (paused while
// wDollBoyActiveBarrels counts down)
void Scowler::flashes()
{
	uint8_t t = mem_.unk_1d147();
	if (!t)
		return;
	if (mem_.doll_boy_active_barrels()) {
		--mem_.doll_boy_active_barrels();
		return;
	}
	++mem_.unk_1d147();
	if (t == 0x02 || t == 0x3d) {
		play_sfx(t == 0x02 ? SFX_0B5 : SFX_0B7);
		ob_pals(ADDR_Pals_54c9f);
		bg_pals(ADDR_Pals_54cf7);
		return;
	}
	if (t == 0x3c) {
		play_sfx(SFX_0B6);
		mem_.doll_boy_active_barrels() = 0xff;
		black_out_ob_pals(3, 5);
		black_out_bg_pals(8, 0);
		return;
	}
	if (t != 0x78)
		return;
	play_sfx(SFX_0B8);
	mem_.unk_1d147() = 0;
	ob_pals(ADDR_Pals_54c87);
	bg_pals(ADDR_Pals_54cb7);
}

void Scowler::ob_pals(uint16_t pals)
{
	set_ob_pals(pals, 3, 5);
}

void Scowler::bg_pals(uint16_t pals)
{
	set_bg_pals(pals, 8, 0);
}

// a floating ring after $40 frames
void ScowlerHelper::ring_spawner()
{
	set_update(RING_SPAWN);
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	state_duration() = 64;
	frame_duration() = 2;
	no_actions();
}

void ScowlerHelper::ring()
{
	no_actions();
	set_update(RING_RISING);
	move_left_by_var2();
}

// up out of the water, then a platform
void ScowlerHelper::ring_rising()
{
	no_actions();
	if (mem_.global_counter() & 1)
		return;
	if (!count_down()) {
		move_up();
		return;
	}
	state_duration() = 60;
	set_update(RING_WAITING);
	var2() = mem_.cur_obj_y().lo();
	var3() = mem_.cur_obj_y().hi();
}

void ScowlerHelper::ring_waiting()
{
	one_way_platform();
	if (!(flags() & OBJFLAG_STEPPED))
		return;
	flags() &= ~OBJFLAG_STEPPED;
	set_update(RING_UP);
}

// up with Wario a while, then back down
void ScowlerHelper::ring_up()
{
	one_way_platform();
	if (!(mem_.global_counter() & 1))
		return;
	if (count_down()) {
		set_update(RING_DOWN);
		return;
	}
	if (!(flags() & OBJFLAG_STEPPED)) {
		move_up();
		return;
	}
	flags() &= ~OBJFLAG_STEPPED;
	move_wario_up(0x01);
	home::handle_upwards_floor_transition(gb_);
	move_up();
}

void ScowlerHelper::ring_down()
{
	one_way_platform();
	if (mem_.cur_obj_y().lo() == var2() && mem_.cur_obj_y().hi() == var3()) {
		if (!(flags() & OBJFLAG_STEPPED))
			return;
		flags() &= ~OBJFLAG_STEPPED;
		set_update(RING_UP);
		state_duration() = 60;
		return;
	}
	if (!(flags() & OBJFLAG_STEPPED)) {
		move_down_slowly();
		return;
	}
	flags() &= ~(1 << 5);
	if (!(mem_.global_counter() & 1))
		return;
	move_wario_down(0x01);
	home::handle_downwards_floor_transition(gb_);
	move_down();
}

void ScowlerHelper::tentacle()
{
	flags() |= 1 << 4;
	set_update(TENTACLE_UPDATE);
}

// beside the body: y = body y - dy, x = body x + dx
void ScowlerHelper::tentacle_follow(uint16_t body_y, uint16_t body_x, bool other_side)
{
	bool right = mem_.cur_obj_id() == SCROWLER_TENTACLE_RIGHT;
	int dy, dx;
	if (!other_side) {
		dy = right ? 0x04 : 0x0b;
		dx = right ? -0x17 : 0x0f;
	} else {
		dy = right ? 0x0b : 0x04;
		dx = right ? -0x10 : 0x16;
	}
	uint16_t y_pos = static_cast<uint16_t>(body_y - dy);
	uint16_t x_pos = static_cast<uint16_t>(body_x + dx);
	mem_.cur_obj_y() = y_pos;
	mem_.cur_obj_x() = x_pos;
}

void ScowlerHelper::tentacle_interaction(uint8_t type, uint8_t top, uint8_t bottom)
{
	no_actions();
	set_interaction(type);
	mem_.cur_obj_coll_box_top() = top;
	mem_.cur_obj_coll_box_bottom() = bottom;
}

// with the body (var1: its phase)
void ScowlerHelper::tentacle_update()
{
	if (state() == OBJSTATE_ACTIVATE) {
		state() = OBJSTATE_5A;
		play_sfx(SFX_040);
		stop_music2(mem_);
		return;
	}
	if (mem_.room_transition_param())
		return;
	state() = 0;
	ObjectSlot body = mem_.active_object(SCOWLER);
	if (!body)
		return;
	uint16_t body_y = body.y();
	uint16_t body_x = body.x();
	bool right = mem_.cur_obj_id() == SCROWLER_TENTACLE_RIGHT;
	switch (static_cast<uint8_t>(body.var1())) {
	case 0x00:
		tentacle_follow(body_y, body_x, body.sub_state() & (1 << 7));
		return;
	case 0xfd:
		tentacle_interaction(OBJ_INTERACTION_43, 0xfd, 0x02);
		return;
	case 0xfe:
		tentacle_interaction(OBJ_INTERACTION_WATER_TELEPORTING, 0xf6, 0xfe);
		return;
	case 0xff:
		flags() = 0;
		return;
	default: // $fc too
		tentacle_follow(body_y, body_x, right);
		return;
	}
}

// drifts, then towards Wario, up through the water; gone when hit (and
// the palettes flash) or out of it
void ScowlerHelper::ink(bool right)
{
	if (state_duration()) {
		--state_duration();
		move_slowly(right ? RIGHT : LEFT);
	} else {
		move_slowly(wario_side());
	}
	if (state()) {
		mem_.unk_1d147() = 0x01;
	} else {
		look_at(y() - 0x10, x());
		ceiling();
		if (mem_.is_in_water_or_sand()) {
			if (mem_.global_counter() & 0x03)
				return;
			move_up();
			return;
		}
	}
	set_frameset(ADDR_Frameset_69af5);
	state_duration() = 25;
	set_update(INK_VANISH);
}

void ScowlerHelper::ink_vanish()
{
	no_actions();
	if (!count_down())
		return;
	flags() = 0;
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(ScowlerFunc), [](GB *gb) { Scowler(gb).start(); }},
	{OBJECT_UPDATE(ScowlerFunc__Func_54520), [](GB *gb) { Scowler(gb).begin(); }},
	{OBJECT_UPDATE(ScowlerFunc__Func_54542), [](GB *gb) { Scowler(gb).leaving(); }},
	{OBJECT_UPDATE(ScowlerFunc__Func_5458a), [](GB *gb) { Scowler(gb).walking(); }},
	{OBJECT_UPDATE(ScowlerFunc__Func_546e0), [](GB *gb) { Scowler(gb).sinking(); }},
	{OBJECT_UPDATE(ScowlerFunc__Func_54770), [](GB *gb) { Scowler(gb).underwater(); }},
	{OBJECT_UPDATE(ScowlerFunc__Func_54806), [](GB *gb) { Scowler(gb).hurt(); }},
	{OBJECT_UPDATE(ScowlerFunc__Func_54853), [](GB *gb) { Scowler(gb).hurt_sinking(); }},
	{OBJECT_UPDATE(ScowlerFunc__Func_5487d), [](GB *gb) { Scowler(gb).rising(); }},
	{OBJECT_UPDATE(ScowlerFunc__Func_548c5), [](GB *gb) { Scowler(gb).defeated_rising(); }},
	{OBJECT_UPDATE(ScowlerFunc__Func_5490b), [](GB *gb) { Scowler(gb).defeated_sinking(); }},
	{OBJECT_UPDATE(ScowlerFunc__Func_54931), [](GB *gb) { Scowler(gb).defeated_gone(); }},
	{OBJECT_UPDATE(FloatingRingSpawnerFunc), [](GB *gb) { ScowlerHelper(gb).ring_spawner(); }},
	{OBJECT_UPDATE(FloatingRingFunc), [](GB *gb) { ScowlerHelper(gb).ring(); }},
	{OBJECT_UPDATE(FloatingRingFunc__Func_549c7), [](GB *gb) { ScowlerHelper(gb).ring_rising(); }},
	{OBJECT_UPDATE(FloatingRingFunc__Func_549ee), [](GB *gb) { ScowlerHelper(gb).ring_waiting(); }},
	{OBJECT_UPDATE(FloatingRingFunc__Func_54a02), [](GB *gb) { ScowlerHelper(gb).ring_up(); }},
	{OBJECT_UPDATE(FloatingRingFunc__Func_54a2d), [](GB *gb) { ScowlerHelper(gb).ring_down(); }},
	{OBJECT_UPDATE(ScrowlerTentacleFunc), [](GB *gb) { ScowlerHelper(gb).tentacle(); }},
	{OBJECT_UPDATE(ScrowlerTentacleFunc__Func_54a97), [](GB *gb) { ScowlerHelper(gb).tentacle_update(); }},
	{OBJECT_UPDATE(InkFunc__Right), [](GB *gb) { ScowlerHelper(gb).ink(true); }},
	{OBJECT_UPDATE(InkFunc__Func_54bf8), [](GB *gb) { ScowlerHelper(gb).ink_vanish(); }},
};

} // namespace wl3::level

using wl3::level::Scowler;
using wl3::level::ScowlerHelper;

PORT_LOCAL_EX(ScowlerFunc, Func_5469d, 0, ALL_REGISTERS) { Scowler(gb).down(true); }
PORT_LOCAL_EX(ScowlerFunc, Func_546bd, 0, ALL_REGISTERS) { Scowler(gb).up(true); }
PORT_EX(Func_54c07, 0, ALL_REGISTERS) { Scowler(gb).flashes(); }
PORT_EX(WriteScowlerOBPals, 0, ALL_REGISTERS) { Scowler(gb).ob_pals(REG_HL(gb)); }
PORT_EX(WriteScowlerBGPals, 0, ALL_REGISTERS) { Scowler(gb).bg_pals(REG_HL(gb)); }

PORT_EX(InkFunc, 0, ALL_REGISTERS) { ScowlerHelper(gb).ink(false); }
