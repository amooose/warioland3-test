// Jamano (jamano.asm), the boss flying back and forth swinging a hammer,
// with four skulls circling: each skull Wario knocks into him shortens the
// hammer (the range, wDollBoyHammerRange, and the palettes with it) and
// lost skulls respawn; hammerless, he bounces round the room, then loses his
// hat. And the hat (flying off), the hat platform, the skull spawner and
// the skulls. See object.hpp.
#include "../object.hpp"
#include "../object_engine/shared_states.hpp"
#include "../../data/level/bosses/jamano.hpp"

namespace wl3::level {

namespace {

class Jamano : public Object {
public:
	explicit Jamano(GB *gb) : Object(gb, BANK_JamanoFunc) {}

	void start(); // JamanoFunc
	void reveal(); // .Func_54d7d
	void starting(); // .Func_54daa
	void idle() { no_actions(); } // .Func_54e0a
	void fighting(); // .Func_54e10
	void face_y(); // .Func_54ee4
	void face_wario(); // .Func_54f55
	void hammerless(); // .Func_54f9d
	bool step(uint16_t then, uint16_t frameset); // .Func_5507b / .Func_55097
	void hat_loss(); // .Func_550b3
	void hatless(); // .Func_550db
	void falling(); // .Func_550ff
	static void hammer_frame(uint8_t range, ObjectSlot hammer); // Func_554bc
	void hammer_range(); // Func_55407
	void find_jamano(); // Func_55407.Func_5548b

private:
	uint8_t wall_ahead(bool right);
	uint8_t ground_below();
	void bob(); // .asm_54efb
	void range_changed(bool more, bool frame, uint16_t pals);
};

class JamanoHat : public Object {
public:
	explicit JamanoHat(GB *gb) : Object(gb, BANK_JamanoFunc) {}

	void start(); // JamanoHatFunc
	void flying(); // .Func_55125
};

class HatPlatform : public Object {
public:
	explicit HatPlatform(GB *gb) : Object(gb, BANK_JamanoFunc) {}

	void start(); // HatPlatformFunc
	void update(); // .Func_55194

private:
	void move(bool down);
};

class Skull : public Object {
public:
	explicit Skull(GB *gb) : Object(gb, BANK_JamanoFunc) {}

