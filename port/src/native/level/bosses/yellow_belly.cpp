// Yellow Belly (yellow_belly.asm), the boss swimming the room's water:
// its body floats up and down and shoots arrows at Wario; hit, it drops a
// pump that Wario can pump to blow the water down and leave it stranded.
// And its head (riding the body), the arrows (carrying the pump off), the
// pump and the platform. See object.hpp.
#include "../object.hpp"
#include "../../data/level/bosses/yellow_belly.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t YA(uint16_t offset) { return static_cast<uint16_t>(ADDR_YellowBellyArrowFunc + offset); }

class YellowBelly : public Object {
public:
	explicit YellowBelly(GB *gb) : Object(gb, rom::YELLOW_BELLY_BODY_FUNC_BANK) {}

	void start(); // YellowBellyBodyFunc
	void fade(uint16_t then, uint16_t sfx, uint16_t pals); // .Func_5139d / .Func_513bf / .Func_513d9
	void music_start(); // .Func_513fb
	void rising(); // .Func_51419
	void aim(); // .asm_51442
	void shooting(); // .Func_514a4
	void swim_on(); // .asm_514eb
	void stranded_start(); // .asm_5154e
	void stranded(); // .Func_51572
	void to_pump(); // .Func_515dd
	void swimming(); // .Func_51652
	void swim(); // .asm_5168e
	void sinking(); // .Func_5178c
	void hit(); // .asm_5179a
	void hurt(); // .Func_517ee
	void defeated(); // .Func_5184a

private:
	void copy_pals(uint16_t pals);
	void turn_frameset(uint16_t frameset);
	void frameset_62(uint16_t frameset);
	void flash(uint16_t pals); // .asm_51812 and the like: by the duration's low nibble
};

class YellowBellyHelper : public Object {
public:
	explicit YellowBellyHelper(GB *gb) : Object(gb, BANK_YellowBellyBodyFunc) {}

	void arrow(bool left); // YellowBellyArrowFunc / .Right
	void arrow_flying(bool left); // .Func_51a7d / .Func_51ad9
	void arrow_off(bool right); // .Func_51aaa / .Func_51b34
	void arrow_vanish(); // .Func_51b16
	void arrow_actions(); // .Func_51b4b
	void head(); // YellowBellyHeadFunc
	void head_update(); // .Func_51b7b
	void platform(); // YellowBellyPlatformFunc
	void platform_update(); // .Func_51c3f
	void platform_done(); // Func_51c62
	void platform_vanish(); // Func_51c77
	void pump(); // PumpFunc
	void pump_falling(); // .Func_518c6
	void pump_landed(); // .Func_51947

private:
	void pump_carried(); // .asm_51a1d
};

void stop_boss_music(GB *gb)
{
	stop_music2(gb);
	state::Bosses(gb).boss_state() = 0;
}

} // namespace

void YellowBelly::start()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(FADE_1);
	set_frameset(frames::START);
	state_duration() = 60;
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	substate() = (substate() & 0xf0) | 0x04;
	set_sides(-8, 7);
	set_bottom(10);
	bosses_.doll_boy_active_barrels() = 0;
	bosses_.yellow_belly_hit() = 0;
	bosses_.doll_boy_hammer_range() = 0;
	room_.is_boss_battle() = TRUE;
	stop_music2(gb_);
}

void YellowBelly::copy_pals(uint16_t pals)
{
	copy_and_apply_ob_pals(pals, screen_.ob_pals(4), 3, 4);
}

// the palettes fading in
void YellowBelly::fade(uint16_t then, uint16_t sfx, uint16_t pals)
{
	no_actions();
	if (!count_down())
		return;
	state_duration() = 30;
	set_update(then);
	if (sfx)
		play_sfx(sfx);
	copy_pals(pals);
}

void YellowBelly::music_start()
{
	no_actions();
	if (!count_down())
		return;
	state_duration() = 32;
	set_update(RISING);
	bosses_.boss_state() = BOSS_REGULAR;
	home::update_level_music(gb_);
}

