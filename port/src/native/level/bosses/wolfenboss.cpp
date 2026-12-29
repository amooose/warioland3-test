// Wolfenboss (wolfenboss.asm): a whisp rises out of the floor into smoke
// and the boss comes out of it, flying back and forth over Wario and
// attacking with magic spirals and igaguri (chestnuts that hatch kuri);
// a kuri thrown back up at him hurts him. And the magic spiral, the
// platform he leaves (opening when he's beaten), the kuri and the igaguri.
// See object.hpp.
#include "../object_engine/shared_states.hpp"
#include "../../data/level/bosses/wolfenboss.hpp"

namespace wl3::level {

namespace {

constexpr uint8_t SPIRAL_ATTACK_DURATION = 103;
constexpr uint8_t IGAGURI_ATTACK_DURATION = 72;

class Wolfenboss : public SharedStates {
public:
	explicit Wolfenboss(GB *gb) : SharedStates(gb, BANK_WolfenbossFunc) {}

	void start(); // WolfenbossFunc
	void whisp_waiting(); // .WhispWaiting
	void whisp_rising(); // .WhispRising
	void smoke_entrance(); // .SmokeEntrance
	void emerge_from_smoke(); // .EmergeFromSmoke
	void start_wait(); // .StartWait
	void smoke_exit(); // .SmokeExit
	void disappear(); // .Disappear
	void main(); // .Main
	void defeat_fall(); // .DefeatFall

private:
	uint16_t facing(uint16_t left, uint16_t right) { return facing_right() ? right : left; }
	void start_movement();
	void start_attack(uint16_t frameset);
	void start_turning(uint16_t frameset);
	void wait_then_start_movement();
	void do_movement();
	void defeated();
};

class WolfenbossHelper : public SharedStates {
public:
	explicit WolfenbossHelper(GB *gb) : SharedStates(gb, BANK_WolfenbossFunc) {}

	void spiral(); // MagicSpiralFunc
	void spiral_grow(); // .Grow
	void spiral_move(); // .Move
	void spiral_disappear(); // .Disappear
	void platform(); // WolfenbossPlatformFunc
	void platform_wait_open(); // .WaitOpen
	void platform_open(); // .Open
	void platform_disappear(); // .Disappear
	void platform_done(); // Func_56326
	void kuri(); // KuriFunc
	void kuri_landed(); // .Landed
	void kuri_launched(); // .Launched
	void igaguri(); // IgaguriFunc
	void igaguri_fall(); // .Fall
	void igaguri_bounce(); // .Bounce
	void igaguri_hatch(); // .Hatch

private:
	void spiral_reflect(uint8_t &sub);
	void spiral_vanish();
	void kuri_vanish();
	void igaguri_move_x();
	void igaguri_skip_bounce();
	bool landed();
	void ground_shake();
};

} // namespace

void Wolfenboss::start()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(WHISP_WAITING);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	substate() = (substate() & OBJSUBFLAGS_MASK) | (3 + 1);
	set_sides(-3, 2);
	set_bottom(1);
	set_frameset(frames::START);
	state_duration() = 20;
	var2() = 0;
	bosses_.wolfenboss_next_attack() = 0;
	bosses_.wolfenboss_igaguri_or_kuri_active() = 0;
	bosses_.wolfenboss_remaining_hits() = 3 + 1;
	bosses_.wolfenboss_consecutive_spirals() = 2;
}

void Wolfenboss::whisp_waiting()
{
	no_actions();
	if (!(flags() & OBJFLAG_ON_SCREEN))
		return;
	if (!count_down()) {
		apply_x_movement_loop(moves::WHISP_WAITING);
		return;
	}
	set_update(WHISP_RISING);
	set_frameset(frames::WHISP_WAITING);
	state_duration() = 64;
	room_.is_boss_battle() = TRUE;
	stop_music2(gb_);
}

void Wolfenboss::whisp_rising()
{
	no_actions();
	if (!count_down()) {
		move_up();
		return;
	}
	set_update(SMOKE_ENTRANCE);
	set_frameset(frames::WHISP_RISING);
	state_duration() = 19;
	play_sfx(SFX_0AA);
}