	void spawner_start(); // SkullSpawnerFunc
	void spawner_update(); // .Func_5522c
	void start(); // SkullFunc
	void waiting(); // .Func_5529f
	void delay(); // .Func_552ba
	void flying_out(); // .Func_552d4
	void at_edge(); // .Func_5531c
	void circling(); // .Func_55347
	void attacked(Side side); // .Func_55396 / .Func_553a0
	void flicker(); // .Func_553e8

private:
	void fall(); // .asm_553a8
};

bool fight_on(GB *gb) { return state::Bosses(gb).jamano_skulls_out() || state::Bosses(gb).doll_boy_hammer_range(); }

} // namespace

void Jamano::start()
{
	room_.is_boss_battle() = TRUE;
	stop_music2(gb_);
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(REVEAL);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_sides(-4, 3);
	set_bottom(6);
	set_frameset(frames::START);
	state_duration() = 255;
	var2() = 8;
	move_left_by_var2();
	var2() = 4;
	move_up_by_var2();
}

void Jamano::reveal()
{
	no_actions();
	if (state_duration() == 192)
		play_music2(gb_, MUSIC_BOSS_REVEAL);
	if (!count_down())
		return;
	set_frameset(frames::REVEAL);
	state_duration() = 255;
	set_update(STARTING);
}

void Jamano::starting()
{
	no_actions();
	if (state_duration() == 48)
		stop_music2(gb_);
	if (!count_down())
		return;
	bosses_.boss_state() = BOSS_REGULAR;
	home::update_level_music(gb_);
	flags() |= 1 << 7;
	set_update(FIGHTING);
	state_duration() = 0;
	var1() = 0;
	var2() = 0;
	var3() = 0;
	bosses_.jamano_skulls_out() = 0;
	bool right = left_of_wario();
	if (right)
		substate() |= 1 << 7;
	else
		substate() &= ~(1 << 7);
	state() = right ? 0x5b : 0x5a;
	set_frameset(right ? frames::STARTING_RIGHT : frames::STARTING_LEFT);
}

// flies back and forth (state $5a left, $5b right), turning at walls and
// when Wario's passed, bobbing
void Jamano::fighting()
{
	if (!(game_.global_counter() & 1)) {
		flags() &= ~(1 << 4);
		return;
	}
	flags() |= 1 << 4;
	if (!bosses_.doll_boy_hammer_range()) {
		set_update(HAMMERLESS);
		flags() &= ~OBJFLAG_INVISIBLE;
		set_frameset(frames::FIGHTING);
		state_duration() = 160;
		stop_music2(gb_);
		return;
	}
	uint8_t s = state();
	bool left = s == OBJSTATE_5A;
	if (!left && s != OBJSTATE_5B) {
		uint16_t frameset = (substate() & (1 << 7)) ? frames::FIGHTING_2 : frames::FIGHTING_3;
		flags() &= ~OBJFLAG_INVISIBLE;
		set_update(IDLE);
		stop_music2(gb_);
		set_frameset(frameset);
		return;
	}
	face_wario();
	bool turn = false;
	if (var2() == 1) {
		bool hdir = substate() & OBJSUBFLAG_HDIR;
		turn = left ? hdir : !hdir;
	}
	if (!turn)
		turn = wall_ahead(!left);
	if (turn) {
		state() = left ? 0x5b : 0x5a;
	} else {
		apply_x_movement_loop(left ? moves::FIGHTING_LEFT : moves::FIGHTING_RIGHT);
	}
	bob();
}

uint8_t Jamano::wall_ahead(bool right)
{
	uint16_t x_pos = static_cast<uint16_t>(x() + (right ? 0x08 : -0x08));
	blocks_state_.pos_y() = y();
	blocks_state_.pos_x() = x_pos;
	return solid();
}

uint8_t Jamano::ground_below()
{
	look_at(y() + 0x0a, x());
	return landing_floor();
}

// up to the top of the room, then down to the floor
void Jamano::bob()
{
	if (var3() == 1)
		face_y();
	uint8_t y_screen = screen_y();
	bool up = true;
	if (!(substate() & (1 << 6))) {
		if (y_screen < 0x28) {
			substate() |= 1 << 6;
			var3() = 0;
			up = false;
		}
	} else {
		bool flip = y_screen >= 0x98 || (y_screen >= 0x7c && y_screen < 0x80 && ground_below());
		if (flip) {
			substate() &= ~(1 << 6);
			var3() = 0;
		} else {
			up = false;
		}
	}
	apply_y_movement_loop(up ? moves::FIGHTING_LEFT : moves::FIGHTING_RIGHT);
}

void Jamano::face_y()
{
	if (above_wario())
		substate() |= 1 << 6;
	else
		substate() &= ~(1 << 6);
}

// turns, swinging the hammer round
void Jamano::face_wario()
{
	if (state_duration()) {
		if (!count_down())
			return;
		hammer_frame(bosses_.doll_boy_hammer_range(), object_.current());
		frame_duration() = 0;
		object_.frameset_offset() = 0;
		return;
	}
	bool right = left_of_wario();
	if (right == static_cast<bool>(substate() & (1 << 7)))
		return;
	if (right)
		substate() |= 1 << 7;
	else
		substate() &= ~(1 << 7);
	set_frameset(right ? frames::FIGHTING_3 : frames::FIGHTING_2);
	state_duration() = 20;
	play_sfx(SFX_0BC);
}

// bounces round the room until he's back in the middle
void Jamano::hammerless()
{
	no_actions();
	if (state_duration()) {
		--state_duration();
	} else if (screen_x() == 0x58) {
		set_update(STOPPING);
		set_frameset(frames::HAMMERLESS);
		state_duration() = 40;
		play_sfx(SFX_0BD);
		return;
	}
	uint8_t s = state();
	bool left = s == OBJSTATE_5A;
	if (!left && s != OBJSTATE_5B)
		return;
	if (wall_ahead(!left)) {
		play_sfx(SFX_BUMP);
		state() = left ? 0x5b : 0x5a;
	} else {
		move(left ? LEFT : RIGHT);
	}
	uint8_t y_screen = screen_y();
	if (!(substate() & (1 << 6))) {
		if (y_screen >= 0x30) {
			move_up();
			return;
		}
		substate() |= 1 << 6;
		play_sfx(SFX_BUMP);
		move_down();
		return;
	}
	if (y_screen < 0x7c || !ground_below()) {
		move_down();
		return;
	}
	substate() &= ~OBJSUBFLAG_VDIR;
	play_sfx(SFX_BUMP);
	move_up();
}

bool Jamano::step(uint16_t then, uint16_t frameset)
{
	no_actions();
	if (!count_down())
		return false;
	set_update(then);
	set_frameset(frameset);
	state_duration() = 40;
	return true;
}

// the hat flies off
void Jamano::hat_loss()
{
	if (!step(HATLESS, frames::HAT_LOSS))
		return;
	var2() = 15;
	move_up_by_var2();
	create_object_at_offset(rom::OBJ_PARAMS_JAMANO_HAT);
}

void Jamano::hatless()
{
	no_actions();
	if (!count_down())
		return;
	set_update(FALLING);
	substate() &= 0xf0;
	var3() = 0;
	var2() = 0;
	play_sfx(SFX_0A3);
}

void Jamano::falling()
{
	no_actions();
	apply_y_movement(moves::FALLING);
}

// the hammer's frameset by the range, and the side it faces
void Jamano::hammer_frame(uint8_t range, ObjectSlot hammer)
{
	static const uint8_t LOWS[4][2] = {
		{0x37, 0xbc}, // 1
		{0x2e, 0xb3}, // 2
		{0x25, 0xaa}, // 3
		{0x1c, 0xa1}, // 4
	};
	if (range < 1 || range > 4)
		return;
	const bool flip = hammer.sub_state() & OBJSUBFLAG_HDIR;
	hammer.frameset_ptr() = static_cast<uint16_t>(0x5c00 | LOWS[range - 1][flip]);
}

// the active Jamano's hammer, unless it's turning
void Jamano::find_jamano()
{
	if (bosses_.jamano_skulls_out())
		return;
	ObjectSlot jamano = object_.active(JAMANO);
	if (jamano && !jamano.state_duration())
		hammer_frame(bosses_.doll_boy_hammer_range(), jamano);
}

void Jamano::range_changed(bool more, bool frame, uint16_t pals)
{
	uint8_t &range = bosses_.doll_boy_hammer_range();
	if (more)
		++range;
	else
		--range;
	if (frame)
		find_jamano();
	if (!pals) {
		black_out_bg_pals(8, 0);
		return;
	}
	set_bg_pals(pals, 8, 0);
}

// the hammer by the skulls out (jamano_circling_skulls): longer as they go, shorter as
// they're knocked back
void Jamano::hammer_range()
{
	uint8_t skulls = bosses_.jamano_circling_skulls();
	switch (static_cast<uint8_t>(bosses_.doll_boy_hammer_range())) {
	case 0:
		if (skulls == 0x01)
			range_changed(true, true, pals::HAMMER_RANGE);
		return;
	case 1:
		if (skulls == 0x02)
			range_changed(true, true, pals::HAMMER_RANGE_2);
		else if (!skulls)
			range_changed(false, false, pals::HAMMER_RANGE_3);
		return;
	case 2:
		if (skulls == 0x03)
			range_changed(true, true, pals::HAMMER_RANGE_4);
		else if (skulls == 0x01)
			range_changed(false, true, pals::HAMMER_RANGE);
		return;
	case 3:
		if (skulls == 0x04)
			range_changed(true, true, 0);
		else if (skulls == 0x02)
			range_changed(false, true, pals::HAMMER_RANGE_2);
		return;
	default:
		if (skulls == 0x03)
			range_changed(false, true, pals::HAMMER_RANGE_4);
		return;
	}
}

void JamanoHat::start()
{
	no_actions();
	if (!count_down())
		return;
	state_duration() = 60;
	var2() = 3;
	set_update(HAT_FLYING);
}

// off the screen, then the boss is beaten
void JamanoHat::flying()
{
	no_actions();
	if (flags() & OBJFLAG_ON_SCREEN) {
		move_up_by_var2();
		return;
	}
	if (!count_down())
		return;
	flags() = 0;
	set_block_object(0x06);
	bosses_.boss_state() = BOSS_DEFEATED;
	home::update_level_music(gb_);
	room_.is_boss_battle() = 0;
}

void HatPlatform::start()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_update(PLATFORM_UPDATE);
	set_sides(-6, 5);
	set_bottom(0);
	set_frameset(frames::START_2);
	state_duration() = 0;
	state() = 0;
	var1() = 1;
	var2() = 8;
	move_left_by_var2();
	var2() = 90;
	move_up_by_var2();
}