void YellowBelly::rising()
{
	no_actions();
	if (!count_down()) {
		move_up_slowly();
		return;
	}
	state_duration() = static_cast<uint8_t>((random_byte(gb_) & 0x01) + 0x03);
	var1() = 0;
	var2() = 1;
	var3() = 0;
	set_update(SWIMMING);
	create_object_here(rom::OBJ_PARAMS_YELLOW_BELLY_HEAD);
}

void YellowBelly::turn_frameset(uint16_t frameset)
{
	set_frameset(frameset);
	var1() = 68;
	substate() ^= OBJSUBFLAG_VDIR | OBJSUBFLAG_HDIR;
}

void YellowBelly::frameset_62(uint16_t frameset)
{
	set_frameset(frameset);
	state_duration() = 98;
}

// faces Wario to shoot (VDIR: facing right)
void YellowBelly::aim()
{
	set_update(SHOOTING);
	bool vdir = substate() & OBJSUBFLAG_VDIR;
	if (bosses_.doll_boy_hammer_range()) {
		var1() = 0;
		frameset_62(vdir ? frames::AIM_VDIR : frames::AIM_NOT_VDIR);
		return;
	}
	uint16_t own = x();
	uint16_t wario = wario_.x();
	if (wario >= own) {
		if (vdir)
			frameset_62(frames::AIM_VDIR);
		else
			turn_frameset(frames::AIM);
	} else {
		if (!vdir)
			frameset_62(frames::AIM_NOT_VDIR);
		else
			turn_frameset(frames::AIM_2);
	}
}

// the arrow shot partway through
void YellowBelly::shooting()
{
	if (bosses_.yellow_belly_hit()) {
		hit();
		return;
	}
	bool vdir = substate() & OBJSUBFLAG_VDIR;
	if (var1()) {
		if (--var1())
			return;
		frameset_62(vdir ? frames::AIM_VDIR : frames::AIM_NOT_VDIR);
		return;
	}
	if (count_down()) {
		swim_on();
		return;
	}
	if (state_duration() != 47)
		return;
	play_sfx(SFX_07C);
	create_object_at_offset(vdir ? rom::OBJ_PARAMS_YELLOW_BELLY_ARROW_RIGHT : rom::OBJ_PARAMS_YELLOW_BELLY_ARROW_LEFT);
}

// back to swimming, or to the pump when it's down
void YellowBelly::swim_on()
{
	bool vdir;
	if (!bosses_.doll_boy_hammer_range()) {
		set_update(SWIMMING);
		flags() |= OBJFLAG_PRIORITY;
		state_duration() = static_cast<uint8_t>((random_byte(gb_) & 0x01) + 0x03);
		var2() = 1;
		var3() = 1;
		state() = 0;
		vdir = substate() & OBJSUBFLAG_VDIR;
		set_frameset(vdir ? frames::SWIM_ON_VDIR : frames::SWIM_ON_NOT_VDIR);
		return;
	}
	set_update(TO_PUMP);
	state_duration() = 3;
	var2() = 2;
	var3() = 2;
	state() = 0;
	vdir = substate() & OBJSUBFLAG_VDIR;
	set_frameset(vdir ? frames::SWIM_ON_VDIR_2 : frames::START);
}

// the water's gone: stranded
void YellowBelly::stranded_start()
{
	stop_sfx(gb_);
	bosses_.doll_boy_hammer_range() = 0x01;
	set_update(STRANDED);
	flags() &= ~OBJFLAG_PRIORITY;
	var1() = 166;
	set_frameset(frames::STRANDED_START);
}

void YellowBelly::stranded()
{
	no_actions();
	uint8_t count = var1();
	if (count == 0xa6) {
		play_sfx(SFX_VANISH);
		count = var1();
	} else if (count == 0x88) {
		play_sfx(SFX_0A9);
		count = var1();
	} else if (count == 0x25) {
		play_sfx(SFX_0A5);
		create_object_here(rom::OBJ_PARAMS_PUMP);
		count = var1();
	}
	if (count < 0x92 && screen_y() >= 0x39)
		move_up();
	if (!--var1()) {
		swim_on();
		return;
	}
	count = var1();
	if (count < 0x37)
		return;
	if (count == 0x37 || !(count & 0x0f)) {
		copy_pals(pals::STRANDED);
		return;
	}
	if ((count & 0x0f) == 0x08)
		copy_pals(pals::STRANDED_2);
}

