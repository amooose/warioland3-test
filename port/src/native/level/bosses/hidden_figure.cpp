// Hidden Figure (hidden_figure.asm): the final boss. The body picks its
// attacks (shaking the screen, slamming and sweeping with its hands,
// grabbing Wario), its face shows where Wario is and is hit by the hands
// Wario throws at it, and the hands fight and can be stunned, carried and
// thrown. The body keeps the battle's state in w1d14b-w1d162. See
// object.hpp.
#include "../object_engine/shared_states.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t HF(uint16_t offset) { return static_cast<uint16_t>(ADDR_HiddenFigureFunc + offset); }
constexpr uint16_t LH(uint16_t offset) { return static_cast<uint16_t>(ADDR_HiddenFigureLeftHandFunc + offset); }
constexpr uint16_t RH(uint16_t offset) { return static_cast<uint16_t>(ADDR_HiddenFigureRightHandFunc + offset); }
constexpr uint16_t FACE(uint16_t offset) { return static_cast<uint16_t>(ADDR_HiddenFigureFaceFunc + offset); }

constexpr uint16_t START = HF(0x4d); // .Func_4cb9e
constexpr uint16_t MAIN = HF(0x73); // .Func_4cbc4
constexpr uint16_t DEFEATED = HF(0x26b); // .Func_4cdbc
constexpr uint16_t CRUMBLE = HF(0x2b0); // .Func_4ce01

constexpr uint16_t FACE_HURT = FACE(0xcc); // .Func_4cf13
constexpr uint16_t FACE_DEFEATED = FACE(0xf8); // .Func_4cf3f
constexpr uint16_t FACE_LAUGH = FACE(0x10e); // .Func_4cf55

constexpr uint16_t L_REST = LH(0x1c); // .Func_4d0c7
constexpr uint16_t L_STING = LH(0xb9); // .Func_4d164
constexpr uint16_t L_BACK = LH(0xf3); // .Func_4d19e
constexpr uint16_t L_SLAM = LH(0x106); // .Func_4d1b1
constexpr uint16_t L_SWEEP = LH(0x21d); // .Func_4d2c8
constexpr uint16_t L_HOLD = LH(0x2ce); // .Func_4d379
constexpr uint16_t L_DEFEATED = LH(0x2d4); // .Func_4d37f
constexpr uint16_t L_RISE = LH(0x2f0); // .Func_4d39b

constexpr uint16_t R_REST = RH(0x1c); // .Func_4d3c8
constexpr uint16_t R_STING = RH(0xb9); // .Func_4d465
constexpr uint16_t R_BACK = RH(0xf3); // .Func_4d49f
constexpr uint16_t R_SLAM = RH(0x106); // .Func_4d4b2
constexpr uint16_t R_SWEEP = RH(0x1c5); // .Func_4d571
constexpr uint16_t R_HOLD = RH(0x276); // .Func_4d622
constexpr uint16_t R_DEFEATED = RH(0x27c); // .Func_4d628
constexpr uint16_t R_SINK = RH(0x298); // .Func_4d644
constexpr uint16_t STUNNED = RH(0x2a9); // .Func_4d655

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
	void face_laugh_start(uint16_t page); // Func_4ce39, with h's page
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
	uint8_t next_offset(Byte index, uint16_t offsets);
	void attack(uint8_t next, uint8_t which); // .Func_4cce2, .Func_4cd45
	void hand_attack(uint16_t data, uint16_t hand, uint8_t next, uint8_t which); // .Func_4ccf6, .Func_4cd59
	void wait_hand(uint16_t hand); // .Func_4cd28, .Func_4cd8b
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
	for (int i = 0; i < 7; i++)
		mem_[w1d14b + i] = 0;
	mem_.unk_1d15a() = 0x04;
	for (int i = 1; i <= 7; i++)
		mem_[w1d15a + i] = 0;
	mem_.unk_1d162() = 0x02;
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
uint8_t HiddenFigure::next_offset(Byte index, uint16_t offsets)
{
	uint8_t c = static_cast<uint8_t>(index + offsets);
	uint16_t page = offsets & 0xff00;
	RomPtr table(gb_, BANK_HiddenFigureFunc, page); // the offsets, in its own bank
	uint8_t a = table[c];
	if (a == 0x80)
		return table[static_cast<uint8_t>(c - 1)];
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
	mem_.unk_c08b() = static_cast<uint8_t>(mem_.unk_c08b() + a);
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
	mem_.unk_1d14b() = which;
}