void Wolfenboss::smoke_entrance()
{
	no_actions();
	if (!count_down())
		return;
	set_update(EMERGE_FROM_SMOKE);
	object_.current().frameset_ptr() = frames::SMOKE_ENTRANCE;
	frame_duration() = 0;
	object_.frameset_offset() = 2;
	set_box(-8, 12, -8, 7);
	bosses_.boss_state() = BOSS_REGULAR;
	home::update_level_music(gb_);
}

void Wolfenboss::emerge_from_smoke()
{
	no_actions();
	if (frame()) {
		move_up_slowly();
		return;
	}
	set_frameset(frames::EMERGE_FROM_SMOKE);
	state_duration() = 40;
	var1() = 0;
	var2() = 0;
	set_update(START_WAIT);
}

void Wolfenboss::start_wait()
{
	no_actions();
	if (!count_down())
		return;
	var1() = 0;
	var3() = 0;
	set_update(MAIN);
	set_frameset(frames::START_WAIT);
}

void Wolfenboss::smoke_exit()
{
	no_actions();
	if (!count_down())
		return;
	flags() = 0;
}

void Wolfenboss::disappear()
{
	no_actions();
	if (!count_down())
		return;
	set_frameset(frames::WHISP_RISING);
	state_duration() = 14;
	set_update(SMOKE_EXIT);
	play_sfx(SFX_0AA);
}

void Wolfenboss::start_movement()
{
	var1() = 0;
	set_frameset(facing_right() ? frames::START_MOVEMENT_RIGHT : frames::START_WAIT);
}

// a spiral, or an igaguri when there are none about and he's thrown his
// first two spirals
void Wolfenboss::start_attack(uint16_t frameset)
{
	set_frameset(frameset);
	bool spiral;
	uint8_t spirals = bosses_.wolfenboss_consecutive_spirals();
	if (spirals) {
		bosses_.wolfenboss_consecutive_spirals() = static_cast<uint8_t>(spirals - 1);
		spiral = true;
	} else {
		spiral = bosses_.wolfenboss_igaguri_or_kuri_active();
	}
	if (!spiral)
		bosses_.wolfenboss_igaguri_or_kuri_active() = TRUE;
	state_duration() = spiral ? SPIRAL_ATTACK_DURATION : IGAGURI_ATTACK_DURATION;
	var1() = 1;
	bosses_.wolfenboss_next_attack() = spiral ? 0x00 : 0x01;
}

void Wolfenboss::start_turning(uint16_t frameset)
{
	set_frameset(frameset);
	state_duration() = 27;
	var1() = 3;
}

void Wolfenboss::defeated()
{
	set_update(DEFEAT_FALL);
	substate() &= OBJSUBFLAG_HDIR;
	var3() = 0;
	flags() |= OBJFLAG_PRIORITY;
	stop_music2(gb_);
	set_frameset(frames::DEFEATED);
}

void Wolfenboss::wait_then_start_movement()
{
	if (--state_duration())
		return;
	start_movement();
}

// to the wall, attacking when he's passed over Wario (at a global counter
// of 0)
void Wolfenboss::do_movement()
{
	if (!(game_.global_counter() & 0x1f))
		play_sfx(SFX_0C3);
	apply_y_movement_loop(moves::MOVEMENT);
	bool right = facing_right();
	if (!game_.global_counter()) {
		bool passed = right ? wario_.screen_x_pos() >= screen_x() : screen_x() >= wario_.screen_x_pos();
		if (passed) {
			start_attack(right ? frames::MOVEMENT_RIGHT : frames::MOVEMENT_LEFT);
			return;
		}
		var2() = 1;
	} else if (screen_x() != (right ? 0x98 : 0x18)) {
		move_slowly(right ? RIGHT : LEFT);
		return;
	}
	start_turning(right ? frames::MOVEMENT_RIGHT_2 : frames::MOVEMENT_LEFT_2);
}