// sinks while stood on (var1 1), then rises back
void HatPlatform::update()
{
	one_way_platform();
	if (!(game_.global_counter() & 1))
		return;
	if (var1()) {
		if (++state_duration() == 0x30 || state()) {
			var1() = 0;
			state() = 0;
			return;
		}
		move(true);
		return;
	}
	if (count_down()) {
		var1() = 1;
		return;
	}
	move(false);
}

void HatPlatform::move(bool down)
{
	if (flags() & OBJFLAG_STEPPED) {
		flags() &= ~OBJFLAG_STEPPED;
		if (down) {
			move_wario_down(0x01);
			home::handle_downwards_floor_transition(gb_);
		} else {
			move_wario_up(0x01);
			home::handle_upwards_floor_transition(gb_);
		}
	}
	if (down)
		move_down();
	else
		move_up();
}

void Skull::spawner_start()
{
	set_update(SPAWNER_UPDATE);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	var2() = 8;
	move_left_by_var2();
	var2() = 20;
	move_up_by_var2();
	for (uint16_t params : {rom::OBJ_PARAMS_SKULL1, rom::OBJ_PARAMS_SKULL2, rom::OBJ_PARAMS_SKULL3, rom::OBJ_PARAMS_SKULL4}) {
		create_object_at_offset(params);
	}
	bosses_.jamano_active_skulls() = 0x0f; // JAMANO_SKULL1 | JAMANO_SKULL2 | JAMANO_SKULL3 | JAMANO_SKULL4
	bosses_.jamano_circling_skulls() = 0;
	bosses_.doll_boy_hammer_range() = 0;
	bosses_.jamano_skulls_out() = 0x01;
}