// the hand's attack, shaking the screen; then waits for the hand, if it's
// stunned
void HiddenFigure::hand_attack(uint16_t data, uint16_t hand, uint8_t next, uint8_t which)
{
	shake_y(ADDR_Data_4c000);
	shake_x(data);
	if (!count_down())
		return;
	mem_.unk_1d14b() = 0x00;
	if (!mem_[hand]) {
		state_duration() = 30;
		var1() = 0;
		return;
	}
	state_duration() = 4;
	var1() = next;
	mem_.unk_1d14b() = which;
}

void HiddenFigure::wait_hand(uint16_t hand)
{
	if (!mem_.unk_1d15a()) { // beaten
		set_update(DEFEATED);
		state_duration() = 130;
		mem_.unk_1d14b() = 0x06;
		return;
	}
	if (mem_[hand])
		return;
	if (!count_down())
		return;
	state_duration() = 30;
	var1() = 6;
	mem_.unk_1d14b() = 0x00;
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
		if (!mem_.unk_1d15e() && --state_duration())
			return;
		var1() = 1;
		return;
	case P_PICK: { // picks the next attack
		state_duration() = 1;
		uint8_t count = mem_.unk_1d160();
		uint8_t next;
		if (count >= 0x02 || mem_.unk_1d15e()) {
			mem_.unk_1d15e() = 0;
			mem_.unk_1d160() = 0;
			next = 0x06;
		} else {
			next = mem_.wario_screen_x_pos() < 0x58 ? 0x02 : 0x04;
			mem_.unk_1d160() = static_cast<uint8_t>(count + 1);
		}
		var1() = next;
		++mem_.unk_1d161();
		return;
	}
	case P_SHAKE_START: {
		if (mem_.unk_1d15c() || mem_.unk_1d15b())
			return;
		if (!count_down())
			return;
		state_duration() = 128;
		var1() = 7;
		var2() = 0;
		var3() = 0;
		uint8_t which = 0x03;
		uint8_t lives = mem_.unk_1d15a();
		if (lives != 0x04) {
			bool random = true;
			uint8_t wario_x = mem_.wario_screen_x_pos();
			if (lives < 0x03 && wario_x >= 0x30 && wario_x < 0x80 && !(mem_.unk_1d161() & 1)) {
				state_duration() = 96;
				which = 0x08;
				random = false;
			}
			if (random && !(mem_[rDIV] & 1))
				which = 0x07;
		}
		mem_.unk_1d14b() = which;
		return;
	}
	case P_SHAKE: {
		uint8_t &grab = mem_.unk_1d14e();
		if (grab) {
			if (grab != 0x80) {
				--grab;
				return;
			}
			state_duration() = 160;
			var1() = 8;
			return;
		}
		uint8_t which = mem_.unk_1d14b();
		shake_y(which == 0x07 ? ADDR_Data_4c580 : which == 0x08 ? ADDR_Data_4c680 : ADDR_Data_4c180);
		if (!count_down())
			return;
		state_duration() = 30;
		var1() = 0;
		mem_.unk_1d14b() = 0x00;
		if (mem_.unk_1d15a() != 1)
			return;
		if (!--mem_.unk_1d162()) {
			mem_.unk_1d162() = 0x02;
			return;
		}
		var1() = 6;
		++mem_.unk_1d161();
		return;
	}
	case P_LEFT_START:
		attack(0x03, 0x01);
		return;
	case P_RIGHT_START:
		attack(0x05, 0x02);
		return;
	case P_LEFT:
		hand_attack(ADDR_Data_4c080, w1d14c, 0x09, 0x04);
		return;
	case P_RIGHT:
		hand_attack(ADDR_Data_4c100, w1d14d, 0x0a, 0x05);
		return;
	case P_LEFT_WAIT:
		wait_hand(w1d14c);
		return;
	case P_RIGHT_WAIT:
		wait_hand(w1d14d);
		return;
	default:
		unrealistic();
		return;
	}
}