// the fight: hurt (state 8 or 9), then the move (var1)
void Wolfenboss::main()
{
	no_actions();
	if (wario_.transformation()) {
		set_frameset(facing_right() ? frames::MAIN_RIGHT : frames::SMOKE_ENTRANCE);
		state_duration() = 70; // WOLFENBOSS_DISAPPEAR_DELAY
		set_update(DISAPPEAR);
		bosses_.boss_state() = 0;
		return;
	}
	uint8_t s = state() & 0xfe;
	if (s) {
		if (s == OBJSTATE_WOBBLE_LEFT_START) {
			state() = OBJSTATE_WOBBLE_LEFT;
			set_frameset(facing(frames::MAIN_LEFT, frames::MAIN_RIGHT_2));
			state_duration() = 60; // WOLFENBOSS_HURT_DURATION
			if ((substate() & 0x0f) == 1)
				return;
			--substate();
			--bosses_.wolfenboss_remaining_hits();
			return;
		}
		if (s == OBJSTATE_WOBBLE_LEFT) {
			if (count_down()) {
				state_duration() = 40; // WOLFENBOSS_AFTER_HURT_DELAY
				var1() = 4;
				flags() &= ~OBJFLAG_NO_COLLISION;
				state() = 0;
				set_frameset(facing_right() ? frames::MAIN_RIGHT : frames::SMOKE_ENTRANCE);
				return;
			}
			uint8_t duration = state_duration();
			if (duration < 41)
				move_down_slowly();
			else if (duration == 41)
				play_sfx(SFX_0A9);
			return;
		}
		state() = 0;
	}
	switch (var1()) {
	case 0:
		do_movement();
		return;
	case 1: { // the attack thrown 16 frames in
		uint8_t next = bosses_.wolfenboss_next_attack();
		uint8_t at = next ? IGAGURI_ATTACK_DURATION - 16 : SPIRAL_ATTACK_DURATION - 16;
		if (state_duration() == at) {
			--state_duration();
			bool igaguri = next == 1;
			if (facing_right())
				create_object_at_offset(igaguri ? rom::OBJ_PARAMS_IGAGURI_RIGHT : rom::OBJ_PARAMS_MAGIC_SPIRAL_RIGHT);
			else
				create_object_at_offset(igaguri ? rom::OBJ_PARAMS_IGAGURI_LEFT : rom::OBJ_PARAMS_MAGIC_SPIRAL_LEFT);
			return;
		}
		if (!count_down())
			return;
		state_duration() = 19; // WOLFENBOSS_AFTER_ATTACK_DELAY
		var1() = 2;
		set_frameset(facing_right() ? frames::MAIN_RIGHT_3 : frames::MAIN_LEFT_2);
		return;
	}
	case 2:
		wait_then_start_movement();
		return;
	case 3: // turning, then the attack he turned back for
		apply_y_movement_loop(moves::MOVEMENT);
		if (!count_down())
			return;
		turn_round();
		if (!var2()) {
			start_movement();
			return;
		}
		var2() = 0;
		start_attack(facing_right() ? frames::MOVEMENT_RIGHT : frames::MOVEMENT_LEFT);
		return;
	case 4: { // after hurt: rises; beaten on the last hit
		move_up_slowly();
		if (object_.frameset_offset() == 0x4 && !frame_duration() && (substate() & 0x0f) == 1) {
			defeated();
			return;
		}
		wait_then_start_movement();
		return;
	}
	default:
		return;
	}
}

// then the platform opens
void Wolfenboss::defeat_fall()
{
	no_actions();
	if (screen_y() < 0xc0) {
		if (var3() == 43)
			play_sfx(SFX_0A3);
		apply_y_movement(moves::DEFEAT_FALL);
		return;
	}
	bosses_.boss_state() = BOSS_DEFEATED;
	home::update_level_music(gb_);
	room_.is_boss_battle() = 0;
	WolfenbossHelper(gb_).platform_done();
	if (ObjectSlot platform = object_.active(WOLFENBOSS_PLATFORM))
		platform.state() = OBJSTATE_SPECIAL_3;
}

void WolfenbossHelper::spiral()
{
	flags() |= OBJFLAG_NO_COLLISION;
	set_update(SPIRAL_GROW);
	play_sfx(SFX_0C2);
	spiral_grow();
}

void WolfenbossHelper::spiral_grow()
{
	no_actions();
	if (count_down()) {
		state_duration() = 8;
		set_update(SPIRAL_MOVE);
		return;
	}
	uint8_t duration = state_duration();
	if (duration == 69)
		set_frameset(frames::SPIRAL_GROW);
	else if (duration == 38)
		set_frameset(frames::SPIRAL_GROW_2);
}

void WolfenbossHelper::spiral_vanish()
{
	set_frameset(frames::SPIRAL_VANISH);
	state_duration() = 27;
	set_update(SPIRAL_DISAPPEAR);
	no_actions();
}