// swims to the pump, $38 pixels away on its side, and aims from there
void YellowBelly::to_pump()
{
	if (wario_.transformation() == TRANSFORMATION_PUFFY_WARIO) {
		bosses_.doll_boy_hammer_range() = 0;
		swim_on();
		return;
	}
	if (bosses_.yellow_belly_hit()) {
		hit();
		return;
	}
	if (!bosses_.doll_boy_hammer_range()) {
		swim_on();
		return;
	}
	ObjectSlot pump_obj = object_.active(PUMP);
	if (!pump_obj)
		return;
	uint16_t pump_x = pump_obj.x() & 0xfffe;
	uint16_t at = x() & 0xfffe;
	at = static_cast<uint16_t>(facing_right() ? at + 0x38 : at - 0x38);
	if (pump_x == at) {
		aim();
		return;
	}
	var2() = 2;
	swim();
}

void YellowBelly::swimming()
{
	if (bosses_.doll_boy_active_barrels()) {
		no_actions();
		state() = 0;
		return;
	}
	if (bosses_.yellow_belly_hit()) {
		hit();
		return;
	}
	if (!var1() && var3() == 1 && screen_y() >= wario_.screen_y_pos()) {
		set_update(SINKING);
		return;
	}
	apply_y_movement_loop(moves::SWIMMING);
	swim();
}

// back and forth (bit 7) bobbing; hit, it turns away from Wario
void YellowBelly::swim()
{
	uint8_t s = state();
	if (s) {
		if (s == OBJSTATE_VANISH_TOUCH) {
			stranded_start();
			return;
		}
		state() = 0;
		uint8_t wario = static_cast<uint8_t>(wario_.screen_x_pos() + 0x2a);
		uint8_t own = static_cast<uint8_t>(screen_x() + 0x2a);
		if (substate() & 0x80 ? wario >= own : own >= wario)
			substate() ^= 0x80;
		var2() = 2;
	}
	if (var1()) {
		if (--var1())
			return;
		if (!(game_.global_counter() & 1) && state_duration() >= 2)
			--state_duration();
		bool vdir = substate() & OBJSUBFLAG_VDIR;
		if (bosses_.doll_boy_hammer_range() != 1) {
			set_frameset(vdir ? frames::SWIM_ON_VDIR : frames::SWIM_ON_NOT_VDIR);
		} else {
			play_sfx(SFX_101);
			set_frameset(vdir ? frames::SWIM_ON_VDIR_2 : frames::START);
		}
		return;
	}
	if (var3() == 1 && wario_.transformation() != TRANSFORMATION_PUFFY_WARIO && screen_y() < wario_.screen_y_pos()) {
		if (count_down()) {
			aim();
			return;
		}
		play_sfx(SFX_0A8);
	}
	bool right = substate() & 0x80;
	look_at(y() - 0x04, right ? x() + 0x18 : x() - 0x18);
	if (!solid()) {
		if (right)
			move_right_by_var2();
		else
			move_left_by_var2();
		return;
	}
	bool vdir = substate() & OBJSUBFLAG_VDIR;
	if (right ? vdir : !vdir)
		turn_frameset(right ? frames::AIM_2 : frames::AIM);
	else
		substate() ^= 0x80;
	var2() = 1;
}

void YellowBelly::sinking()
{
	no_actions();
	if (screen_x() >= 0xc8)
		return;
	move_down();
}

// hurt, or beaten on the last hit
void YellowBelly::hit()
{
	bosses_.yellow_belly_hit() = 0;
	set_update(HURT);
	decrement_boss_hits();
	if ((substate() & 0x0f) != 1) {
		set_frameset(frames::HIT);
		state_duration() = 100;
		var1() = 1;
		return;
	}
	set_update(DEFEATED);
	set_frameset(frames::HIT_2);
	state_duration() = 101;
	var1() = 255;
	set_interaction(OBJ_INTERACTION_0B);
	play_sfx(SFX_0A9);
	stop_music2(gb_);
}