void HiddenFigure::defeated()
{
	hold();
	flash_pals();
	if (mem_.unk_1d14c() || mem_.unk_1d14d())
		return;
	if (!count_down()) {
		if (!(state_duration() & 0x3f))
			play_sfx(SFX_0CE);
		return;
	}
	state_duration() = 130;
	var1() = 0;
	set_update(CRUMBLE);
	mem_.unk_1d15f() = 0x01;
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
		pals = mem_.unk_1d15a() < 0x02 ? ADDR_Pals_4d01b : ADDR_Pals_4d07b;
	}
	set_bg_pals(pals, 6, 0);
}

void HiddenFigure::set_pals()
{
	set_bg_pals(mem_.unk_1d15a() < 0x02 ? ADDR_Pals_4d01b : ADDR_Pals_4d07b, 6, 0);
}

// --- the face ---

// laughs (Wario grabbed); the update function goes to h's page
// bug: from the face, h is still w1d14e's page, so the laugh state never
// takes (docs/ASM_BUGS.md)
void HiddenFigure::face_laugh_start(uint16_t page)
{
	state_duration() = 60;
	mem_.object(page).set_update_function(FACE_LAUGH);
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
	if (mem_.unk_1d14e() == 0x80) {
		face_laugh_start(w1d14e & 0xff00);
		return;
	}
	uint8_t s = state();
	if (!s) {
		if (mem_.cur_obj_frameset_offset() != 0x04 || frame_duration())
			return;
		if (mem_.unk_1d14c() || mem_.unk_1d14d() || mem_.unk_1d15a() == 1) {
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
	mem_.unk_1d151() = 0x01;
	uint8_t &lives = mem_.unk_1d15a();
	if (!lives)
		return;
	if (--lives) {
		if (lives == 1)
			play_music2(mem_, MUSIC_HIDDEN_FIGURE_BATTLE_2);
		return;
	}
	set_update(FACE_DEFEATED);
	flags() |= 1 << 3;
	mem_.unk_1d151() = 0;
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
	mem_.unk_1d151() = 0;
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

// keeps its starting position (w1d152 / w1d156)
void HiddenFigure::hand_start(bool right)
{
	set_update(right ? R_REST : L_REST);
	uint16_t start = right ? w1d156 : w1d152;
	mem_.word(start) = mem_.cur_obj_y();
	mem_.word(start + 2) = mem_.cur_obj_x();
}

// waits for the body's attack (w1d14b)
void HiddenFigure::hand_rest(bool right)
{
	no_actions();
	flags() &= ~OBJFLAG_NO_COLLISION;
	uint16_t update;
	uint16_t frameset = right ? ADDR_Frameset_6a0fe : ADDR_Frameset_6a0d4;
	uint8_t which = mem_.unk_1d14b();
	if (which == (right ? 0x02 : 0x01)) { // sweeps
		mem_.unk_1d151() = 0x01;
		update = right ? R_SWEEP : L_SWEEP;
		frameset = right ? ADDR_Frameset_6a145 : ADDR_Frameset_6a13a;
	} else if (which == 0x03 || which == 0x07 || which == 0x08) { // slams
		set_box(OBJ_INTERACTION_4F, 0xe0, 0x00, right ? 0xff : 0xf4, right ? 0x0b : 0x00);
		update = right ? R_SLAM : L_SLAM;
		frameset = right ? ADDR_Frameset_6a0c8 : ADDR_Frameset_6a0bc;
	} else if (which == (right ? 0x04 : 0x05)) { // stuck in the ground
		set_interaction(OBJ_INTERACTION_FULL_STING);
		mem_[right ? w1d15b : w1d15c] = 0x01;
		state_duration() = mem_.unk_1d15a() == 1 ? 0x1e : 0x3c;
		update = right ? R_STING : L_STING;
	} else if (which == 0x06) { // beaten
		flags() |= 1 << 3;
		update = right ? R_DEFEATED : L_DEFEATED;
	} else {
		if (!mem_.unk_1d151())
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
		if (mem_.unk_1d15a() && mem_.unk_1d14b() != 0x00)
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
	mem_[right ? w1d15b : w1d15c] = 0;
	rest(right);
}

void HiddenFigure::hand_back(bool right)
{
	move_y(ADDR_Data_4c500);
	if (var3() != 58)
		return;
	mem_.unk_1d151() = 0;
	rest(right);
}

void HiddenFigure::left_slam()
{
	uint8_t &grab = mem_.unk_1d14f();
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
			mem_.unk_1d14e() = v;
			mem_.unk_1d14f() = v;
			mem_.unk_1d150() = v;
			return;
		}
	}
	uint8_t hit, end;
	if (mem_.unk_1d14b() == 0x08) {
		move_x(ADDR_Data_4c700);
		move_y(ADDR_Data_4c800);
		hit = 0x4e;
		end = 0x5f;
	} else {
		move_x(ADDR_Data_4c380);
		move_y(mem_.unk_1d14b() == 0x07 ? ADDR_Data_4c600 : ADDR_Data_4c400);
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
	uint8_t &grab = mem_.unk_1d150();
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
			mem_.unk_1d14e() = 0x0a;
			mem_.unk_1d14f() = 0x0a;
			mem_.unk_1d150() = 0x0a;
			return;
		}
	}
	if (mem_.unk_1d14b() == 0x08) {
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
	move_y(mem_.unk_1d14b() == 0x07 ? ADDR_Data_4c600 : ADDR_Data_4c400);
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
			mem_[right ? w1d14d : w1d14c] = 1;
			state_duration() = 1;
			stop_sfx(mem_);
			set_frameset(right ? ADDR_Frameset_6a0b7 : ADDR_Frameset_6a0b2);
			return;
		}
		mem_.unk_1d15e() = 0x01;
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
	if (!mem_.unk_1d15f())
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
	mem_.scy() = static_cast<uint8_t>(mem_.unk_c08a() + mem_.scy_shake());
	mem_.scx() = mem_.unk_c08c();
	uint8_t s = state();
	if (s != OBJSTATE_SPECIAL_1 && !(mem_.global_counter() & 0x0f))
		play_sfx(SFX_06A);
	if (s >= 96) {
		unrealistic();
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
	mem_.unk_1d15d() = 0;
	state() = OBJSTATE_SPECIAL_1;
	set_frameset(facing_right() ? ADDR_Frameset_6a0d4 : ADDR_Frameset_6a0fe);
}

void HiddenFigure::carried(Side facing)
{
	mem_.unk_1d15d() = 0x01;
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
	mem_.unk_1d15d() = 0x01;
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
	uint16_t start = right ? w1d156 : w1d152;
	uint8_t e = mem_[start + 0], d = mem_[start + 1], c = mem_[start + 2], b = mem_[start + 3];
	if (mem_.cur_obj_y().lo() == e && mem_.cur_obj_y().hi() == d && mem_.cur_obj_x().lo() == c && mem_.cur_obj_x().hi() == b) {
		mem_[right ? w1d14d : w1d14c] = 0;
		rest(right);
		return;
	}
	// the x position through the page in h (wCurObj's either way)
	uint16_t page = wCurObjYPos & 0xff00;
	if (mem_.cur_obj_y().lo() != e || mem_.cur_obj_y().hi() != d)
		move_up();
	uint8_t hi = mem_.object(page).x().hi(), lo = mem_.object(page).x().lo();
	if (hi != b || lo != c) {
		if (hi != b ? hi < b : lo < c)
			move_right();
		else
			move_left();
	}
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
	state_duration() = mem_.unk_1d15d() == 0x01 ? 1 : 70;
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

} // namespace wl3::level

using wl3::level::HiddenFigure;

PORT_EX(HiddenFigureFunc, 0, ALL_REGISTERS) { HiddenFigure(gb).start(); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cb9e, 0, ALL_REGISTERS) { HiddenFigure(gb).wait_start(); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cbc4, 0, ALL_REGISTERS) { HiddenFigure(gb).main(); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cbe8, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_RELEASE); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cbf5, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_WAIT); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cc05, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_PICK); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cc3c, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_SHAKE_START); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cc87, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_SHAKE); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cce2, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_LEFT_START); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4ccf6, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_LEFT); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cd28, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_LEFT_WAIT); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cd45, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_RIGHT_START); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cd59, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_RIGHT); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cd8b, 0, ALL_REGISTERS) { HiddenFigure(gb).run(wl3::level::P_RIGHT_WAIT); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4cdbc, 0, ALL_REGISTERS) { HiddenFigure(gb).defeated(); }
PORT_LOCAL_EX(HiddenFigureFunc, Func_4ce01, 0, ALL_REGISTERS) { HiddenFigure(gb).crumble(); }
PORT_EX(Func_4ce39, 0, ALL_REGISTERS) { HiddenFigure(gb).face_laugh_start(static_cast<uint16_t>(gb->cpu.h << 8)); }
PORT_EX(Func_4cf70, 0, ALL_REGISTERS) { HiddenFigure(gb).shake_y(REG_BC(gb)); }
PORT_EX(Func_4cf87, 0, ALL_REGISTERS) { HiddenFigure(gb).shake_x(REG_BC(gb)); }
PORT_EX(Func_4cf9e, 0, ALL_REGISTERS) { HiddenFigure(gb).move_y(REG_BC(gb)); }
PORT_EX(Func_4cfbf, 0, ALL_REGISTERS) { HiddenFigure(gb).move_x(REG_BC(gb)); }
PORT_EX(Func_4cfe0, 0, ALL_REGISTERS) { HiddenFigure(gb).flash_pals(); }
PORT_EX(Func_4d005, 0, ALL_REGISTERS) { HiddenFigure(gb).set_pals(); }