// a bounce off the screen's edges, counted down in the substate
void WolfenbossHelper::spiral_reflect(uint8_t &sub)
{
	if (!(--sub & 0x0f))
		spiral_vanish();
}

// diagonally, bouncing off the screen's edges
void WolfenbossHelper::spiral_move()
{
	if (state_duration() && !--state_duration())
		play_sfx(SFX_07C);
	if (wario_.transformation()) {
		spiral_vanish();
		return;
	}
	if (bosses_.wolfenboss_remaining_hits() == 1) {
		flags() = 0;
		return;
	}
	if (!(substate() & OBJSUBFLAG_VDIR)) {
		if (screen_y() < 24) {
			substate() |= OBJSUBFLAG_VDIR;
			spiral_reflect(substate());
		} else {
			move_up();
		}
	} else {
		if (screen_y() >= SCREEN_HEIGHT_PX) {
			substate() &= ~OBJSUBFLAG_VDIR;
			spiral_reflect(substate());
		} else {
			move_down();
		}
	}
	uint8_t &sub = substate();
	if (!(sub & OBJSUBFLAG_HDIR)) {
		if (screen_x() >= 16) {
			move_left();
			return;
		}
		sub |= OBJSUBFLAG_HDIR;
	} else {
		if (screen_x() < SCREEN_WIDTH_PX) {
			move_right();
			return;
		}
		sub &= ~OBJSUBFLAG_HDIR;
	}
	spiral_reflect(sub);
}

void WolfenbossHelper::spiral_disappear()
{
	no_actions();
	if (!count_down())
		return;
	flags() = 0;
}

void WolfenbossHelper::platform()
{
	flags() = (flags() & ~OBJFLAG_INVISIBLE) | OBJFLAG_NO_COLLISION;
	set_update(PLATFORM_WAIT_OPEN);
	set_frameset(frames::PLATFORM);
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	set_sides(-8, 7);
	set_bottom(8);
}

// until the boss is beaten (state $2f)
void WolfenbossHelper::platform_wait_open()
{
	frame_duration() = 2;
	if (state() != OBJSTATE_SPECIAL_3)
		return;
	set_update(PLATFORM_OPEN);
	state_duration() = 80;
}

void WolfenbossHelper::platform_open()
{
	if (!count_down())
		return;
	var2() = 2;
	var3() = 0;
	set_update(PLATFORM_DISAPPEAR);
}

void WolfenbossHelper::platform_disappear()
{
	if (flags() & OBJFLAG_ON_SCREEN) {
		fly_in_arc(RIGHT, true);
		return;
	}
	platform_done();
}

void WolfenbossHelper::platform_done()
{
	flags() = 0;
	set_block_object(0x07);
}

// out of the igaguri, down to the floor, then walking away from Wario
void WolfenbossHelper::kuri()
{
	no_actions();
	apply_y_movement(moves::KURI_2);
	look_at(y(), x());
	if (!landing_floor())
		return;
	stand_on_floor();
	set_update(KURI_LANDED);
	face(left_of_wario() ? LEFT : RIGHT);
}

void WolfenbossHelper::kuri_vanish()
{
	--bosses_.wolfenboss_igaguri_or_kuri_active();
	vanish(true);
}

// back and forth over the floor; bumped, it turns; attacked, it's
// launched up
void WolfenbossHelper::kuri_landed()
{
	if (wario_.transformation())
		no_actions();
	uint8_t s = state();
	if (s) {
		bool turn;
		if (s == OBJSTATE_BUMP_LEFT_START) {
			turn = !(substate() & OBJSUBFLAG_HDIR);
		} else if (s == OBJSTATE_BUMP_RIGHT_START) {
			turn = substate() & OBJSUBFLAG_HDIR;
		} else if (s == OBJSTATE_VANISH_TOUCH) {
			kuri_vanish();
			return;
		} else if (s == OBJSTATE_ATTACKED_LEFT_START || s == OBJSTATE_ATTACKED_RIGHT_START) {
			face(s == OBJSTATE_ATTACKED_LEFT_START ? RIGHT : LEFT);
			state() = 0;
			flags() |= OBJFLAG_GRABBED;
			var2() = 3;
			set_update(KURI_LAUNCHED);
			set_frameset(frames::KURI_LANDED);
			return;
		} else {
			turn = true;
		}
		if (turn)
			turn_round();
		state() = 0;
	}
	if (!(flags() & OBJFLAG_ON_SCREEN)) {
		flags() = 0;
		return;
	}
	if (!wario_.transformation() && !(game_.global_counter() & 0x07))
		play_sfx(SFX_06A);
	if (!facing_right()) {
		if (screen_x() >= 0x10) {
			move_left();
			return;
		}
		face(RIGHT);
	} else {
		if (screen_x() < SCREEN_WIDTH_PX) {
			move_right();
			return;
		}
		face(LEFT);
	}
}