// the palettes flashing by the duration
void YellowBelly::flash(uint16_t pals)
{
	uint8_t low = state_duration() & 0x0f;
	if (!low)
		copy_pals(pals::STRANDED);
	else if (low == 0x08)
		copy_pals(pals);
}

void YellowBelly::hurt()
{
	no_actions();
	if (state_duration()) {
		if (count_down()) {
			play_sfx(SFX_0B9);
			copy_pals(pals::STRANDED);
			return;
		}
		flash(pals::HURT);
		return;
	}
	if (object_.frameset_offset() != 0x10 || frame_duration())
		return;
	var1() = 0;
	swim_on();
	uint8_t hits = substate() & 0x0f;
	uint16_t oam;
	if (hits == 0x03)
		oam = sprites::HURT;
	else if (hits == 0x02)
		oam = sprites::HURT_2;
	else
		return;
	object_.current().oam_ptr() = oam;
}

// flashing, then gone, and the platform comes
void YellowBelly::defeated()
{
	if (state_duration()) {
		if (count_down()) {
			copy_pals(pals::STRANDED);
			return;
		}
		flash(pals::HURT);
		return;
	}
	if (object_.frameset_offset() == 0x14 && !frame_duration())
		play_sfx(SFX_0AA);
	if (object_.frameset_offset() != 0x20 || frame_duration())
		return;
	flags() = 0;
	ObjectSlot platform = object_.active(YELLOW_BELLY_PLATFORM);
	if (!platform)
		return;
	platform.state() = OBJSTATE_SPECIAL_3;
	YellowBellyHelper(gb_).platform_done();
}

void YellowBellyHelper::arrow(bool left)
{
	set_update(YA(left ? 0x18 : 0x74));
	if (bosses_.doll_boy_hammer_range()) {
		flags() |= OBJFLAG_GRABBED;
		var2() = 2;
	}
	arrow_flying(left);
}

// harmless unless above Wario and flying at him
void YellowBellyHelper::arrow_actions()
{
	if (screen_y() < wario_.screen_y_pos()) {
		bool before = screen_x() < wario_.screen_x_pos();
		if (facing_right() ? before : !before)
			return;
	}
	no_actions();
}

// down at an angle; hit back, up and off
void YellowBellyHelper::arrow_flying(bool left)
{
	arrow_actions();
	uint8_t s = state();
	if (s == OBJSTATE_28 || s == OBJSTATE_29) {
		set_update(YA(left ? 0x45 : 0xcf));
		var2() = 4;
		return;
	}
	if (s) {
		state_duration() = 30;
		set_update(code::ARROW_FLYING);
		stop_boss_music(gb_);
		return;
	}
	move_down_by_var2();
	if (!bosses_.doll_boy_hammer_range()) {
		if (left)
			move_left_by_var2();
		else
			move_right_by_var2();
	} else {
		if (left)
			move_left();
		else
			move_right();
	}
}

void YellowBellyHelper::arrow_off(bool right)
{
	no_actions();
	if (screen_y() < 0x40) {
		flags() = 0;
		return;
	}
	move_up_by_var2();
	move_fast(right ? RIGHT : LEFT);
}

void YellowBellyHelper::arrow_vanish()
{
	no_actions();
	if (!count_down())
		return;
	flags() = 0;
}

void YellowBellyHelper::head()
{
	flags() |= OBJFLAG_INVISIBLE;
	set_update(HEAD_UPDATE);
	head_update();
}

// rides the body, 8 pixels to its side
void YellowBellyHelper::head_update()
{
	if (wario_.transformation() == TRANSFORMATION_PUFFY_WARIO)
		no_actions();
	if (state()) {
		state() = 0;
		state_duration() = 30;
		bosses_.doll_boy_active_barrels() = 0x01;
		stop_boss_music(gb_);
	}
	if (state_duration() && !--state_duration())
		bosses_.doll_boy_active_barrels() = 0;
	ObjectSlot body = object_.active(YELLOW_BELLY_BODY);
	if (!body)
		return;
	uint16_t y_pos = static_cast<uint16_t>(body.y() + 0x10);
	object_.y() = y_pos;
	uint16_t body_x = body.x();
	uint8_t body_var1 = body.var1();
	if (body_var1) {
		if (body_var1 == 0xff) {
			flags() = 0;
			return;
		}
		no_actions();
	}
	uint16_t x_pos = static_cast<uint16_t>((body.sub_state() & OBJSUBFLAG_VDIR) ? body_x + 0x08 : body_x - 0x08);
	object_.x() = x_pos;
}