// respawns lost skulls (one a frame) while the fight's on
void Skull::spawner_update()
{
	static const uint16_t PARAMS[4] = {
		ADDR_ObjParams_Skull1, ADDR_ObjParams_Skull2, ADDR_ObjParams_Skull3, ADDR_ObjParams_Skull4,
	};
	no_actions();
	frame_duration() = 2;
	if (!fight_on(gb_)) {
		flags() = 0;
		set_block_object(0x07);
		return;
	}
	Jamano(gb_).hammer_range();
	uint8_t &skulls = bosses_.jamano_active_skulls();
	for (int i = 0; i < 4; i++) {
		if (skulls & (1 << i))
			continue;
		skulls |= 1 << i;
		create_object_at_offset(PARAMS[i]);
		return;
	}
}

void Skull::flicker()
{
	if (!fight_on(gb_)) {
		flags() = 0;
		return;
	}
	if (game_.global_counter() & 1)
		flags() &= ~(1 << 4);
	else
		flags() |= 1 << 4;
}

void Skull::start()
{
	flicker();
	no_actions();
	set_update(SKULL_WAITING);
}

void Skull::waiting()
{
	flicker();
	no_actions();
	frame_duration() = 2;
	if (!count_down())
		return;
	set_update(SKULL_DELAY);
}

void Skull::delay()
{
	flicker();
	no_actions();
	if (--var1())
		return;
	set_update(SKULL_FLYING_OUT);
	flags() |= OBJFLAG_PRIORITY;
}

// out to the screen edge on its side (skulls 3 and 4 right), bobbing
void Skull::flying_out()
{
	flicker();
	no_actions();
	uint8_t id = object_.id();
	bool right = id >= SKULL3;
	if (screen_x() == (right ? SCREEN_WIDTH_PX : 0x10)) {
		set_update(SKULL_AT_EDGE);
		state_duration() = 39;
		++bosses_.jamano_circling_skulls();
		return;
	}
	move(right ? RIGHT : LEFT);
	apply_y_movement((id & 1) ? moves::FLYING_OUT_ID : moves::FLYING_OUT_NOT_ID);
}

void Skull::at_edge()
{
	flicker();
	no_actions();
	if (state_duration()) {
		--state_duration();
		return;
	}
	if (object_.frameset_offset() != 0x02)
		return;
	flags() &= ~((1 << 7) | (1 << 4));
	set_update(SKULL_CIRCLING);
	set_frameset(frames::AT_EDGE);
}

// until Wario knocks it (states 4 and 5)
void Skull::circling()
{
	if (bosses_.jamano_skulls_out()) {
		no_actions();
		flicker();
		return;
	}
	flags() &= ~OBJFLAG_INVISIBLE;
	uint16_t then;
	if (state() == OBJSTATE_ATTACKED_LEFT_START)
		then = SKULL_KNOCKED_LEFT;
	else if (state() == OBJSTATE_ATTACKED_RIGHT_START)
		then = SKULL_KNOCKED_RIGHT;
	else
		return;
	set_update(then);
	var3() = 0;
	var2() = 1;
	set_frameset(frames::CIRCLING);
	state_duration() = 255;
	no_actions();
	play_sfx(SFX_017);
	--bosses_.jamano_circling_skulls();
}