// up at the boss, bouncing off the screen's sides
void WolfenbossHelper::kuri_launched()
{
	no_actions();
	if ((state() & 0xfe) == 0x28) {
		kuri_vanish();
		return;
	}
	move_up_fast();
	if (!(flags() & OBJFLAG_ON_SCREEN)) {
		flags() = 0;
		--bosses_.wolfenboss_igaguri_or_kuri_active();
		return;
	}
	if (!facing_right()) {
		if (screen_x() >= 0x10) {
			move_left_by_var2();
			return;
		}
		face(RIGHT);
	} else {
		if (screen_x() < SCREEN_WIDTH_PX) {
			move_right_by_var2();
			return;
		}
		face(LEFT);
	}
	if (screen_y() < 0x11)
		return;
	play_sfx(SFX_01A);
}

void WolfenbossHelper::igaguri()
{
	if (!(game_.global_counter() & 0x07))
		play_sfx(SFX_06B);
	no_actions();
	if (!count_down()) {
		uint8_t duration = state_duration();
		if (duration == 43)
			set_frameset(frames::IGAGURI);
		else if (duration == 24)
			set_frameset(frames::IGAGURI_2);
		return;
	}
	set_update(IGAGURI_FALL);
	set_frameset(frames::IGAGURI_2);
	state_duration() = 40;
	var1() = 3;
	if (bosses_.wolfenboss_remaining_hits() >= 2 + 1) {
		play_sfx(SFX_101);
		var2() = 2;
	} else {
		play_sfx(SFX_067);
		var2() = 1;
	}
	var3() = 0;
}

void WolfenbossHelper::igaguri_move_x()
{
	if (!facing_right()) {
		if (screen_x() >= 0x10) {
			move_left_by_var2();
			return;
		}
		face(RIGHT);
	} else {
		if (screen_x() < SCREEN_WIDTH_PX) {
			move_right_by_var2();
			return;
		}
		face(LEFT);
	}
}

void WolfenbossHelper::igaguri_skip_bounce()
{
	set_update(IGAGURI_HATCH);
	var1() = 0;
}

// on the floor: hYPos into the position
bool WolfenbossHelper::landed()
{
	look_at(y(), x());
	if (!landing_floor())
		return false;
	stand_on_floor();
	return true;
}

void WolfenbossHelper::ground_shake()
{
	play_sfx(SFX_061);
	Object::ground_shake(24);
}

// straight down early in the fight, else in an arc towards Wario, then
// bouncing
void WolfenbossHelper::igaguri_fall()
{
	if (wario_.transformation())
		no_actions();
	frame_duration() = 2;
	if (bosses_.wolfenboss_remaining_hits() >= 2 + 1) {
		object_.y().lo() += 0x4;
		if (object_.y().lo() < 0x4)
			++object_.y().hi();
	} else {
		apply_y_movement(moves::IGAGURI_FALL);
	}
	if (!landed()) {
		igaguri_move_x();
		return;
	}
	ground_shake();
	if (bosses_.wolfenboss_remaining_hits() >= 2 + 1) {
		igaguri_skip_bounce();
		return;
	}
	face(wario_side());
	var3() = 0;
	set_update(IGAGURI_BOUNCE);
}

void WolfenbossHelper::igaguri_bounce()
{
	if (wario_.transformation())
		no_actions();
	frame_duration() = 2;
	apply_y_movement(moves::IGAGURI_BOUNCE);
	if (!landed()) {
		igaguri_move_x();
		return;
	}
	if (!--var1()) {
		igaguri_skip_bounce();
		return;
	}
	var3() = 0;
	ground_shake();
}