void YellowBellyHelper::platform()
{
	flags() = (flags() & ~OBJFLAG_INVISIBLE) | (1 << 3);
	set_update(PLATFORM_UPDATE);
	set_frameset(frames::PLATFORM);
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	set_sides(-8, 7);
	set_bottom(-10);
}

// once the boss is beaten ($2f): the battle's over
void YellowBellyHelper::platform_update()
{
	if (state() != OBJSTATE_SPECIAL_3)
		return;
	set_frameset(frames::PLATFORM_UPDATE);
	state_duration() = 90;
	set_update(code::PLATFORM_UPDATE);
	bosses_.boss_state() = BOSS_DEFEATED;
	home::update_level_music(gb_);
	room_.is_boss_battle() = 0;
	platform_done();
}

void YellowBellyHelper::platform_done()
{
	set_block_object(0x07);
}

void YellowBellyHelper::platform_vanish()
{
	if (!count_down())
		return;
	flags() = 0;
}

void YellowBellyHelper::pump()
{
	set_update(PUMP_FALLING);
	var1() = game_.global_counter();
	pump_falling();
}

// falls out of the boss, sliding a little (var1 bit 0: right)
void YellowBellyHelper::pump_falling()
{
	no_actions();
	apply_y_movement(moves::PUMP_FALLING);
	if (state_duration()) {
		--state_duration();
	} else {
		look_at(y(), x());
		if (landing_floor()) {
			stand_on_floor();
			set_frameset(frames::PUMP_FALLING);
			set_update(PUMP_LANDED);
			state() = 0;
			flags() &= ~OBJFLAG_PRIORITY;
			return;
		}
	}
	bool right = var1() & 1;
	look_at(y() - 0x04, right ? x() + 0x05 : x() - 0x06);
	if (solid())
		return;
	move_slowly(right ? RIGHT : LEFT);
}

// pushed about ($31); pumped ($0a), it blows the water away; an arrow
// carries it off
void YellowBellyHelper::pump_landed()
{
	uint8_t s = state();
	if (s == OBJSTATE_WALK) {
		if (count_down()) {
			state() = 0;
			return;
		}
		bool right = substate() & 0x80;
		look_at(y() - 0x04, right ? x() + 0x05 : x() - 0x06);
		bool blocked = solid();
		if (blocked) {
			if (right)
				substate() &= ~(1 << 7);
			else
				substate() |= 1 << 7;
		}
		apply_x_movement(right != blocked ? moves::PUMP_LANDED_LEFT : moves::PUMP_LANDED_RIGHT);
		return;
	}
	if (s == OBJSTATE_VANISH_TOUCH) {
		state() = OBJSTATE_3A;
		bosses_.yellow_belly_hit() = 0x3a;
		bosses_.doll_boy_hammer_range() = 0;
		set_frameset(frames::PUMP_LANDED);
		state_duration() = 29;
		var3() = 0;
		play_sfx(SFX_0BA);
		return;
	}
	if (s == OBJSTATE_3A) {
		no_actions();
		if (state_duration()) {
			--state_duration();
			return;
		}
		apply_y_movement(moves::PUMP_LANDED);
		return;
	}
	if (s == OBJSTATE_58) {
		pump_carried();
		return;
	}
	s &= 0xfe;
	if (!s)
		return;
	if (s == OBJSTATE_28) {
		state() = OBJSTATE_58;
		bosses_.doll_boy_hammer_range() = 0;
		pump_carried();
		return;
	}
	state() = OBJSTATE_WALK;
	face(left_of_wario() ? LEFT : RIGHT);
	var2() = 0;
	state_duration() = 60;
	flags() &= ~OBJFLAG_NO_COLLISION;
}

