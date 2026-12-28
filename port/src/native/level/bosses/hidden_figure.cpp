// Hidden Figure (hidden_figure.asm): the final boss. The body picks its
// attacks (shaking the screen, slamming and sweeping with its hands,
// grabbing Wario), its face shows where Wario is and is hit by the hands
// Wario throws at it, and the hands fight and can be stunned, carried and
// thrown. The body keeps the battle's state in the hidden_figure_ fields. See
// object.hpp.
#include "../object_engine/shared_states.hpp"

namespace wl3::level {

namespace {


constexpr uint16_t START = ADDR_HiddenFigureFunc__Func_4cb9e;
constexpr uint16_t MAIN = ADDR_HiddenFigureFunc__Func_4cbc4;
constexpr uint16_t DEFEATED = ADDR_HiddenFigureFunc__Func_4cdbc;
constexpr uint16_t CRUMBLE = ADDR_HiddenFigureFunc__Func_4ce01;

constexpr uint16_t FACE_HURT = ADDR_HiddenFigureFaceFunc__Func_4cf13;
constexpr uint16_t FACE_DEFEATED = ADDR_HiddenFigureFaceFunc__Func_4cf3f;
constexpr uint16_t FACE_LAUGH = ADDR_HiddenFigureFaceFunc__Func_4cf55;

constexpr uint16_t L_REST = ADDR_HiddenFigureLeftHandFunc__Func_4d0c7;
constexpr uint16_t L_STING = ADDR_HiddenFigureLeftHandFunc__Func_4d164;
constexpr uint16_t L_BACK = ADDR_HiddenFigureLeftHandFunc__Func_4d19e;
constexpr uint16_t L_SLAM = ADDR_HiddenFigureLeftHandFunc__Func_4d1b1;
constexpr uint16_t L_SWEEP = ADDR_HiddenFigureLeftHandFunc__Func_4d2c8;
constexpr uint16_t L_HOLD = ADDR_HiddenFigureLeftHandFunc__Func_4d379;
constexpr uint16_t L_DEFEATED = ADDR_HiddenFigureLeftHandFunc__Func_4d37f;
constexpr uint16_t L_RISE = ADDR_HiddenFigureLeftHandFunc__Func_4d39b;

constexpr uint16_t R_REST = ADDR_HiddenFigureRightHandFunc__Func_4d3c8;
constexpr uint16_t R_STING = ADDR_HiddenFigureRightHandFunc__Func_4d465;
constexpr uint16_t R_BACK = ADDR_HiddenFigureRightHandFunc__Func_4d49f;
constexpr uint16_t R_SLAM = ADDR_HiddenFigureRightHandFunc__Func_4d4b2;
constexpr uint16_t R_SWEEP = ADDR_HiddenFigureRightHandFunc__Func_4d571;
constexpr uint16_t R_HOLD = ADDR_HiddenFigureRightHandFunc__Func_4d622;
constexpr uint16_t R_DEFEATED = ADDR_HiddenFigureRightHandFunc__Func_4d628;
constexpr uint16_t R_SINK = ADDR_HiddenFigureRightHandFunc__Func_4d644;
constexpr uint16_t STUNNED = ADDR_HiddenFigureRightHandFunc__Func_4d655;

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
	uint8_t &hand_hit(bool right) const { return right ? mem_.right_hand_hit() : mem_.left_hand_hit(); }
	uint8_t &hand_stuck(bool right) const { return right ? mem_.right_hand_stuck() : mem_.left_hand_stuck(); } // in the ground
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
	mem_.is_boss_battle() = TRUE;
	zero(mem_.hidden_figure_hands_attack(), mem_.left_hand_hit(), mem_.right_hand_hit(), mem_.hidden_figure_grab(), mem_.left_hand_grab(), mem_.right_hand_grab(), mem_.hidden_figure_hands_back_off());
	mem_.hidden_figure_lives() = 0x04;
	zero(mem_.right_hand_stuck(), mem_.left_hand_stuck(), mem_.hidden_figure_carries_wario(), mem_.hidden_figure_swept(), mem_.hidden_figure_hands_fall(), mem_.hidden_figure_sweeps(), mem_.hidden_figure_attacks());
	mem_.hidden_figure_slams_left() = 0x02;
	flags() |= OBJFLAG_NO_COLLISION;
	set_update(START);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	set_frameset(ADDR_Frameset_6a06c);
	state_duration() = 20;
	create_object_at_offset(ADDR_ObjParams_HiddenFigureFace);
	create_object_at_offset(ADDR_ObjParams_HiddenFigureLeftHand);
	create_object_at_offset(ADDR_ObjParams_HiddenFigureRightHand);
}

void HiddenFigure::wait_start()
{
	hold();
	if (!count_down())
		return;
	state_duration() = 30;
	var1() = 0;
	set_update(MAIN);
	mem_.boss_state() = BOSS_HIDDEN_FIGURE;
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
	const RomPtr table(gb_, BANK_HiddenFigureFunc, offsets);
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
	mem_.hidden_figure_scy_shake() = static_cast<uint8_t>(mem_.hidden_figure_scy_shake() + a);
}

void HiddenFigure::shake_x(uint16_t offsets)
{
	uint8_t a = next_offset(var2(), offsets);
	mem_.hidden_figure_shown_scx() = static_cast<uint8_t>(mem_.hidden_figure_shown_scx() + a);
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
	mem_.hidden_figure_hands_attack() = which;
}

// the hand's attack, shaking the screen; then waits for the hand, if it's
// stunned
void HiddenFigure::hand_attack(uint16_t data, bool right, uint8_t next, uint8_t which)
{
	shake_y(ADDR_Data_4c000);
	shake_x(data);
	if (!count_down())
		return;
	mem_.hidden_figure_hands_attack() = 0x00;
	if (!hand_hit(right)) {
		state_duration() = 30;
		var1() = 0;
		return;
	}
	state_duration() = 4;
	var1() = next;
	mem_.hidden_figure_hands_attack() = which;
}

void HiddenFigure::wait_hand(bool right)
{
	if (!mem_.hidden_figure_lives()) { // beaten
		set_update(DEFEATED);
		state_duration() = 130;
		mem_.hidden_figure_hands_attack() = 0x06;
		return;
	}
	if (hand_hit(right))
		return;
	if (!count_down())
		return;
	state_duration() = 30;
	var1() = 6;
	mem_.hidden_figure_hands_attack() = 0x00;
}

void HiddenFigure::run(uint8_t phase)
{
	switch (phase) {
	case P_RELEASE:
		if (!state_duration())
			return;
		if (!count_down())
			return;
		mem_.auto_move_state() = 0;
		return;
	case P_WAIT:
		if (!mem_.hidden_figure_swept() && --state_duration())
			return;
		var1() = 1;
		return;
	case P_PICK: { // picks the next attack
		state_duration() = 1;
		uint8_t count = mem_.hidden_figure_sweeps();
		uint8_t next;
		if (count >= 0x02 || mem_.hidden_figure_swept()) {
			mem_.hidden_figure_swept() = 0;
			mem_.hidden_figure_sweeps() = 0;
			next = 0x06;
		} else {
			next = mem_.wario_screen_x_pos() < 0x58 ? 0x02 : 0x04;
			mem_.hidden_figure_sweeps() = static_cast<uint8_t>(count + 1);
		}
		var1() = next;
		++mem_.hidden_figure_attacks();
		return;
	}
	case P_SHAKE_START: {
		if (mem_.left_hand_stuck() || mem_.right_hand_stuck())
			return;
		if (!count_down())
			return;
		state_duration() = 128;
		var1() = 7;
		var2() = 0;
		var3() = 0;
		uint8_t which = 0x03;
		uint8_t lives = mem_.hidden_figure_lives();
		if (lives != 0x04) {
			bool random = true;
			uint8_t wario_x = mem_.wario_screen_x_pos();
			if (lives < 0x03 && wario_x >= 0x30 && wario_x < 0x80 && !(mem_.hidden_figure_attacks() & 1)) {
				state_duration() = 96;
				which = 0x08;
				random = false;
			}
			if (random && !(random_byte(gb_) & 1))
				which = 0x07;
		}
		mem_.hidden_figure_hands_attack() = which;
		return;
	}
	case P_SHAKE: {
		uint8_t &grab = mem_.hidden_figure_grab();
		if (grab) {
			if (grab != 0x80) {
				--grab;
				return;
			}
			state_duration() = 160;
			var1() = 8;
			return;
		}
		uint8_t which = mem_.hidden_figure_hands_attack();
		shake_y(which == 0x07 ? ADDR_Data_4c580 : which == 0x08 ? ADDR_Data_4c680 : ADDR_Data_4c180);
		if (!count_down())
			return;
		state_duration() = 30;
		var1() = 0;
		mem_.hidden_figure_hands_attack() = 0x00;
		if (mem_.hidden_figure_lives() != 1)
			return;
		if (!--mem_.hidden_figure_slams_left()) {
			mem_.hidden_figure_slams_left() = 0x02;
			return;
		}
		var1() = 6;
		++mem_.hidden_figure_attacks();
		return;
	}
	case P_LEFT_START:
		attack(0x03, 0x01);
		return;
	case P_RIGHT_START:
		attack(0x05, 0x02);
		return;
	case P_LEFT:
		hand_attack(ADDR_Data_4c080, false, 0x09, 0x04);
		return;
	case P_RIGHT:
		hand_attack(ADDR_Data_4c100, true, 0x0a, 0x05);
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
	if (mem_.left_hand_hit() || mem_.right_hand_hit())
		return;
	if (!count_down()) {
		if (!(state_duration() & 0x3f))
			play_sfx(SFX_0CE);
		return;
	}
	state_duration() = 130;
	var1() = 0;
	set_update(CRUMBLE);
	mem_.hidden_figure_hands_fall() = 0x01;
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
		mem_.level_end_screen() = LVLEND_EPILOGUE;
		set_pals();
		return;
	}
	flash_pals();
	if (state_duration() & 0x03)
		return;
	--mem_.hidden_figure_scy_shake();
}

// flashes when it's time
void HiddenFigure::flash_pals()
{
	uint8_t t = mem_.global_counter() & 0x0f;
	uint16_t pals;
	if (t) {
		if (t != 0x08)
			return;
		pals = ADDR_Pals_4d04b;
	} else {
		pals = mem_.hidden_figure_lives() < 0x02 ? ADDR_Pals_4d01b : ADDR_Pals_4d07b;
	}
	set_bg_pals(pals, 6, 0);
}

void HiddenFigure::set_pals()
{
	set_bg_pals(mem_.hidden_figure_lives() < 0x02 ? ADDR_Pals_4d01b : ADDR_Pals_4d07b, 6, 0);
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
	uint8_t wario_x = mem_.wario_screen_x_pos();
	set_frameset(wario_x < 0x38 ? left : wario_x < 0x78 ? middle : right);
}

void HiddenFigure::face_hurt_frameset()
{
	face_by_x(ADDR_Frameset_6a092, ADDR_Frameset_6a08d, ADDR_Frameset_6a097);
}

void HiddenFigure::face()
{
	if (mem_.hidden_figure_grab() == 0x80) {
		face_laugh_start();
		return;
	}
	uint8_t s = state();
	if (!s) {
		if (mem_.cur_obj_frameset_offset() != 0x04 || frame_duration())
			return;
		if (mem_.left_hand_hit() || mem_.right_hand_hit() || mem_.hidden_figure_lives() == 1) {
			face_hurt_frameset();
			return;
		}
		face_by_x(ADDR_Frameset_6a07a, ADDR_Frameset_6a06c, ADDR_Frameset_6a07f);
		return;
	}
	if ((s & ~1) != OBJSTATE_28) {
		state() = 0;
		flags() &= ~OBJFLAG_NO_COLLISION;
		return;
	}
	// hit by a hand
	state() = 0;
	set_frameset(ADDR_Frameset_6a084);
	state_duration() = 60;
	set_update(FACE_HURT);
	mem_.hidden_figure_hands_back_off() = 0x01;
	uint8_t &lives = mem_.hidden_figure_lives();
	if (!lives)
		return;
	if (--lives) {
		if (lives == 1)
			play_music2(mem_, MUSIC_HIDDEN_FIGURE_BATTLE_2);
		return;
	}
	set_update(FACE_DEFEATED);
	flags() |= 1 << 3;
	mem_.hidden_figure_hands_back_off() = 0;
	stop_music2(mem_);
	state_duration() = 16;
	mem_.auto_move_state() = 0x02;
}

void HiddenFigure::face_hurt()
{
	if (!count_down()) {
		if (state_duration() == 44)
			play_sfx(SFX_0CE);
		flash_pals();
		return;
	}
	mem_.hidden_figure_hands_back_off() = 0;
	set_update(ADDR_HiddenFigureFaceFunc);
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
	set_frameset(ADDR_Frameset_6a071);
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
	set_frameset(right ? ADDR_Frameset_6a131 : ADDR_Frameset_6a128);
}

// keeps its starting position
void HiddenFigure::hand_start(bool right)
{
	set_update(right ? R_REST : L_REST);
	mem_.hand_home_y(right) = y();
	mem_.hand_home_x(right) = x();
}

// waits for the body's attack (hidden_figure_hands_attack)
void HiddenFigure::hand_rest(bool right)
{
	no_actions();
	flags() &= ~OBJFLAG_NO_COLLISION;
	uint16_t update;
	uint16_t frameset = right ? ADDR_Frameset_6a0fe : ADDR_Frameset_6a0d4;
	uint8_t which = mem_.hidden_figure_hands_attack();
	if (which == (right ? 0x02 : 0x01)) { // sweeps
		mem_.hidden_figure_hands_back_off() = 0x01;
		update = right ? R_SWEEP : L_SWEEP;
		frameset = right ? ADDR_Frameset_6a145 : ADDR_Frameset_6a13a;
	} else if (which == 0x03 || which == 0x07 || which == 0x08) { // slams
		set_box(OBJ_INTERACTION_4F, 0xe0, 0x00, right ? 0xff : 0xf4, right ? 0x0b : 0x00);
		update = right ? R_SLAM : L_SLAM;
		frameset = right ? ADDR_Frameset_6a0c8 : ADDR_Frameset_6a0bc;
	} else if (which == (right ? 0x04 : 0x05)) { // stuck in the ground
		set_interaction(OBJ_INTERACTION_FULL_STING);
		hand_stuck(right) = 0x01;
		state_duration() = mem_.hidden_figure_lives() == 1 ? 0x1e : 0x3c;
		update = right ? R_STING : L_STING;
	} else if (which == 0x06) { // beaten
		flags() |= 1 << 3;
		update = right ? R_DEFEATED : L_DEFEATED;
	} else {
		if (!mem_.hidden_figure_hands_back_off())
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
		if (mem_.hidden_figure_lives() && mem_.hidden_figure_hands_attack() != 0x00)
			return;
	} else {
		move_y(ADDR_Data_4c540);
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
	move_y(ADDR_Data_4c500);
	if (var3() != 58)
		return;
	mem_.hidden_figure_hands_back_off() = 0;
	rest(right);
}

void HiddenFigure::left_slam()
{
	uint8_t &grab = mem_.left_hand_grab();
	if (grab) {
		if (grab != 0x80) {
			--grab;
			return;
		}
		// grabbed Wario
		set_update(L_HOLD);
		uint16_t wario_y = static_cast<uint16_t>(y() - 0x01);
		uint16_t wario_x = static_cast<uint16_t>(x() + 0x06);
		mem_.wario_y() = wario_y;
		mem_.wario_x() = wario_x;
		flags() |= OBJFLAG_PRIORITY;
		set_frameset(ADDR_Frameset_6a0f2);
		stop_music2(mem_);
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
			mem_.hidden_figure_grab() = v;
			mem_.left_hand_grab() = v;
			mem_.right_hand_grab() = v;
			return;
		}
	}
	uint8_t hit, end;
	if (mem_.hidden_figure_hands_attack() == 0x08) {
		move_x(ADDR_Data_4c700);
		move_y(ADDR_Data_4c800);
		hit = 0x4e;
		end = 0x5f;
	} else {
		move_x(ADDR_Data_4c380);
		move_y(mem_.hidden_figure_hands_attack() == 0x07 ? ADDR_Data_4c600 : ADDR_Data_4c400);
		hit = 0x62;
		end = 0x7f;
	}
	uint8_t t = var2();
	if (t == 0x13) {
		set_frameset(ADDR_Frameset_6a0ef);
	} else if (t == hit) {
		set_interaction(OBJ_INTERACTION_4F);
		set_frameset(ADDR_Frameset_6a0c3);
	} else if (t == static_cast<uint8_t>(hit - 1)) {
		set_interaction(OBJ_INTERACTION_50);
		play_sfx(SFX_FAT_WALK);
	} else if (t == end) {
		rest(false);
	}
}

void HiddenFigure::right_slam()
{
	uint8_t &grab = mem_.right_hand_grab();
	if (grab) {
		if (grab != 0x80) {
			--grab;
			return;
		}
		set_update(R_HOLD);
		flags() |= OBJFLAG_PRIORITY;
		set_frameset(ADDR_Frameset_6a11c);
		return;
	}
	if (uint8_t s = state()) {
		state() = 0;
		if ((s & ~1) == OBJSTATE_ATTACKED_LEFT_START) {
			mem_.hidden_figure_grab() = 0x0a;
			mem_.left_hand_grab() = 0x0a;
			mem_.right_hand_grab() = 0x0a;
			return;
		}
	}
	if (mem_.hidden_figure_hands_attack() == 0x08) {
		move_x(ADDR_Data_4c760);
		move_y(ADDR_Data_4c800);
		switch (var2()) {
		case 0x13:
			play_sfx(SFX_0D0);
			set_frameset(ADDR_Frameset_6a119);
			return;
		case 0x4e:
			set_frameset(ADDR_Frameset_6a0cf);
			return;
		case 0x5f:
			rest(true);
			return;
		}
		return;
	}
	move_x(ADDR_Data_4c480);
	move_y(mem_.hidden_figure_hands_attack() == 0x07 ? ADDR_Data_4c600 : ADDR_Data_4c400);
	switch (var2()) {
	case 0x13:
		play_sfx(SFX_0D1);
		set_frameset(ADDR_Frameset_6a119);
		return;
	case 0x62:
		set_frameset(ADDR_Frameset_6a0cf);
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
			stop_sfx(mem_);
			set_frameset(right ? ADDR_Frameset_6a0b7 : ADDR_Frameset_6a0b2);
			return;
		}
		mem_.hidden_figure_swept() = 0x01;
		state() = 0;
	}
	move_x(right ? ADDR_Data_4c300 : ADDR_Data_4c200);
	move_y(ADDR_Data_4c280);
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
	if (!mem_.hidden_figure_hands_fall())
		return;
	set_frameset(right ? ADDR_Frameset_6a0c8 : ADDR_Frameset_6a0bc);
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
	mem_.scy() = static_cast<uint8_t>(mem_.hidden_figure_scy() + mem_.scy_shake());
	mem_.scx() = mem_.hidden_figure_scx();
	uint8_t s = state();
	if (s != OBJSTATE_SPECIAL_1 && !(mem_.global_counter() & 0x0f))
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
	mem_.hidden_figure_carries_wario() = 0;
	state() = OBJSTATE_SPECIAL_1;
	set_frameset(facing_right() ? ADDR_Frameset_6a0d4 : ADDR_Frameset_6a0fe);
}

void HiddenFigure::carried(Side facing)
{
	mem_.hidden_figure_carries_wario() = 0x01;
	state() = by_side(facing, OBJSTATE_48, OBJSTATE_49);
	flags() |= OBJFLAG_GRABBED;
}

// grabbed: turns with Wario
void HiddenFigure::carry(Side facing)
{
	const Side wario = mem_.direction() ? RIGHT : LEFT;
	if (facing != wario)
		carried(wario);
	held(wario);
}

// Wario lifts it over his head
void HiddenFigure::lift(Side facing)
{
	mem_.hidden_figure_carries_wario() = 0x01;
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
	bool right = mem_.cur_obj_id() == HIDDEN_FIGURE_RIGHT_HAND;
	const uint16_t home_y = mem_.hand_home_y(right), home_x = mem_.hand_home_x(right);
	if (y() == home_y && x() == home_x) {
		hand_hit(right) = 0;
		rest(right);
		return;
	}
	if (y() != home_y)
		move_up();
	if (x() != home_x)
		move(x() < home_x ? RIGHT : LEFT);
	if (mem_.global_counter() & 0x03)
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
	state_duration() = mem_.hidden_figure_carries_wario() == 0x01 ? 1 : 70;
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