// cracks open, and a kuri comes out
void WolfenbossHelper::igaguri_hatch()
{
	if (wario_.transformation())
		no_actions();
	switch (var1()) {
	case 0:
		frame_duration() = 2;
		if (!count_down())
			return;
		state_duration() = 60;
		++var1();
		return;
	case 1:
		if (!(game_.global_counter() & 0x1f))
			play_sfx(SFX_0C5);
		if (!count_down())
			return;
		state_duration() = 14;
		++var1();
		set_frameset(frames::IGAGURI_HATCH);
		return;
	case 2:
		if (count_down()) {
			flags() = 0;
			return;
		}
		if (state_duration() != 5)
			return;
		play_sfx(SFX_0C4);
		create_object_here(rom::OBJ_PARAMS_KURI);
		return;
	default:
		return;
	}
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(WolfenbossFunc), [](GB *gb) { Wolfenboss(gb).start(); }},
	{OBJECT_UPDATE(WolfenbossFunc__WhispWaiting), [](GB *gb) { Wolfenboss(gb).whisp_waiting(); }},
	{OBJECT_UPDATE(WolfenbossFunc__WhispRising), [](GB *gb) { Wolfenboss(gb).whisp_rising(); }},
	{OBJECT_UPDATE(WolfenbossFunc__SmokeEntrance), [](GB *gb) { Wolfenboss(gb).smoke_entrance(); }},
	{OBJECT_UPDATE(WolfenbossFunc__EmergeFromSmoke), [](GB *gb) { Wolfenboss(gb).emerge_from_smoke(); }},
	{OBJECT_UPDATE(WolfenbossFunc__StartWait), [](GB *gb) { Wolfenboss(gb).start_wait(); }},
	{OBJECT_UPDATE(WolfenbossFunc__SmokeExit), [](GB *gb) { Wolfenboss(gb).smoke_exit(); }},
	{OBJECT_UPDATE(WolfenbossFunc__Disappear), [](GB *gb) { Wolfenboss(gb).disappear(); }},
	{OBJECT_UPDATE(WolfenbossFunc__Main), [](GB *gb) { Wolfenboss(gb).main(); }},
	{OBJECT_UPDATE(WolfenbossFunc__DefeatFall), [](GB *gb) { Wolfenboss(gb).defeat_fall(); }},
	{OBJECT_UPDATE(MagicSpiralFunc), [](GB *gb) { WolfenbossHelper(gb).spiral(); }},
	{OBJECT_UPDATE(MagicSpiralFunc__Grow), [](GB *gb) { WolfenbossHelper(gb).spiral_grow(); }},
	{OBJECT_UPDATE(MagicSpiralFunc__Move), [](GB *gb) { WolfenbossHelper(gb).spiral_move(); }},
	{OBJECT_UPDATE(MagicSpiralFunc__Disappear), [](GB *gb) { WolfenbossHelper(gb).spiral_disappear(); }},
	{OBJECT_UPDATE(WolfenbossPlatformFunc), [](GB *gb) { WolfenbossHelper(gb).platform(); }},
	{OBJECT_UPDATE(WolfenbossPlatformFunc__WaitOpen), [](GB *gb) { WolfenbossHelper(gb).platform_wait_open(); }},
	{OBJECT_UPDATE(WolfenbossPlatformFunc__Open), [](GB *gb) { WolfenbossHelper(gb).platform_open(); }},
	{OBJECT_UPDATE(WolfenbossPlatformFunc__Disappear), [](GB *gb) { WolfenbossHelper(gb).platform_disappear(); }},
	{OBJECT_UPDATE(KuriFunc), [](GB *gb) { WolfenbossHelper(gb).kuri(); }},
	{OBJECT_UPDATE(KuriFunc__Landed), [](GB *gb) { WolfenbossHelper(gb).kuri_landed(); }},
	{OBJECT_UPDATE(KuriFunc__Launched), [](GB *gb) { WolfenbossHelper(gb).kuri_launched(); }},
	{OBJECT_UPDATE(IgaguriFunc), [](GB *gb) { WolfenbossHelper(gb).igaguri(); }},
	{OBJECT_UPDATE(IgaguriFunc__Fall), [](GB *gb) { WolfenbossHelper(gb).igaguri_fall(); }},
	{OBJECT_UPDATE(IgaguriFunc__Bounce), [](GB *gb) { WolfenbossHelper(gb).igaguri_bounce(); }},
	{OBJECT_UPDATE(IgaguriFunc__Hatch), [](GB *gb) { WolfenbossHelper(gb).igaguri_hatch(); }},
};

} // namespace wl3::level
