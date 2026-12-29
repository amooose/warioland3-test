// Hidden Figure (hidden_figure.asm): the final boss. The body picks its
// attacks (shaking the screen, slamming and sweeping with its hands,
// grabbing Wario), its face shows where Wario is and is hit by the hands
// Wario throws at it, and the hands fight and can be stunned, carried and
// thrown. The body keeps the battle's state in the hidden_figure_ fields. See
// object.hpp.
#include "../object_engine/shared_states.hpp"
#include "../../data/level/bosses/hidden_figure.hpp"

namespace wl3::level {

namespace {

// Its phases (var1)
enum Phase : uint8_t { P_WAIT, P_PICK, P_LEFT_START, P_LEFT, P_RIGHT_START, P_RIGHT, P_SHAKE_START, P_SHAKE, P_RELEASE, P_LEFT_WAIT, P_RIGHT_WAIT };

class HiddenFigure : public SharedStates {
public:
	explicit HiddenFigure(GB *gb) : SharedStates(gb, BANK_HiddenFigureFunc) {}

	void start(); // HiddenFigureFunc
	void wait_start(); // .Func_4cb9e
	void main(); // .Func_4cbc4
	void run(uint8_t phase);
	void defeated(); // .Func_4cdbc
	void crumble(); // .Func_4ce01

	void face(); // HiddenFigureFaceFunc
	void face_laugh_start(); // Func_4ce39
	void face_hurt(); // .Func_4cf13
	void face_defeated(); // .Func_4cf3f
	void face_laugh(); // .Func_4cf55

	void hand_start(bool right); // HiddenFigureLeftHandFunc, HiddenFigureRightHandFunc
	void hand_rest(bool right); // .Func_4d0c7, .Func_4d3c8
	void hand_sting(bool right); // .Func_4d164, .Func_4d465
	void hand_back(bool right); // .Func_4d19e, .Func_4d49f
	void left_slam(); // .Func_4d1b1
	void right_slam(); // .Func_4d4b2
	void hand_sweep(bool right); // .Func_4d2c8, .Func_4d571
	void hand_hold() { no_actions(); } // .Func_4d379, .Func_4d622
	void hand_defeated(bool right); // .Func_4d37f, .Func_4d628
	void left_rise(); // .Func_4d39b
	void right_sink(); // .Func_4d644
	void stunned(); // .Func_4d655
	void run_hand(uint8_t which);