void YellowBellyHelper::pump_carried()
{
	no_actions();
	if (screen_y() < 0x48) {
		flags() = 0;
		return;
	}
	ObjectSlot arrow = object_.active(YELLOW_BELLY_ARROW_LEFT);
	if (!arrow)
		return;
	uint16_t y_pos = static_cast<uint16_t>(arrow.y() + 0x08);
	object_.y() = y_pos;
	object_.x() = arrow.x();
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(YellowBellyBodyFunc), [](GB *gb) { YellowBelly(gb).start(); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_5139d), [](GB *gb) { YellowBelly(gb).fade(FADE_2, SFX_0CA, ADDR_Pals_51c81); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_513bf), [](GB *gb) { YellowBelly(gb).fade(FADE_3, 0, ADDR_Pals_51c99); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_513d9), [](GB *gb) { YellowBelly(gb).fade(MUSIC_START, 0, ADDR_Pals_51cb1); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_513fb), [](GB *gb) { YellowBelly(gb).music_start(); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_51419), [](GB *gb) { YellowBelly(gb).rising(); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_514a4), [](GB *gb) { YellowBelly(gb).shooting(); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_51572), [](GB *gb) { YellowBelly(gb).stranded(); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_515dd), [](GB *gb) { YellowBelly(gb).to_pump(); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_51652), [](GB *gb) { YellowBelly(gb).swimming(); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_5178c), [](GB *gb) { YellowBelly(gb).sinking(); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_517ee), [](GB *gb) { YellowBelly(gb).hurt(); }},
	{OBJECT_UPDATE(YellowBellyBodyFunc__Func_5184a), [](GB *gb) { YellowBelly(gb).defeated(); }},
	{OBJECT_UPDATE(YellowBellyArrowFunc), [](GB *gb) { YellowBellyHelper(gb).arrow(true); }},
	{OBJECT_UPDATE(YellowBellyArrowFunc__Right), [](GB *gb) { YellowBellyHelper(gb).arrow(false); }},
	{OBJECT_UPDATE(YellowBellyArrowFunc__Func_51a7d), [](GB *gb) { YellowBellyHelper(gb).arrow_flying(true); }},
	{OBJECT_UPDATE(YellowBellyArrowFunc__Func_51ad9), [](GB *gb) { YellowBellyHelper(gb).arrow_flying(false); }},
	{OBJECT_UPDATE(YellowBellyArrowFunc__Func_51aaa), [](GB *gb) { YellowBellyHelper(gb).arrow_off(true); }},
	{OBJECT_UPDATE(YellowBellyArrowFunc__Func_51b34), [](GB *gb) { YellowBellyHelper(gb).arrow_off(false); }},
	{OBJECT_UPDATE(YellowBellyArrowFunc__Func_51b16), [](GB *gb) { YellowBellyHelper(gb).arrow_vanish(); }},
	{OBJECT_UPDATE(YellowBellyHeadFunc), [](GB *gb) { YellowBellyHelper(gb).head(); }},
	{OBJECT_UPDATE(YellowBellyHeadFunc__Func_51b7b), [](GB *gb) { YellowBellyHelper(gb).head_update(); }},
	{OBJECT_UPDATE(YellowBellyPlatformFunc), [](GB *gb) { YellowBellyHelper(gb).platform(); }},
	{OBJECT_UPDATE(YellowBellyPlatformFunc__Func_51c3f), [](GB *gb) { YellowBellyHelper(gb).platform_update(); }},
	{OBJECT_UPDATE(Func_51c77), [](GB *gb) { YellowBellyHelper(gb).platform_vanish(); }},
	{OBJECT_UPDATE(PumpFunc), [](GB *gb) { YellowBellyHelper(gb).pump(); }},
	{OBJECT_UPDATE(PumpFunc__Func_518c6), [](GB *gb) { YellowBellyHelper(gb).pump_falling(); }},
	{OBJECT_UPDATE(PumpFunc__Func_51947), [](GB *gb) { YellowBellyHelper(gb).pump_landed(); }},
};

} // namespace wl3::level