PORT_EX(HiddenFigureFaceFunc, 0, ALL_REGISTERS) { HiddenFigure(gb).face(); }
PORT_LOCAL_EX(HiddenFigureFaceFunc, Func_4cf13, 0, ALL_REGISTERS) { HiddenFigure(gb).face_hurt(); }
PORT_LOCAL_EX(HiddenFigureFaceFunc, Func_4cf3f, 0, ALL_REGISTERS) { HiddenFigure(gb).face_defeated(); }
PORT_LOCAL_EX(HiddenFigureFaceFunc, Func_4cf55, 0, ALL_REGISTERS) { HiddenFigure(gb).face_laugh(); }

PORT_EX(HiddenFigureLeftHandFunc, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_start(false); }
PORT_LOCAL_EX(HiddenFigureLeftHandFunc, Func_4d0c7, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_rest(false); }
PORT_LOCAL_EX(HiddenFigureLeftHandFunc, Func_4d164, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_sting(false); }
PORT_LOCAL_EX(HiddenFigureLeftHandFunc, Func_4d19e, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_back(false); }
PORT_LOCAL_EX(HiddenFigureLeftHandFunc, Func_4d1b1, 0, ALL_REGISTERS) { HiddenFigure(gb).left_slam(); }
PORT_LOCAL_EX(HiddenFigureLeftHandFunc, Func_4d2c8, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_sweep(false); }
PORT_LOCAL_EX(HiddenFigureLeftHandFunc, Func_4d379, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_hold(); }
PORT_LOCAL_EX(HiddenFigureLeftHandFunc, Func_4d37f, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_defeated(false); }
PORT_LOCAL_EX(HiddenFigureLeftHandFunc, Func_4d39b, 0, ALL_REGISTERS) { HiddenFigure(gb).left_rise(); }

PORT_EX(HiddenFigureRightHandFunc, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_start(true); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d3c8, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_rest(true); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d465, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_sting(true); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d49f, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_back(true); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d4b2, 0, ALL_REGISTERS) { HiddenFigure(gb).right_slam(); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d571, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_sweep(true); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d622, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_hold(); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d628, 0, ALL_REGISTERS) { HiddenFigure(gb).hand_defeated(true); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d644, 0, ALL_REGISTERS) { HiddenFigure(gb).right_sink(); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d655, 0, ALL_REGISTERS) { HiddenFigure(gb).stunned(); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d73e, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_SPECIAL_2); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d750, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d7dc, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_00); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d7e6, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_LAND); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d7fd, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_WALK); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d824, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d83a, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d844, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d859, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_14); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d861, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_15); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d86f, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d876, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d87d, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d88b, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d899, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d8b1, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d8c9, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_19); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d8d8, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_49); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d8e1, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_18); }
PORT_LOCAL_EX(HiddenFigureRightHandFunc, Func_4d8f0, 0, ALL_REGISTERS) { HiddenFigure(gb).run_hand(OBJSTATE_48); }