	void flash_pals(); // Func_4cfe0
	void set_pals(); // Func_4d005
	// Func_4cf70, Func_4cf87, Func_4cf9e, Func_4cfbf: by the next of the
	// offsets at bc
	void shake_y(uint16_t offsets);
	void shake_x(uint16_t offsets);
	void move_y(uint16_t offsets);
	void move_x(uint16_t offsets);

private:
	void hold();
	uint8_t next_offset(uint8_t &index, uint16_t offsets);
	void attack(uint8_t next, uint8_t which); // .Func_4cce2, .Func_4cd45
	void hand_attack(uint16_t data, bool right, uint8_t next, uint8_t which); // .Func_4ccf6, .Func_4cd59
	uint8_t &hand_hit(bool right) const { return right ? battle_.right_hand_hit() : battle_.left_hand_hit(); }
	uint8_t &hand_stuck(bool right) const { return right ? battle_.right_hand_stuck() : battle_.left_hand_stuck(); } // in the ground
	void wait_hand(bool right); // .Func_4cd28, .Func_4cd8b
	void face_by_x(uint16_t left, uint16_t middle, uint16_t right);
	void face_hurt_frameset(); // .asm_4ce9d
	void set_box(uint8_t type, uint8_t top, uint8_t bottom, uint8_t left, uint8_t right);
	void rest(bool right); // .asm_4d34c, .asm_4d5f5
	void bump(Side to); // .Func_4d83a, .Func_4d844
	void release(); // .Func_4d7fd
	void carried(Side facing);
	void carry(Side facing);
	void lift(Side facing);
	void land();
	void go_back();
	void vanish_then_fall();
	void slide_and_stop(Side side);
};

} // namespace

// --- Hidden Figure ---

void HiddenFigure::hold()
{
	frame_duration() = 2;
	no_actions();
}

void HiddenFigure::start()
{
	room_.is_boss_battle() = TRUE;
	zero(battle_.hands_attack(), battle_.left_hand_hit(), battle_.right_hand_hit(), battle_.grab(), battle_.left_hand_grab(), battle_.right_hand_grab(), battle_.hands_back_off());
	battle_.lives() = 0x04;
	zero(battle_.right_hand_stuck(), battle_.left_hand_stuck(), battle_.carries_wario(), battle_.swept(), battle_.hands_fall(), battle_.sweeps(), battle_.attacks());
	battle_.slams_left() = 0x02;
	flags() |= OBJFLAG_NO_COLLISION;
	set_update(START);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_frameset(frames::START);
	state_duration() = 20;
	create_object_at_offset(rom::OBJ_PARAMS_HIDDEN_FIGURE_FACE);
	create_object_at_offset(rom::OBJ_PARAMS_HIDDEN_FIGURE_LEFT_HAND);
	create_object_at_offset(rom::OBJ_PARAMS_HIDDEN_FIGURE_RIGHT_HAND);
}

void HiddenFigure::wait_start()
{
	hold();
	if (!count_down())
		return;
	state_duration() = 30;
	var1() = 0;
	set_update(MAIN);
	bosses_.boss_state() = BOSS_HIDDEN_FIGURE;
	home::update_level_music(gb_);
}

void HiddenFigure::main()
{
	hold();
	uint8_t phase = var1();
	run(phase);
}

// the next of the offsets ($80-terminated: stays on the last), by index
uint8_t HiddenFigure::next_offset(uint8_t &index, uint16_t offsets)
{
	if (index + (offsets & 0xff) > 0xff) // the asm stays in its page
		impossible(gb_);
	const RomPtr table(gb_, rom::HIDDEN_FIGURE_FUNC_BANK, offsets);
	const uint8_t a = table[index];
	if (a == 0x80) {
		if (!static_cast<uint8_t>(index + offsets)) // garbage: no offset before the end
			impossible(gb_);
		return table[index - 1];
	}
	++index;
	return a;
}

void HiddenFigure::shake_y(uint16_t offsets)
{
	uint8_t a = next_offset(var3(), offsets);
	battle_.scy_shake() = static_cast<uint8_t>(battle_.scy_shake() + a);
}

void HiddenFigure::shake_x(uint16_t offsets)
{
	uint8_t a = next_offset(var2(), offsets);
	battle_.shown_scx() = static_cast<uint8_t>(battle_.shown_scx() + a);
}

void HiddenFigure::move_y(uint16_t offsets)
{
	uint8_t a = next_offset(var3(), offsets);
	y() = static_cast<uint16_t>(y() + static_cast<int8_t>(a));
}

void HiddenFigure::move_x(uint16_t offsets)
{
	uint8_t a = next_offset(var2(), offsets);
	x() = static_cast<uint16_t>(x() + static_cast<int8_t>(a));
}

// starts a hand attack
void HiddenFigure::attack(uint8_t next, uint8_t which)
{
	if (!count_down())
		return;
	state_duration() = 128;
	var1() = next;
	var2() = 0;
	var3() = 0;
	battle_.hands_attack() = which;
}

// the hand's attack, shaking the screen; then waits for the hand, if it's
// stunned
void HiddenFigure::hand_attack(uint16_t data, bool right, uint8_t next, uint8_t which)
{
	shake_y(tables::HAND_ATTACK);
	shake_x(data);
	if (!count_down())
		return;
	battle_.hands_attack() = 0x00;
	if (!hand_hit(right)) {
		state_duration() = 30;
		var1() = 0;
		return;
	}
	state_duration() = 4;
	var1() = next;
	battle_.hands_attack() = which;
}

void HiddenFigure::wait_hand(bool right)
{
	if (!battle_.lives()) { // beaten
		set_update(DEFEATED);
		state_duration() = 130;
		battle_.hands_attack() = 0x06;
		return;
	}
	if (hand_hit(right))
		return;
	if (!count_down())
		return;
	state_duration() = 30;
	var1() = 6;
	battle_.hands_attack() = 0x00;
}

void HiddenFigure::run(uint8_t phase)
{
	switch (phase) {
	case P_RELEASE:
		if (!state_duration())
			return;
		if (!count_down())
			return;
		wario_.auto_move_state() = 0;
		return;
	case P_WAIT:
		if (!battle_.swept() && --state_duration())
			return;
		var1() = 1;
		return;
	case P_PICK: { // picks the next attack
		state_duration() = 1;
		uint8_t count = battle_.sweeps();
		uint8_t next;
		if (count >= 0x02 || battle_.swept()) {
			battle_.swept() = 0;
			battle_.sweeps() = 0;
			next = 0x06;
		} else {
			next = wario_.screen_x_pos() < 0x58 ? 0x02 : 0x04;
			battle_.sweeps() = static_cast<uint8_t>(count + 1);
		}
		var1() = next;
		++battle_.attacks();
		return;
	}
	case P_SHAKE_START: {
		if (battle_.left_hand_stuck() || battle_.right_hand_stuck())
			return;
		if (!count_down())
			return;
		state_duration() = 128;
		var1() = 7;
		var2() = 0;
		var3() = 0;
		uint8_t which = 0x03;
		uint8_t lives = battle_.lives();
		if (lives != 0x04) {
			bool random = true;
			uint8_t wario_x = wario_.screen_x_pos();
			if (lives < 0x03 && wario_x >= 0x30 && wario_x < 0x80 && !(battle_.attacks() & 1)) {
				state_duration() = 96;
				which = 0x08;
				random = false;
			}
			if (random && !(random_byte(gb_) & 1))
				which = 0x07;
		}
		battle_.hands_attack() = which;
		return;
	}
	case P_SHAKE: {
		uint8_t &grab = battle_.grab();
		if (grab) {
			if (grab != 0x80) {
				--grab;
				return;
			}
			state_duration() = 160;
			var1() = 8;
			return;
		}
		uint8_t which = battle_.hands_attack();
		shake_y(which == 0x07 ? tables::RUN_X07 : which == 0x08 ? tables::RUN_X08 : tables::RUN_NOT_X08);
		if (!count_down())
			return;
		state_duration() = 30;
		var1() = 0;
		battle_.hands_attack() = 0x00;
		if (battle_.lives() != 1)
			return;
		if (!--battle_.slams_left()) {
			battle_.slams_left() = 0x02;
			return;
		}
		var1() = 6;
		++battle_.attacks();
		return;
	}
	case P_LEFT_START:
		attack(0x03, 0x01);
		return;
	case P_RIGHT_START:
		attack(0x05, 0x02);
		return;
	case P_LEFT:
		hand_attack(tables::RUN, false, 0x09, 0x04);
		return;
	case P_RIGHT:
		hand_attack(tables::RUN_P_RIGHT, true, 0x0a, 0x05);
		return;
	case P_LEFT_WAIT:
		wait_hand(false);
		return;
	case P_RIGHT_WAIT:
		wait_hand(true);
		return;
	default:
		impossible(gb_);
		return;
	}
}

void HiddenFigure::defeated()
{
	hold();
	flash_pals();
	if (battle_.left_hand_hit() || battle_.right_hand_hit())
		return;
	if (!count_down()) {
		if (!(state_duration() & 0x3f))
			play_sfx(SFX_0CE);
		return;
	}
	state_duration() = 130;
	var1() = 0;
	set_update(CRUMBLE);
	battle_.hands_fall() = 0x01;
	play_sfx(SFX_0CF);
}

// crumbles, shaking, then ends the level
void HiddenFigure::crumble()
{
	hold();
	if (!(var1() & 0x07))
		play_sfx(SFX_01F);
	++var1();
	if (!state_duration())
		return;
	if (count_down()) {
		progress_.level_end_screen() = LVLEND_EPILOGUE;
		set_pals();
		return;
	}
	flash_pals();
	if (state_duration() & 0x03)
		return;
	--battle_.scy_shake();
}

// flashes when it's time
void HiddenFigure::flash_pals()
{
	uint8_t t = game_.global_counter() & 0x0f;
	uint16_t pals;
	if (t) {
		if (t != 0x08)
			return;
		pals = pals::FLASH;
	} else {
		pals = battle_.lives() < 0x02 ? pals::FLASH_X02 : pals::FLASH_NOT_X02;
	}
	set_bg_pals(pals, 6, 0);
}

void HiddenFigure::set_pals()
{
	set_bg_pals(battle_.lives() < 0x02 ? pals::FLASH_X02 : pals::FLASH_NOT_X02, 6, 0);
}

// --- the face ---

// laughs (Wario grabbed)
void HiddenFigure::face_laugh_start()
{
	state_duration() = 60;
	set_update(FACE_LAUGH);
}

// the frameset by Wario's screen x: < $38, < $78, or further right
void HiddenFigure::face_by_x(uint16_t left, uint16_t middle, uint16_t right)
{
	uint8_t wario_x = wario_.screen_x_pos();
	set_frameset(wario_x < 0x38 ? left : wario_x < 0x78 ? middle : right);
}

void HiddenFigure::face_hurt_frameset()
{
	face_by_x(frames::FACE_HURT, frames::FACE_HURT_2, frames::FACE_HURT_3);
}

void HiddenFigure::face()
{
	if (battle_.grab() == 0x80) {
		face_laugh_start();
		return;
	}
	uint8_t s = state();
	if (!s) {
		if (object_.frameset_offset() != 0x04 || frame_duration())
			return;
		if (battle_.left_hand_hit() || battle_.right_hand_hit() || battle_.lives() == 1) {
			face_hurt_frameset();
			return;
		}
		face_by_x(frames::FACE, frames::START, frames::FACE_2);
		return;
	}
	if ((s & ~1) != OBJSTATE_28) {
		state() = 0;
		flags() &= ~OBJFLAG_NO_COLLISION;
		return;
	}
	// hit by a hand
	state() = 0;
	set_frameset(frames::FACE_3);
	state_duration() = 60;
	set_update(FACE_HURT);
	battle_.hands_back_off() = 0x01;
	uint8_t &lives = battle_.lives();
	if (!lives)
		return;
	if (--lives) {
		if (lives == 1)
			play_music2(gb_, MUSIC_HIDDEN_FIGURE_BATTLE_2);
		return;
	}
	set_update(FACE_DEFEATED);
	flags() |= 1 << 3;
	battle_.hands_back_off() = 0;
	stop_music2(gb_);
	state_duration() = 16;
	wario_.auto_move_state() = 0x02;
}

void HiddenFigure::face_hurt()
{
	if (!count_down()) {
		if (state_duration() == 44)
			play_sfx(SFX_0CE);
		flash_pals();
		return;
	}
	battle_.hands_back_off() = 0;
	set_update(rom::HIDDEN_FIGURE_FACE_FUNC);
	flags() &= ~OBJFLAG_NO_COLLISION;
	set_pals();
	face_hurt_frameset();
}

void HiddenFigure::face_defeated()
{
	no_actions();
	if (!state_duration())
		return;
	if (!count_down())
		return;
	play_sfx(SFX_0CE);
}

void HiddenFigure::face_laugh()
{
	no_actions();
	if (!state_duration())
		return;
	if (!count_down())
		return;
	play_sfx(SFX_HIDDEN_FIGURE_LAUGH);
	set_frameset(frames::FACE_LAUGH);
}

// --- the hands ---

void HiddenFigure::set_box(uint8_t type, uint8_t top, uint8_t bottom, uint8_t left, uint8_t right)
{
	set_interaction(type);
	Object::set_box(top, bottom, left, right);
}

// back to resting
void HiddenFigure::rest(bool right)
{
	set_update(right ? R_REST : L_REST);
	set_box(OBJ_INTERACTION_0B, 0xe8, 0xf8, 0xf8, 0x07);
	state() = 0;
	flags() &= ~OBJFLAG_NO_COLLISION;
	flags() &= ~(1 << 4);
	set_frameset(right ? frames::REST_RIGHT : frames::REST_LEFT);
}

// keeps its starting position
void HiddenFigure::hand_start(bool right)
{
	set_update(right ? R_REST : L_REST);
	battle_.hand_home_y(right) = y();
	battle_.hand_home_x(right) = x();
}

// waits for the body's attack (hidden_figure_hands_attack)
void HiddenFigure::hand_rest(bool right)
{
	no_actions();
	flags() &= ~OBJFLAG_NO_COLLISION;
	uint16_t update;
	uint16_t frameset = right ? frames::HAND_REST_RIGHT : frames::HAND_REST_LEFT;
	uint8_t which = battle_.hands_attack();
	if (which == (right ? 0x02 : 0x01)) { // sweeps
		battle_.hands_back_off() = 0x01;
		update = right ? R_SWEEP : L_SWEEP;
		frameset = right ? frames::HAND_REST_RIGHT_2 : frames::HAND_REST_LEFT_2;
	} else if (which == 0x03 || which == 0x07 || which == 0x08) { // slams
		set_box(OBJ_INTERACTION_4F, 0xe0, 0x00, right ? 0xff : 0xf4, right ? 0x0b : 0x00);
		update = right ? R_SLAM : L_SLAM;
		frameset = right ? frames::HAND_REST_RIGHT_3 : frames::HAND_REST_LEFT_3;
	} else if (which == (right ? 0x04 : 0x05)) { // stuck in the ground
		set_interaction(OBJ_INTERACTION_FULL_STING);
		hand_stuck(right) = 0x01;
		state_duration() = battle_.lives() == 1 ? 0x1e : 0x3c;
		update = right ? R_STING : L_STING;
	} else if (which == 0x06) { // beaten
		flags() |= 1 << 3;
		update = right ? R_DEFEATED : L_DEFEATED;
	} else {
		if (!battle_.hands_back_off())
			return;
		update = right ? R_BACK : L_BACK;
	}
	set_update(update);
	var2() = 0;
	var3() = 0;
	// bug? (docs/ASM_BUGS.md): the right hand clears the substate where
	// the left clears the state (an ld [hl] for ld [hli])
	if (right)
		substate() = 0;
	else
		state() = 0;
	set_frameset(frameset);
}

// stuck in the ground for a while, then back up
void HiddenFigure::hand_sting(bool right)
{
	if (state_duration()) {
		--state_duration();
		if (battle_.lives() && battle_.hands_attack() != 0x00)
			return;
	} else {
		move_y(moves::HAND_STING);
		if (var3() == 10) {
			play_sfx(SFX_063);
			ground_shake(0x18);
			return;
		}
		if (var3() != 63)
			return;
	}
	hand_stuck(right) = 0;
	rest(right);
}

void HiddenFigure::hand_back(bool right)
{
	move_y(moves::HAND_BACK);
	if (var3() != 58)
		return;
	battle_.hands_back_off() = 0;
	rest(right);
}

void HiddenFigure::left_slam()
{
	uint8_t &grab = battle_.left_hand_grab();
	if (grab) {
		if (grab != 0x80) {
			--grab;
			return;
		}
		// grabbed Wario
		set_update(L_HOLD);
		uint16_t wario_y = static_cast<uint16_t>(y() - 0x01);
		uint16_t wario_x = static_cast<uint16_t>(x() + 0x06);
		wario_.y() = wario_y;
		wario_.x() = wario_x;
		flags() |= OBJFLAG_PRIORITY;
		set_frameset(frames::LEFT_SLAM);
		stop_music2(gb_);
		return;
	}
	if (uint8_t s = state()) {
		uint8_t v = 0;
		if (s == OBJSTATE_SPECIAL_3) { // grabs Wario
			play_sfx(SFX_0CD);
			v = 0x80;
		} else if ((s & ~1) == OBJSTATE_ATTACKED_LEFT_START) {
			v = 0x0a;
		}
		state() = 0;
		if (v) {
			battle_.grab() = v;
			battle_.left_hand_grab() = v;
			battle_.right_hand_grab() = v;
			return;
		}
	}
	uint8_t hit, end;
	if (battle_.hands_attack() == 0x08) {
		move_x(moves::LEFT_SLAM);
		move_y(moves::LEFT_SLAM_2);
		hit = 0x4e;
		end = 0x5f;
	} else {
		move_x(moves::LEFT_SLAM_3);
		move_y(battle_.hands_attack() == 0x07 ? tables::LEFT_SLAM_X07 : tables::LEFT_SLAM_NOT_X07);
		hit = 0x62;
		end = 0x7f;
	}
	uint8_t t = var2();
	if (t == 0x13) {
		set_frameset(frames::LEFT_SLAM_2);
	} else if (t == hit) {
		set_interaction(OBJ_INTERACTION_4F);
		set_frameset(frames::LEFT_SLAM_3);
	} else if (t == static_cast<uint8_t>(hit - 1)) {
		set_interaction(OBJ_INTERACTION_50);
		play_sfx(SFX_FAT_WALK);
	} else if (t == end) {
		rest(false);
	}
}

void HiddenFigure::right_slam()
{
	uint8_t &grab = battle_.right_hand_grab();
	if (grab) {
		if (grab != 0x80) {
			--grab;
			return;
		}
		set_update(R_HOLD);
		flags() |= OBJFLAG_PRIORITY;
		set_frameset(frames::RIGHT_SLAM);
		return;
	}
	if (uint8_t s = state()) {
		state() = 0;
		if ((s & ~1) == OBJSTATE_ATTACKED_LEFT_START) {
			battle_.grab() = 0x0a;
			battle_.left_hand_grab() = 0x0a;
			battle_.right_hand_grab() = 0x0a;
			return;
		}
	}
	if (battle_.hands_attack() == 0x08) {
		move_x(moves::RIGHT_SLAM);
		move_y(moves::LEFT_SLAM_2);
		switch (var2()) {
		case 0x13:
			play_sfx(SFX_0D0);
			set_frameset(frames::RIGHT_SLAM_2);
			return;
		case 0x4e:
			set_frameset(frames::RIGHT_SLAM_3);
			return;
		case 0x5f:
			rest(true);
			return;
		}
		return;
	}
	move_x(moves::RIGHT_SLAM_2);
	move_y(battle_.hands_attack() == 0x07 ? tables::LEFT_SLAM_X07 : tables::LEFT_SLAM_NOT_X07);
	switch (var2()) {
	case 0x13:
		play_sfx(SFX_0D1);
		set_frameset(frames::RIGHT_SLAM_2);
		return;
	case 0x62:
		set_frameset(frames::RIGHT_SLAM_3);
		return;
	case 0x32:
		play_sfx(SFX_0D0);
		return;
	case 0x7f:
		rest(true);
		return;
	}
}

// sweeps across; hit, it's stunned
void HiddenFigure::hand_sweep(bool right)
{
	if (uint8_t s = state()) {
		if (s == OBJSTATE_VANISH_TOUCH) {
			state() = OBJSTATE_SPECIAL_2;
			flags() |= OBJFLAG_PRIORITY;
			set_update(STUNNED);
			set_box(OBJ_INTERACTION_00, 0xec, 0xfe, 0xf8, 0x07);
			var3() = 0;
			hand_hit(right) = 1;
			state_duration() = 1;
			stop_sfx(gb_);
			set_frameset(right ? frames::HAND_SWEEP_RIGHT : frames::HAND_SWEEP_LEFT);
			return;
		}
		battle_.swept() = 0x01;
		state() = 0;
	}
	move_x(right ? moves::HAND_SWEEP_RIGHT : moves::HAND_SWEEP_LEFT);
	move_y(moves::HAND_SWEEP);
	switch (var2()) {
	case 0x10:
		set_interaction(OBJ_INTERACTION_48);
		return;
	case 0x3c:
		set_interaction(OBJ_INTERACTION_52);
		play_sfx(SFX_0CB);
		return;
	case 0x7f:
		rest(right);
		return;
	}
}

void HiddenFigure::hand_defeated(bool right)
{
	no_actions();
	if (!battle_.hands_fall())
		return;
	set_frameset(right ? frames::HAND_REST_RIGHT_3 : frames::HAND_REST_LEFT_3);
	state_duration() = right ? 0x1e : 0x20;
	set_update(right ? R_SINK : L_RISE);
}

// rises every other frame while the state duration lasts
void HiddenFigure::left_rise()
{
	no_actions();
	uint8_t d = state_duration();
	if (!d)
		return;
	--state_duration();
	if (!(d & 1))
		move_up();
}

void HiddenFigure::right_sink()
{
	no_actions();
	uint8_t d = state_duration();
	if (!d)
		return;
	--state_duration();
	if (d & 1)
		move_down();
}

// stunned, or carried: by state
void HiddenFigure::stunned()
{
	screen_.scy() = static_cast<uint8_t>(battle_.scy() + camera_.scy_shake());
	screen_.scx() = battle_.scx();
	uint8_t s = state();
	if (s != OBJSTATE_SPECIAL_1 && !(game_.global_counter() & 0x0f))
		play_sfx(SFX_06A);
	if (s >= 96) {
		impossible(gb_);
		return;
	}
	run_hand(s);
}

void HiddenFigure::bump(Side to)
{
	no_actions_for(15);
	state() = by_side(to, OBJSTATE_WOBBLE_LEFT, OBJSTATE_WOBBLE_RIGHT);
	state_duration() = 4;
	var2() = 2;
	var3() = 0;
}

void HiddenFigure::release()
{
	if (!count_down())
		return;
	no_actions();
	flags() &= ~OBJFLAG_PRIORITY;
	battle_.carries_wario() = 0;
	state() = OBJSTATE_SPECIAL_1;
	set_frameset(facing_right() ? frames::HAND_REST_LEFT : frames::HAND_REST_RIGHT);
}

void HiddenFigure::carried(Side facing)
{
	battle_.carries_wario() = 0x01;
	state() = by_side(facing, OBJSTATE_48, OBJSTATE_49);
	flags() |= OBJFLAG_GRABBED;
}

// grabbed: turns with Wario
void HiddenFigure::carry(Side facing)
{
	const Side wario = wario_.direction() ? RIGHT : LEFT;
	if (facing != wario)
		carried(wario);
	held(wario);
}

// Wario lifts it over his head
void HiddenFigure::lift(Side facing)
{
	battle_.carries_wario() = 0x01;
	state() = by_side(facing, OBJSTATE_PICKED_UP_RIGHT, OBJSTATE_PICKED_UP_LEFT);
	var3() = 65;
	var2() = by_side(facing, 0xe0, 0xc0);
	var1() = 1;
	picked_up(facing);
}

// To its place, a pixel at a time
void HiddenFigure::go_back()
{
	no_actions();
	bool right = object_.id() == HIDDEN_FIGURE_RIGHT_HAND;
	const uint16_t home_y = battle_.hand_home_y(right), home_x = battle_.hand_home_x(right);
	if (y() == home_y && x() == home_x) {
		hand_hit(right) = 0;
		rest(right);
		return;
	}
	if (y() != home_y)
		move_up();
	if (x() != home_x)
		move(x() < home_x ? RIGHT : LEFT);
	if (game_.global_counter() & 0x03)
		flags() &= ~(1 << 4);
	else
		flags() |= 1 << 4;
}

void HiddenFigure::vanish_then_fall()
{
	if (!state_duration()) {
		fall();
		return;
	}
	--state_duration();
	play_sfx(SFX_VANISH);
}

void HiddenFigure::land()
{
	state() = OBJSTATE_WALK;
	state_duration() = battle_.carries_wario() == 0x01 ? 1 : 70;
	flags() &= ~OBJFLAG_GRABBED;
	release();
}

void HiddenFigure::slide_and_stop(Side side)
{
	if (var2()) {
		slide(side);
		return;
	}
	state() = OBJSTATE_0F;
}

// The states of a hand Wario can knock about and carry
void HiddenFigure::run_hand(uint8_t which)
{
	switch (which) {
	case OBJSTATE_LAND: land(); return;
	case OBJSTATE_BUMP_LEFT_START:
	case OBJSTATE_ATTACKED_LEFT_START:
	case OBJSTATE_WOBBLE_LEFT_START:
	case OBJSTATE_0B:
	case OBJSTATE_29: bump(LEFT); return;
	case OBJSTATE_BUMP_RIGHT_START:
	case OBJSTATE_ATTACKED_RIGHT_START:
	case OBJSTATE_WOBBLE_RIGHT_START:
	case OBJSTATE_0C:
	case OBJSTATE_28: bump(RIGHT); return;
	case OBJSTATE_PICKED_UP_LEFT_START: lift(RIGHT); return;
	case OBJSTATE_PICKED_UP_RIGHT_START: lift(LEFT); return;
	case OBJSTATE_VANISH_TOUCH:
		play_sfx(SFX_VANISH);
		bump(left_of_wario() ? RIGHT : LEFT);
		return;
	case OBJSTATE_14: enter_tumble(LEFT); return;
	case OBJSTATE_15: enter_tumble(RIGHT); return;
	case OBJSTATE_STUN_LEFT_START: state() = OBJSTATE_STUN_LEFT; return;
	case OBJSTATE_STUN_RIGHT_START: state() = OBJSTATE_STUN_RIGHT; return;
	case OBJSTATE_18:
		carried(LEFT);
		carry(LEFT);
		return;
	case OBJSTATE_19:
		carried(RIGHT);
		carry(RIGHT);
		return;
	case OBJSTATE_SPECIAL_1: go_back(); return;
	case OBJSTATE_SPECIAL_2: vanish_then_fall(); return;
	case OBJSTATE_WALK: release(); return;
	case OBJSTATE_STUN_LEFT: slide_and_stop(LEFT); return;
	case OBJSTATE_STUN_RIGHT: slide_and_stop(RIGHT); return;
	case OBJSTATE_48: carry(LEFT); return;
	case OBJSTATE_49: carry(RIGHT); return;
	case OBJSTATE_ATTACKED_LEFT:
	case OBJSTATE_ATTACKED_RIGHT:
	case OBJSTATE_58:
	case OBJSTATE_59: enter_fall(); return;
	default:
		if (!run_shared(which))
			enter_fall();
		return;
	}
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(HiddenFigureFunc), [](GB *gb) { HiddenFigure(gb).start(); }},
	{OBJECT_UPDATE(HiddenFigureFunc__Func_4cb9e), [](GB *gb) { HiddenFigure(gb).wait_start(); }},
	{OBJECT_UPDATE(HiddenFigureFunc__Func_4cbc4), [](GB *gb) { HiddenFigure(gb).main(); }},
	{OBJECT_UPDATE(HiddenFigureFunc__Func_4cdbc), [](GB *gb) { HiddenFigure(gb).defeated(); }},
	{OBJECT_UPDATE(HiddenFigureFunc__Func_4ce01), [](GB *gb) { HiddenFigure(gb).crumble(); }},
	{OBJECT_UPDATE(HiddenFigureFaceFunc), [](GB *gb) { HiddenFigure(gb).face(); }},
	{OBJECT_UPDATE(HiddenFigureFaceFunc__Func_4cf13), [](GB *gb) { HiddenFigure(gb).face_hurt(); }},
	{OBJECT_UPDATE(HiddenFigureFaceFunc__Func_4cf3f), [](GB *gb) { HiddenFigure(gb).face_defeated(); }},
	{OBJECT_UPDATE(HiddenFigureFaceFunc__Func_4cf55), [](GB *gb) { HiddenFigure(gb).face_laugh(); }},
	{OBJECT_UPDATE(HiddenFigureLeftHandFunc), [](GB *gb) { HiddenFigure(gb).hand_start(false); }},
	{OBJECT_UPDATE(HiddenFigureLeftHandFunc__Func_4d0c7), [](GB *gb) { HiddenFigure(gb).hand_rest(false); }},
	{OBJECT_UPDATE(HiddenFigureLeftHandFunc__Func_4d164), [](GB *gb) { HiddenFigure(gb).hand_sting(false); }},
	{OBJECT_UPDATE(HiddenFigureLeftHandFunc__Func_4d19e), [](GB *gb) { HiddenFigure(gb).hand_back(false); }},
	{OBJECT_UPDATE(HiddenFigureLeftHandFunc__Func_4d1b1), [](GB *gb) { HiddenFigure(gb).left_slam(); }},
	{OBJECT_UPDATE(HiddenFigureLeftHandFunc__Func_4d2c8), [](GB *gb) { HiddenFigure(gb).hand_sweep(false); }},
	{OBJECT_UPDATE(HiddenFigureLeftHandFunc__Func_4d379), [](GB *gb) { HiddenFigure(gb).hand_hold(); }},
	{OBJECT_UPDATE(HiddenFigureLeftHandFunc__Func_4d37f), [](GB *gb) { HiddenFigure(gb).hand_defeated(false); }},
	{OBJECT_UPDATE(HiddenFigureLeftHandFunc__Func_4d39b), [](GB *gb) { HiddenFigure(gb).left_rise(); }},
	{OBJECT_UPDATE(HiddenFigureRightHandFunc), [](GB *gb) { HiddenFigure(gb).hand_start(true); }},
	{OBJECT_UPDATE(HiddenFigureRightHandFunc__Func_4d3c8), [](GB *gb) { HiddenFigure(gb).hand_rest(true); }},
	{OBJECT_UPDATE(HiddenFigureRightHandFunc__Func_4d465), [](GB *gb) { HiddenFigure(gb).hand_sting(true); }},
	{OBJECT_UPDATE(HiddenFigureRightHandFunc__Func_4d49f), [](GB *gb) { HiddenFigure(gb).hand_back(true); }},
	{OBJECT_UPDATE(HiddenFigureRightHandFunc__Func_4d4b2), [](GB *gb) { HiddenFigure(gb).right_slam(); }},
	{OBJECT_UPDATE(HiddenFigureRightHandFunc__Func_4d571), [](GB *gb) { HiddenFigure(gb).hand_sweep(true); }},
	{OBJECT_UPDATE(HiddenFigureRightHandFunc__Func_4d622), [](GB *gb) { HiddenFigure(gb).hand_hold(); }},
	{OBJECT_UPDATE(HiddenFigureRightHandFunc__Func_4d628), [](GB *gb) { HiddenFigure(gb).hand_defeated(true); }},
	{OBJECT_UPDATE(HiddenFigureRightHandFunc__Func_4d644), [](GB *gb) { HiddenFigure(gb).right_sink(); }},
	{OBJECT_UPDATE(HiddenFigureRightHandFunc__Func_4d655), [](GB *gb) { HiddenFigure(gb).stunned(); }},
};

} // namespace wl3::level