void Skull::attacked(Side side)
{
	if (flags() & OBJFLAG_ON_SCREEN) {
		SharedStates(gb_).knocked(side, true);
		return;
	}
	fall();
}

// off the screen: frees its slot to respawn
void Skull::fall()
{
	no_actions();
	if (state_duration() == 247)
		play_sfx(SFX_0BF);
	if (!count_down())
		return;
	flags() = 0;
	uint8_t id = object_.id();
	uint8_t mask = id == SKULL1 ? 0xff ^ (1 << 0)
		: id == SKULL2 ? 0xff ^ (1 << 1)
		: id == SKULL3 ? 0xff ^ (1 << 2)
		: 0xff ^ (1 << 3);
	bosses_.jamano_active_skulls() &= mask;
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(JamanoFunc), [](GB *gb) { Jamano(gb).start(); }},
	{OBJECT_UPDATE(JamanoFunc__Func_54d7d), [](GB *gb) { Jamano(gb).reveal(); }},
	{OBJECT_UPDATE(JamanoFunc__Func_54daa), [](GB *gb) { Jamano(gb).starting(); }},
	{OBJECT_UPDATE(JamanoFunc__Func_54e0a), [](GB *gb) { Jamano(gb).idle(); }},
	{OBJECT_UPDATE(JamanoFunc__Func_54e10), [](GB *gb) { Jamano(gb).fighting(); }},
	{OBJECT_UPDATE(JamanoFunc__Func_54f9d), [](GB *gb) { Jamano(gb).hammerless(); }},
	{OBJECT_UPDATE(JamanoFunc__Func_5507b), [](GB *gb) { Jamano(gb).step(STOPPED, ADDR_Frameset_69c45); }},
	{OBJECT_UPDATE(JamanoFunc__Func_55097), [](GB *gb) { Jamano(gb).step(HAT_LOSS, ADDR_Frameset_69c4a); }},
	{OBJECT_UPDATE(JamanoFunc__Func_550b3), [](GB *gb) { Jamano(gb).hat_loss(); }},
	{OBJECT_UPDATE(JamanoFunc__Func_550db), [](GB *gb) { Jamano(gb).hatless(); }},
	{OBJECT_UPDATE(JamanoFunc__Func_550ff), [](GB *gb) { Jamano(gb).falling(); }},
	{OBJECT_UPDATE(JamanoHatFunc), [](GB *gb) { JamanoHat(gb).start(); }},
	{OBJECT_UPDATE(JamanoHatFunc__Func_55125), [](GB *gb) { JamanoHat(gb).flying(); }},
	{OBJECT_UPDATE(HatPlatformFunc), [](GB *gb) { HatPlatform(gb).start(); }},
	{OBJECT_UPDATE(HatPlatformFunc__Func_55194), [](GB *gb) { HatPlatform(gb).update(); }},
	{OBJECT_UPDATE(SkullSpawnerFunc), [](GB *gb) { Skull(gb).spawner_start(); }},
	{OBJECT_UPDATE(SkullSpawnerFunc__Func_5522c), [](GB *gb) { Skull(gb).spawner_update(); }},
	{OBJECT_UPDATE(SkullFunc), [](GB *gb) { Skull(gb).start(); }},
	{OBJECT_UPDATE(SkullFunc__Func_5529f), [](GB *gb) { Skull(gb).waiting(); }},
	{OBJECT_UPDATE(SkullFunc__Func_552ba), [](GB *gb) { Skull(gb).delay(); }},
	{OBJECT_UPDATE(SkullFunc__Func_552d4), [](GB *gb) { Skull(gb).flying_out(); }},
	{OBJECT_UPDATE(SkullFunc__Func_5531c), [](GB *gb) { Skull(gb).at_edge(); }},
	{OBJECT_UPDATE(SkullFunc__Func_55347), [](GB *gb) { Skull(gb).circling(); }},
	{OBJECT_UPDATE(SkullFunc__Func_55396), [](GB *gb) { Skull(gb).attacked(Skull::LEFT); }},
	{OBJECT_UPDATE(SkullFunc__Func_553a0), [](GB *gb) { Skull(gb).attacked(Skull::RIGHT); }},
};

} // namespace wl3::level
