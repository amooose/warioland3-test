// Shoot (shoot.asm): the football boss. Shoot jumps about the pitch;
// stomped on he curls into a ball Wario can kick into the net, and as
// Ball o' String Wario he kicks Wario into Wario's own net, where GK
// Tortoise the goalkeeper ducks or catches him. Three goals each way; the
// goal counters show them. And GK Tortoise's platform, and the routines
// that move Wario along with a kick. See object.hpp.
#include "../object_engine/shared_states.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t SH(uint16_t offset) { return static_cast<uint16_t>(ADDR_ShootFunc + offset); }
constexpr uint16_t GK(uint16_t offset) { return static_cast<uint16_t>(ADDR_GKTortoiseFunc + offset); }

constexpr uint16_t START_WAIT = SH(0x55); // .StartWait
constexpr uint16_t TAUNT = SH(0x64); // .Taunt
constexpr uint16_t MAIN = SH(0x106); // .Main
constexpr uint16_t BALL_FORM = SH(0x40b); // .BallForm
constexpr uint16_t DEFEAT_RISE = SH(0x777); // .DefeatRise
constexpr uint16_t DEFEAT_SUSPEND = SH(0x79e); // .DefeatSuspendAndFall

constexpr uint16_t GK_MAIN = GK(0x42); // .Main

constexpr uint16_t PLATFORM_MOVE_LEFT = ADDR_GKTortoisePlatformFunc + 0x35; // .MoveLeft
constexpr uint16_t PLATFORM_MOVE_UP_AND_DOWN = ADDR_GKTortoisePlatformFunc + 0x58; // .MoveUpAndDown

constexpr uint16_t SHOOT_UPDATE_SCORE = ADDR_ShootGoalCounterFunc + 0x20; // .UpdateScore
constexpr uint16_t WARIO_UPDATE_SCORE = ADDR_WarioGoalCounterFunc + 0x20; // .UpdateScore

// wShootBallState
constexpr uint8_t SHOOTBALL_WARIO_KICKED = 5;
constexpr uint8_t SHOOTBALL_WARIO_GOAL = 6;

// Shoot's var1
constexpr uint8_t SHOOTPHASE_STANDING = 0;
constexpr uint8_t SHOOTPHASE_JUMPING_UP = 1;
constexpr uint8_t SHOOTPHASE_JUMPING_DOWN = 2;
constexpr uint8_t SHOOTPHASE_BETWEEN_JUMPS = 3;
constexpr uint8_t SHOOTPHASE_TURNING = 4;
constexpr uint8_t SHOOTPHASE_PREKICK_JUMP = 5;
constexpr uint8_t SHOOTPHASE_PREKICK_ANIMATION = 6;
constexpr uint8_t SHOOTPHASE_KICKING = 7;
constexpr uint8_t SHOOTPHASE_SCORE_GOAL = 8;
constexpr uint8_t SHOOTPHASE_WON = 9;

// GK Tortoise's var1
enum GKPhase : uint8_t {
	GK_WAITING, GK_WATCHING, GK_STOOD_BACK, GK_CAUGHT, GK_CARRY_SHOOT,
	GK_THROW_WARIO, GK_CARRY_WARIO, GK_DUCKING, GK_DEFEATED, GK_THROW_SHOOT,
};

constexpr uint8_t NUM_SHOOT_GOALS_NEEDED = 3;
constexpr uint8_t NUM_WARIO_GOALS_NEEDED = 3;

constexpr uint8_t SHOOT_TAUNT_DURATION = 80;
constexpr uint8_t SHOOT_IDLE_DURATION = 27;
constexpr uint8_t SHOOT_JUMP_UP_DURATION = 22;
constexpr uint8_t SHOOT_TURN_AROUND_DURATION = 42;
constexpr uint8_t SHOOT_DEFEAT_RISE_DURATION = 28;
constexpr uint8_t SHOOT_DEFEAT_SUSPENDED_DURATION = 70;

class Shoot : public SharedStates {
public:
	explicit Shoot(GB *gb) : SharedStates(gb, BANK_ShootFunc) {}

	void start(); // ShootFunc
	void start_wait(); // .StartWait
	void taunt(); // .Taunt
	void main(); // .Main
	void run(uint8_t phase);
	void move_wario_ball_after_kick(); // .MoveWarioBallAfterKick
	void prekick_x_movement(); // .DoPreKickingXMovement
	void move_left_or_right(); // .MoveLeftOrRight
	void ball_form(); // .BallForm
	void run_ball(uint8_t which);
	void defeat_rise(); // .DefeatRise
	void defeat_suspend(); // .DefeatSuspendAndFall
	void ball_move(); // .Func_56cdb

	// DoPreKickingJumpYMovement, ApplyYOffsetOnKickedWarioBall, Func_5725b
	void prekick_y_movement(uint16_t offsets);
	void kicked_ball_y_offset(uint16_t offsets);
	void move_wario_up_by_neg(uint8_t b);

	void goal_counter(uint16_t update); // ShootGoalCounterFunc, WarioGoalCounterFunc
	void update_score(uint16_t goals, bool shoot); // .UpdateScore

private:
	void set_standing(); // .set_standing
	void set_jumping_up(uint16_t frameset); // .set_jumping_up
	void out_of_ball(bool vdir); // .asm_566b7 / .asm_566bd
	void interacted_with_ball_wario(); // .interacted_with_ball_wario
	void stepped_on(); // .stepped_on
	void still_more_goals_needed(); // .still_more_goals_needed
	bool ground_below(uint8_t offset);
	void return_to_regular_form(); // .return_to_regular_form
	void stay_curled(); // .Func_56b47
	void bump(Side to); // .asm_56bc0
	void kick(Side to); // .asm_56c25
	void curl_up(); // .Func_56b2a
	void kicked(); // .Func_56c49
	void in_net(); // .Func_56d1c
	void slide_and_stop(Side side);
	void set_defeated(); // .set_defeated
	uint8_t kick_offset(uint16_t offsets);
};

class GKTortoise : public SharedStates {
public:
	explicit GKTortoise(GB *gb) : SharedStates(gb, BANK_ShootFunc) {}

	void start(); // GKTortoiseFunc
	void main(); // .Main
	void run(uint8_t phase);
	void platform(); // GKTortoisePlatformFunc
	void platform_move_left(); // .MoveLeft
	void platform_move_up_and_down(); // .MoveUpAndDown

private:
	void set_ducking(); // .set_ducking
	void catch_ball(); // .asm_56fd2
	ObjectSlot shoot(); // .GetShootPosPtr
	void stop_shoot(); // .Func_57170
	void shoot_to(int dy, int dx);
	void wario_to(int dy, int dx);
	void stand_back(); // .asm_56f7d
	void reset(); // .asm_57009
	void phase_56f2e(); // .Func_56f2e
	bool frame_ended(uint8_t &offset);
};

} // namespace

// --- Shoot ---

void Shoot::start()
{
	mem_.is_boss_battle() = TRUE;
	stop_music2(mem_);
	mem_.shoot_can_turn_around() = 0;
	mem_.shoot_ball_state() = 0;
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(START_WAIT);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	substate() |= OBJSUBFLAG_UNK_4;
	substate() = (substate() & OBJSUBFLAGS_MASK) | 0x5;
	set_sides(-8, 7);
	set_bottom(-8);
	set_frameset(ADDR_Frameset_69f7c);
	state_duration() = SHOOT_TAUNT_DURATION;
	// 32 pixels up and 96 pixels right
	var2() = 32;
	move_up_by_var2();
	var2() = 96;
	move_right_by_var2();
}

void Shoot::start_wait()
{
	if (!(flags() & OBJFLAG_ON_SCREEN))
		return;
	set_update(TAUNT);
}

void Shoot::set_standing()
{
	bool right = facing_right();
	if (right)
		substate() |= OBJSUBFLAG_VDIR;
	else
		substate() &= ~OBJSUBFLAG_VDIR;
	set_frameset(right ? ADDR_Frameset_6a03a : ADDR_Frameset_6a022);
	state_duration() = SHOOT_IDLE_DURATION;
	var1() = SHOOTPHASE_STANDING;
	var2() = 1; // the jump's x speed
}

void Shoot::set_jumping_up(uint16_t frameset)
{
	set_frameset(frameset);
	state_duration() = SHOOT_JUMP_UP_DURATION;
	var1() = SHOOTPHASE_JUMPING_UP;
	var3() = 0;
	play_sfx(SFX_0C8);
}

void Shoot::taunt()
{
	// a sound every 16 frames
	if (!(mem_.global_counter() & 0x0f))
		play_sfx(SFX_0C6);
	if (!count_down())
		return;
	set_update(MAIN);
	set_interaction(OBJ_INTERACTION_SHOOT);
	mem_.shoot_ball_state() = 0x01;
	mem_.boss_state() = BOSS_REGULAR;
	home::update_level_music(gb_);
	set_standing();
}

// jumps out of the ball, vdir its direction
void Shoot::out_of_ball(bool vdir)
{
	state() = 0;
	if (vdir)
		substate() |= OBJSUBFLAG_VDIR;
	else
		substate() &= ~OBJSUBFLAG_VDIR;
	uint16_t frameset = facing_right() ? ADDR_Frameset_6a03a + 2 : ADDR_Frameset_6a022 + 2;
	var2() = 2; // out of the ball's x speed
	set_jumping_up(frameset);
}

// grabbed Ball o' String Wario: jumps up with him, to kick him
void Shoot::interacted_with_ball_wario()
{
	state() = 0;
	var3() = 0;
	var2() = 16;
	move_up_by_var2();
	set_frameset(ADDR_Frameset_69ffd);
	var1() = SHOOTPHASE_PREKICK_JUMP;
	var2() = 1; // the pre-kick x speed
	// Wario 16 pixels below
	uint8_t lo = mem_.cur_obj_y().lo();
	mem_.wario_y().lo() = static_cast<uint8_t>(lo + 16);
	mem_.wario_y().hi() = static_cast<uint8_t>(mem_.wario_y().hi() + (lo + 16 > 0xff));
	mem_.wario_x().lo() = mem_.cur_obj_x().lo();
	play_sfx(SFX_FAT_WALK);
	face(RIGHT);
	// bug (docs/ASM_BUGS.md): meant to compare the x position with 123, it compares a, the
	// low byte of SFX_FAT_WALK, so it always sets the direction right
	if ((SFX_FAT_WALK & 0xff) < 123)
		substate() |= OBJSUBFLAG_VDIR;
	else
		substate() &= ~OBJSUBFLAG_VDIR;
}

// stomped on: curls into a ball
void Shoot::stepped_on()
{
	set_frameset(ADDR_Frameset_69f5d);
	set_update(BALL_FORM);
	interaction() = OBJ_INTERACTION_01;
	set_top(-18);
	set_bottom(0);
	ball_form();
}

void Shoot::main()
{
	uint8_t s = state();
	if (!s) {
		run(var1());
		return;
	}
	switch (s) {
	case 0x0e:
		play_sfx(SFX_0C9);
		out_of_ball(!facing_right());
		return;
	case 0x04:
		out_of_ball(true);
		return;
	case 0x05:
		out_of_ball(false);
		return;
	case OBJSTATE_SPECIAL_3:
		interacted_with_ball_wario();
		return;
	}
	s &= 0xfe;
	if (s == OBJSTATE_WOBBLE_LEFT_START || s == OBJSTATE_VANISH_TOUCH) {
		stepped_on();
		return;
	}
	state() = 0;
}

// turns to face Wario (or when it may), else jumps again
void Shoot::still_more_goals_needed()
{
	bool turn = false;
	uint8_t wario_x = mem_.wario_x().lo();
	if (wario_x < 192) {
		bool c = mem_.cur_obj_x().lo() < wario_x;
		turn = facing_right() ? !c : c;
	}
	if (!turn)
		turn = mem_.shoot_can_turn_around();
	bool right = facing_right();
	if (turn) {
		set_frameset(right ? ADDR_Frameset_69f40 : ADDR_Frameset_69f35);
		state_duration() = SHOOT_TURN_AROUND_DURATION;
		var1() = SHOOTPHASE_TURNING;
		mem_.shoot_can_turn_around() = 0;
		return;
	}
	set_frameset(right ? ADDR_Frameset_6a04f : ADDR_Frameset_6a037);
	state_duration() = mem_.wario_goals() ? 2 : 25; // the jumping delay
	var1() = SHOOTPHASE_BETWEEN_JUMPS;
}

// the ground offset pixels below (Func_352b, x as it was)
bool Shoot::ground_below(uint8_t offset)
{
	uint16_t y_pos = static_cast<uint16_t>(y() + offset);
	mem_.pos_y() = y_pos;
	return landing_floor();
}

void Shoot::run(uint8_t phase)
{
	switch (phase) {
	case SHOOTPHASE_STANDING:
		if (!count_down())
			return;
		set_jumping_up(facing_right() ? ADDR_Frameset_6a043 : ADDR_Frameset_6a02b);
		return;
	case SHOOTPHASE_JUMPING_UP:
		if (!count_down()) {
			apply_y_movement(ADDR_Data_603d0);
			move_left_or_right();
			return;
		}
		var1() = SHOOTPHASE_JUMPING_DOWN;
		var3() = 0;
		return;
	case SHOOTPHASE_JUMPING_DOWN: {
		apply_y_movement(ADDR_Data_603e0);
		move_left_or_right();
		look_at(y(), x());
		if (landing_floor()) { // grounded
			stand_on_floor();
			still_more_goals_needed();
			return;
		}
		// lands soon: the landing frames
		uint16_t frameset;
		if (ground_below(16))
			frameset = facing_right() ? ADDR_Frameset_6a04c : ADDR_Frameset_6a034;
		else if (ground_below(32))
			frameset = facing_right() ? ADDR_Frameset_6a049 : ADDR_Frameset_6a031;
		else if (ground_below(48))
			frameset = facing_right() ? ADDR_Frameset_6a046 : ADDR_Frameset_6a02e;
		else
			return;
		set_frameset(frameset);
		return;
	}
	case SHOOTPHASE_BETWEEN_JUMPS:
		if (!count_down())
			return;
		set_standing();
		return;
	case SHOOTPHASE_TURNING:
		if (count_down()) {
			set_standing();
			return;
		}
		if (state_duration() == SHOOT_TURN_AROUND_DURATION / 2)
			turn_round();
		return;
	case SHOOTPHASE_PREKICK_JUMP:
		prekick_x_movement();
		prekick_y_movement(ADDR_Data_54000);
		if (mem_.cur_obj_y().lo() < 224)
			return;
		set_frameset(ADDR_Frameset_6a000);
		var1() = SHOOTPHASE_PREKICK_ANIMATION;
		var2() = 16;
		move_down_by_var2();
		// Shoot and Wario at y = 240, Wario at Shoot's x + 8
		mem_.cur_obj_y().lo() = 240;
		mem_.wario_y().lo() = 240;
		mem_.wario_y().hi() = mem_.cur_obj_y().hi();
		mem_.wario_x().lo() = static_cast<uint8_t>(mem_.cur_obj_x().lo() + 8);
		return;
	case SHOOTPHASE_PREKICK_ANIMATION: {
		if (frame_duration())
			return;
		uint8_t offset = mem_.cur_obj_frameset_offset();
		if (offset == 6) { // Wario 8 pixels right
			mem_.wario_x().lo() = static_cast<uint8_t>(mem_.wario_x().lo() + 8);
			play_sfx(SFX_HANG_GRAB);
			return;
		}
		if (offset != 10)
			return;
		var1() = SHOOTPHASE_KICKING;
		set_frameset(ADDR_Frameset_69f54);
		return;
	}
	case SHOOTPHASE_KICKING: {
		if (mem_.shoot_ball_state() == SHOOTBALL_WARIO_KICKED)
			move_wario_ball_after_kick();
		if (frame_duration())
			return;
		uint8_t offset = mem_.cur_obj_frameset_offset();
		if (offset == 4) { // kicks Wario
			mem_.shoot_ball_state() = SHOOTBALL_WARIO_KICKED;
			var3() = 0;
			mem_.auto_move_state() = 0x2 | (1 << 7);
			play_sfx(SFX_034);
			return;
		}
		if (offset != 8)
			return;
		var1() = SHOOTPHASE_SCORE_GOAL;
		set_frameset(ADDR_Frameset_6a00b);
		return;
	}
	case SHOOTPHASE_SCORE_GOAL: {
		if (mem_.shoot_ball_state() != SHOOTBALL_WARIO_GOAL) {
			move_wario_ball_after_kick();
			return;
		}
		// b: the goals now (with 3 already, whatever b held)
		uint8_t goals = gb_->cpu.b;
		if (mem_.shoot_goals() != NUM_SHOOT_GOALS_NEEDED)
			goals = ++mem_.shoot_goals();
		mem_.auto_move_state() = 0x1 | (1 << 7);
		play_sfx(SFX_0C7);
		mem_.shoot_can_turn_around() = TRUE;
		substate() &= ~OBJSUBFLAG_VDIR;
		if (goals != NUM_SHOOT_GOALS_NEEDED) {
			still_more_goals_needed();
			return;
		}
		var1() = SHOOTPHASE_WON;
		return;
	}
	case SHOOTPHASE_WON:
		no_actions();
		return;
	default:
		unrealistic();
		return;
	}
}

void Shoot::move_wario_ball_after_kick()
{
	if (mem_.wario_x().lo() < 237) { // Wario right
		kicked_ball_y_offset(ADDR_Data_54010);
		move_wario_right(3);
		return;
	}
	// in the net: Wario down to the ground
	if (mem_.wario_y().lo() < 240) {
		move_wario_down(3);
		return;
	}
	mem_.shoot_ball_state() = SHOOTBALL_WARIO_GOAL;
}

void Shoot::prekick_x_movement()
{
	if (substate() & OBJSUBFLAG_VDIR) {
		move_right_by_var2();
		move_wario_right(var2());
		return;
	}
	move_left_by_var2();
	move_wario_left(var2());
}

// moves by var2 along its vertical direction, turning at the pitch's ends
void Shoot::move_left_or_right()
{
	uint8_t x_pos = mem_.cur_obj_x().lo();
	if (substate() & OBJSUBFLAG_VDIR) {
		if (x_pos < 219) {
			move_right_by_var2();
			return;
		}
		play_sfx(SFX_08D);
		substate() &= ~OBJSUBFLAG_VDIR;
		if (!facing_right())
			return;
	} else {
		if (x_pos >= 27) {
			move_left_by_var2();
			return;
		}
		play_sfx(SFX_08D);
		substate() |= OBJSUBFLAG_VDIR;
		if (facing_right())
			return;
	}
	mem_.shoot_can_turn_around() = TRUE;
}

// the next of the offsets ($80-terminated: stays on the last)
uint8_t Shoot::kick_offset(uint16_t offsets)
{
	if (var3() + (offsets & 0xff) > 0xff) // the asm stays in its page
		unrealistic();
	const RomPtr table = routines_.rom(offsets);
	const uint8_t a = table[var3()];
	if (a == 0x80) {
		if (!static_cast<uint8_t>(var3() + offsets)) // garbage: no offset before the end
			unrealistic();
		return table[var3() - 1];
	}
	++var3();
	return a;
}

// moves Shoot and Wario by the next offset
void Shoot::prekick_y_movement(uint16_t offsets)
{
	uint8_t a = kick_offset(offsets);
	y() = static_cast<uint16_t>(y() + static_cast<int8_t>(a));
	if (a >= 0x80) {
		move_wario_up_by_neg(a);
		return;
	}
	move_wario_down(a);
	home::handle_downwards_floor_transition(gb_);
}

void Shoot::kicked_ball_y_offset(uint16_t offsets)
{
	move_wario_down(kick_offset(offsets));
	home::handle_downwards_floor_transition(gb_);
}

void Shoot::move_wario_up_by_neg(uint8_t b)
{
	move_wario_up(static_cast<uint8_t>(-b));
	home::handle_upwards_floor_transition(gb_);
}

// --- Shoot, ball form ---

void Shoot::ball_form()
{
	// can't be grabbed in the net
	if (mem_.cur_obj_x().lo() >= 219)
		flags() &= ~OBJFLAG_GRABBED;
	else
		flags() |= OBJFLAG_GRABBED;
	uint8_t s = state();
	if (s > OBJSTATE_FULL_THROW_RIGHT) {
		unrealistic();
		return;
	}
	run_ball(s);
}

void Shoot::return_to_regular_form()
{
	flags() &= ~OBJFLAG_GRABBED;
	set_update(MAIN);
	state() = OBJSTATE_ATTACKED_RIGHT_START;
	substate() &= ~(1 << 7);
	interaction() = OBJ_INTERACTION_SHOOT | HEAVY_OBJ;
	set_top(-32);
	set_bottom(-8);
}

// a ball for a while (var1), wobbling at the end
void Shoot::stay_curled()
{
	if (var3() == 34)
		play_sfx(SFX_075);
	if (!--var1()) {
		return_to_regular_form();
		return;
	}
	uint8_t left = var1();
	bool wobble = false;
	if (left == 0x12) {
		set_frameset(ADDR_Frameset_69f93);
		play_sfx(SFX_0B7);
	} else if (left > 0x12) {
		if (left == 0x64) {
			set_frameset(ADDR_Frameset_69f66);
			wobble = true;
		} else if (left < 0x64) {
			wobble = true;
		}
	}
	if (wobble && !(mem_.global_counter() & 0x0f))
		play_sfx(SFX_06A);
	apply_y_movement_loop(ADDR_Data_60e40);
}

void Shoot::bump(Side to)
{
	no_actions_for(15);
	state() = by_side(to, OBJSTATE_WOBBLE_LEFT, OBJSTATE_WOBBLE_RIGHT);
	set_frameset(ADDR_Frameset_69f5d);
	state_duration() = 4;
	var2() = 2;
	var3() = 0;
}

// Wario kicks it: harder from high up
void Shoot::kick(Side to)
{
	if (to == RIGHT)
		substate() |= OBJSUBFLAG_VDIR;
	else
		substate() &= ~OBJSUBFLAG_VDIR;
	state() = by_side(to, OBJSTATE_ATTACKED_RIGHT, OBJSTATE_ATTACKED_LEFT);
	var3() = 0;
	var2() = mem_.cur_obj_y().lo() < 216 ? 4 : 2;
	set_frameset(to == RIGHT ? ADDR_Frameset_69f9f : ADDR_Frameset_69fa4);
}

void Shoot::set_defeated()
{
	set_frameset(ADDR_Frameset_69f8a);
	state_duration() = SHOOT_DEFEAT_RISE_DURATION;
	set_update(DEFEAT_RISE);
	state() = OBJSTATE_48;
	substate() &= OBJSUBFLAG_UNINITIALISED | OBJSUBFLAG_VDIR | OBJSUBFLAG_HDIR;
	var3() = 0;
	flags() |= OBJFLAG_PRIORITY;
	set_block_object(0x09);
	play_sfx(SFX_0A9);
}

// kicked: rolls along by var2, turning at the pitch's ends
void Shoot::ball_move()
{
	uint8_t x_pos = mem_.cur_obj_x().lo();
	if (substate() & OBJSUBFLAG_VDIR) {
		if (mem_.cur_obj_y().lo() >= 208) { // in the net
			if (x_pos < 243)
				move_right_by_var2();
			return;
		}
		if (x_pos < 219) {
			move_right_by_var2();
			return;
		}
		substate() &= ~OBJSUBFLAG_VDIR;
	} else {
		if (x_pos >= 27) {
			move_left_by_var2();
			return;
		}
		substate() |= OBJSUBFLAG_VDIR;
	}
	mem_.shoot_can_turn_around() = TRUE;
	play_sfx(SFX_01A);
}

void Shoot::curl_up()
{
	state() = OBJSTATE_WALK;
	var3() = 0;
	// the ball's duration ($100, or 160 for the last goal)
	var1() = mem_.wario_goals() < 2 ? 0 : 160;
	set_frameset(ADDR_Frameset_69f5d);
	stay_curled();
}

void Shoot::kicked()
{
	no_actions();
	if (mem_.shoot_can_turn_around()) {
		mem_.shoot_can_turn_around() = FALSE;
		set_frameset(ADDR_Frameset_69f5d);
	}
	ball_move();
	apply_y_movement(var2() == 4 ? ADDR_Data_60e70 : ADDR_Data_60e20);
	if (mem_.cur_obj_y().lo() < 240)
		return;
	mem_.cur_obj_y().lo() = 240;
	if (mem_.shoot_ball_state() == 0x04) {
		if (mem_.wario_goals() == NUM_WARIO_GOALS_NEEDED) {
			set_defeated();
			return;
		}
		mem_.shoot_ball_state() = 0x01;
		return_to_regular_form();
		return;
	}
	if (!(substate() & OBJSUBFLAG_VDIR)) {
		state() = OBJSTATE_WOBBLE_RIGHT_START;
		return;
	}
	if (mem_.cur_obj_x().lo() < 219) {
		state() = OBJSTATE_WOBBLE_LEFT_START;
		return;
	}
	// in the net: a goal
	state() = OBJSTATE_SPECIAL_1;
	mem_.shoot_ball_state() = 0x02;
	play_sfx(SFX_0C7);
	if (mem_.wario_goals() != NUM_WARIO_GOALS_NEEDED) {
		if (++mem_.wario_goals() == NUM_WARIO_GOALS_NEEDED)
			stop_music2(mem_);
	}
	set_frameset(ADDR_Frameset_69f9a);
}

// Until GK Tortoise throws him back
void Shoot::in_net()
{
	no_actions();
	flags() &= ~OBJFLAG_GRABBED;
	if (mem_.shoot_ball_state() != 0x04)
		return;
	set_frameset(ADDR_Frameset_69fa4);
	state() = OBJSTATE_ATTACKED_RIGHT;
	substate() &= ~OBJSUBFLAG_VDIR;
	var3() = 0;
	var2() = mem_.wario_goals() == NUM_WARIO_GOALS_NEEDED ? 0x01 : 0x03;
}

void Shoot::defeat_rise()
{
	no_actions();
	if (!count_down()) {
		apply_y_movement(ADDR_Data_60e90);
		return;
	}
	var3() = 0;
	set_frameset(ADDR_Frameset_69f6f);
	state_duration() = SHOOT_DEFEAT_SUSPENDED_DURATION;
	set_update(DEFEAT_SUSPEND);
}

void Shoot::defeat_suspend()
{
	no_actions();
	if (!state_duration()) { // falls
		apply_y_movement(ADDR_Data_60ea0);
		return;
	}
	if (!count_down())
		return;
	play_sfx(SFX_0A3);
}

void Shoot::slide_and_stop(Side side)
{
	if (var2()) {
		slide(side);
		return;
	}
	state() = OBJSTATE_0F;
}

void Shoot::run_ball(uint8_t which)
{
	switch (which) {
	case OBJSTATE_LAND: curl_up(); return;
	case OBJSTATE_BUMP_LEFT_START:
	case OBJSTATE_WOBBLE_LEFT_START:
	case OBJSTATE_0B: bump(LEFT); return;
	case OBJSTATE_BUMP_RIGHT_START:
	case OBJSTATE_WOBBLE_RIGHT_START:
	case OBJSTATE_0C: bump(RIGHT); return;
	case OBJSTATE_ATTACKED_LEFT_START: kick(RIGHT); return;
	case OBJSTATE_ATTACKED_RIGHT_START: kick(LEFT); return;
	case OBJSTATE_VANISH_TOUCH:
		play_sfx(SFX_014);
		bump(left_of_wario() ? RIGHT : LEFT);
		return;
	case OBJSTATE_STANDING_FALL_START:
	case OBJSTATE_12:
		state() = OBJSTATE_STANDING_FALL;
		var3() = 0;
		return;
	case OBJSTATE_14: enter_tumble(LEFT); return;
	case OBJSTATE_15: enter_tumble(RIGHT); return;
	case OBJSTATE_STUN_LEFT_START: state() = OBJSTATE_STUN_LEFT; return;
	case OBJSTATE_STUN_RIGHT_START: state() = OBJSTATE_STUN_RIGHT; return;
	case OBJSTATE_28:
	case OBJSTATE_29:
		state() = OBJSTATE_SPECIAL_1;
		flags() &= ~OBJFLAG_GRABBED;
		set_frameset(ADDR_Frameset_69f5d);
		return;
	case OBJSTATE_SPECIAL_1: in_net(); return;
	case OBJSTATE_WALK: stay_curled(); return;
	case OBJSTATE_ATTACKED_LEFT:
	case OBJSTATE_ATTACKED_RIGHT: kicked(); return;
	case OBJSTATE_STUN_LEFT: slide_and_stop(LEFT); return;
	case OBJSTATE_STUN_RIGHT: slide_and_stop(RIGHT); return;
	case OBJSTATE_4A:
	case OBJSTATE_4B:
	case OBJSTATE_FULL_THROW_LEFT_START:
	case OBJSTATE_FULL_THROW_RIGHT_START:
	case OBJSTATE_4E:
	case OBJSTATE_4F:
	case OBJSTATE_58:
	case OBJSTATE_59: enter_fall(); return;
	default:
		if (!run_shared(which))
			enter_fall();
		return;
	}
}

// --- Goal counters ---

void Shoot::goal_counter(uint16_t update)
{
	set_update(update);
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	flags() |= OBJFLAG_NO_COLLISION;
	frame() = 0x3c;
	var2() = 88; // $58 pixels up
	move_up_by_var2();
}

void Shoot::update_score(uint16_t goals, bool shoot)
{
	no_actions();
	frame_duration() = 127;
	switch (mem_[goals]) {
	case 1:
		flags() &= ~OBJFLAG_INVISIBLE;
		return;
	case 2:
		frame() = 0x3d;
		return;
	case 3:
		frame() = 0x3e;
		if (shoot)
			mem_.boss_state() = 0;
		return;
	}
}

// --- GK Tortoise ---

void GKTortoise::start()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(GK_MAIN);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	substate() |= OBJSUBFLAG_UNK_4;
	set_sides(-6, 5);
	set_frameset(ADDR_Frameset_69fed);
	var1() = GK_WAITING;
	// 64 pixels right and 16 pixels down
	var2() = 64;
	move_right_by_var2();
	var2() = 16;
	move_down_by_var2();
}

void GKTortoise::set_ducking()
{
	set_frameset(ADDR_Frameset_6a017);
	var1() = GK_DUCKING;
	set_top(-10);
}

void GKTortoise::main()
{
	if (mem_.transformation())
		no_actions();
	// ducks when Shoot kicks Wario towards the net
	if (mem_.shoot_ball_state() == SHOOTBALL_WARIO_KICKED && var1() != GK_DUCKING) {
		set_ducking();
		return;
	}
	run(var1());
}

void GKTortoise::catch_ball()
{
	mem_.shoot_ball_state() = 0x07;
	set_frameset(ADDR_Frameset_69fba);
	var1() = GK_CARRY_WARIO;
	set_top(-20);
	play_sfx(SFX_FAT_WALK);
}

// the first active Shoot. With none, the asm uses where its search ended in
// the last slot (its id, or its flags + 1 if that's an inactive Shoot) as the
// position: an object as far off.
ObjectSlot GKTortoise::shoot()
{
	if (ObjectSlot shoot = mem_.active_object(SHOOT))
		return shoot;
	const ObjectSlot last = mem_.object_slot(NUM_OBJECTS - 1);
	return mem_.object(static_cast<uint16_t>(last.addr() + (last.id() == SHOOT ? OBJ_FLAGS + 1 : OBJ_ID) - OBJ_Y_POS));
}

// stops the first active Shoot's actions for 8 frames
void GKTortoise::stop_shoot()
{
	if (ObjectSlot shoot = mem_.active_object(SHOOT))
		shoot.action() = (1 << NO_ACTIONS_F) | 8;
}

// Shoot's position: GK Tortoise's, offset
void GKTortoise::shoot_to(int dy, int dx)
{
	const ObjectSlot moved = shoot();
	uint16_t y_pos = static_cast<uint16_t>(y() + dy);
	uint16_t x_pos = static_cast<uint16_t>(x() + dx);
	moved.y() = y_pos;
	moved.x() = x_pos;
}

// Wario's position: GK Tortoise's, offset
void GKTortoise::wario_to(int dy, int dx)
{
	uint16_t y_pos = static_cast<uint16_t>(y() + dy);
	uint16_t x_pos = static_cast<uint16_t>(x() + dx);
	mem_.wario_y() = y_pos;
	mem_.wario_x() = x_pos;
}

void GKTortoise::stand_back()
{
	state() = 0;
	set_frameset(ADDR_Frameset_69fcf);
	var1() = GK_STOOD_BACK;
	set_top(-10);
	flags() |= OBJFLAG_NO_COLLISION;
}

void GKTortoise::reset()
{
	set_frameset(ADDR_Frameset_69fa9);
	var1() = GK_WATCHING;
	state() = 0;
	set_top(-20);
	flags() &= ~OBJFLAG_NO_COLLISION;
}

void GKTortoise::phase_56f2e()
{
	if (mem_.shoot_ball_state() == 0x02) {
		mem_.shoot_ball_state() = 0x03;
		set_frameset(ADDR_Frameset_69fba);
		var1() = GK_CARRY_SHOOT;
		return;
	}
	mem_.cur_obj_action() = 0;
	uint8_t s = state();
	if (!s)
		return;
	if (s == OBJSTATE_SPECIAL_3) { // grabs Wario
		state() = 0;
		set_frameset(ADDR_Frameset_69ff2);
		var1() = GK_THROW_WARIO;
		play_sfx(SFX_FAT_WALK);
		wario_to(-16, -11);
		return;
	}
	if ((s & ~1) != OBJSTATE_WOBBLE_LEFT_START) {
		stand_back();
		return;
	}
	// grabs Shoot
	state() = 0;
	set_frameset(ADDR_Frameset_69ff2);
	var1() = GK_THROW_SHOOT;
	mem_.shoot_ball_state() = 0x03;
	play_sfx(SFX_FAT_WALK);
	stop_shoot();
	shoot_to(-16, -11);
}

// at the end of a frame: offset is the frameset offset
bool GKTortoise::frame_ended(uint8_t &offset)
{
	if (frame_duration())
		return false;
	offset = mem_.cur_obj_frameset_offset();
	return true;
}

void GKTortoise::run(uint8_t phase)
{
	uint8_t offset;
	switch (phase) {
	case GK_DEFEATED:
		no_actions();
		if (!count_down())
			return;
		flags() = 0;
		set_block_object(0x08);
		mem_.boss_state() = BOSS_DEFEATED;
		home::update_level_music(gb_);
		mem_.is_boss_battle() = 0;
		return;
	case GK_DUCKING:
		offset = mem_.cur_obj_frameset_offset();
		if (offset == 10) {
			if (frame_duration())
				return;
			catch_ball();
			return;
		}
		if (offset < 6)
			return;
		// a delay if Wario's still not in the net
		if (mem_.shoot_ball_state() == SHOOTBALL_WARIO_GOAL)
			return;
		frame_duration() = 16;
		return;
	case GK_WAITING:
		if (mem_.shoot_ball_state()) {
			reset();
			return;
		}
		phase_56f2e();
		return;
	case GK_WATCHING:
		phase_56f2e();
		return;
	case GK_STOOD_BACK:
		if (mem_.shoot_ball_state() != 0x02 && (state() & 0xfe)) {
			stand_back();
			return;
		}
		if (mem_.cur_obj_frameset_offset() != 0x0c || frame_duration())
			return;
		reset();
		return;
	case GK_CAUGHT:
		flags() &= ~(1 << 3);
		if (state() & 0xfe) {
			stand_back();
			return;
		}
		if (mem_.cur_obj_frameset_offset() != 0x06 || frame_duration())
			return;
		reset();
		return;
	case GK_THROW_WARIO: // throws Wario
		if (!frame_ended(offset))
			return;
		switch (offset) {
		case 2:
			wario_to(-22, 0);
			return;
		case 4:
			wario_to(-16, -11);
			return;
		case 6:
			mem_.auto_move_state() = 0;
			no_actions_for(15);
			play_sfx(SFX_067);
			return;
		case 10:
			reset();
			return;
		}
		return;
	case GK_CARRY_SHOOT: // throws Shoot back
		flags() |= OBJFLAG_NO_COLLISION;
		if (!frame_ended(offset))
			return;
		switch (offset) {
		case 0x06:
			play_sfx(SFX_FAT_WALK);
			shoot_to(0, 0x0c);
			return;
		case 0x08:
			shoot_to(-0x16, 0);
			return;
		case 0x0e:
			shoot_to(-0x10, -0x0b);
			return;
		case 0x10:
			mem_.shoot_ball_state() = 0x04;
			play_sfx(SFX_067);
			return;
		case 0x14:
			if (mem_.wario_goals() != NUM_WARIO_GOALS_NEEDED) {
				reset();
				return;
			}
			set_frameset(ADDR_Frameset_6a00e);
			state_duration() = 180;
			var1() = GK_DEFEATED;
			set_top(-10);
			return;
		}
		return;
	case GK_THROW_SHOOT:
		if (!frame_ended(offset))
			return;
		switch (offset) {
		case 2:
			shoot_to(-22, 0);
			return;
		case 4:
			shoot_to(-16, -11);
			return;
		case 6:
			mem_.shoot_ball_state() = 0x04;
			play_sfx(SFX_067);
			return;
		case 10:
			reset();
			return;
		}
		return;
	case GK_CARRY_WARIO:
		if (!frame_ended(offset))
			return;
		switch (offset) {
		case 0x06:
			wario_to(0, 0x0c);
			return;
		case 0x08:
			wario_to(-0x16, 0);
			return;
		case 0x0e:
			wario_to(-0x10, -0x0b);
			return;
		case 0x10:
			mem_.shoot_ball_state() = 0x01;
			mem_.auto_move_state() = 0;
			play_sfx(SFX_067);
			return;
		case 0x14:
			reset();
			return;
		}
		return;
	default:
		unrealistic();
		return;
	}
}

// --- GK Tortoise platform ---

void GKTortoise::platform()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(PLATFORM_MOVE_LEFT);
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	set_sides(-6, 5);
	set_frameset(ADDR_Frameset_69fdc);
	state_duration() = 32;
	var1() = 60;
	// 64 pixels right and 16 pixels down
	var2() = 64;
	move_right_by_var2();
	var2() = 16;
	move_down_by_var2();
}

void GKTortoise::platform_move_left()
{
	one_way_platform();
	if (state_duration()) {
		--state_duration();
		no_actions();
		move_left();
		return;
	}
	if (--var1())
		return;
	state_duration() = 176;
	set_update(PLATFORM_MOVE_UP_AND_DOWN);
}

// var1: moving down
void GKTortoise::platform_move_up_and_down()
{
	one_way_platform();
	if (var1()) {
		if (++state_duration() == 176) {
			var1() = 0;
			state() = 0;
			return;
		}
		if (flags() & OBJFLAG_STEPPED) {
			flags() &= ~OBJFLAG_STEPPED;
			move_wario_down(1);
			home::handle_downwards_floor_transition(gb_);
		}
		move_down();
		return;
	}
	if (count_down()) {
		var1() = 1;
		return;
	}
	if (flags() & OBJFLAG_STEPPED) {
		flags() &= ~OBJFLAG_STEPPED;
		move_wario_up(1);
		home::handle_upwards_floor_transition(gb_);
	}
	move_up();
}

} // namespace wl3::level

using wl3::level::GKTortoise;
using wl3::level::Shoot;

PORT_EX(ShootFunc, 0, ALL_REGISTERS) { Shoot(gb).start(); }
PORT_LOCAL_EX(ShootFunc, StartWait, 0, ALL_REGISTERS) { Shoot(gb).start_wait(); }
PORT_LOCAL_EX(ShootFunc, Taunt, 0, ALL_REGISTERS) { Shoot(gb).taunt(); }
PORT_LOCAL_EX(ShootFunc, Main, 0, ALL_REGISTERS) { Shoot(gb).main(); }
PORT_LOCAL_EX(ShootFunc, Standing, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_STANDING); }
PORT_LOCAL_EX(ShootFunc, JumpingUp, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_JUMPING_UP); }
PORT_LOCAL_EX(ShootFunc, JumpingDown, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_JUMPING_DOWN); }
PORT_LOCAL_EX(ShootFunc, BetweenJumps, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_BETWEEN_JUMPS); }
PORT_LOCAL_EX(ShootFunc, Turning, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_TURNING); }
PORT_LOCAL_EX(ShootFunc, PreKickJump, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_PREKICK_JUMP); }
PORT_LOCAL_EX(ShootFunc, PreKickAnimation, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_PREKICK_ANIMATION); }
PORT_LOCAL_EX(ShootFunc, Kicking, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_KICKING); }
PORT_LOCAL_EX(ShootFunc, ScoreGoal, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_SCORE_GOAL); }
PORT_LOCAL_EX(ShootFunc, Won, 0, ALL_REGISTERS) { Shoot(gb).run(wl3::level::SHOOTPHASE_WON); }
PORT_LOCAL_EX(ShootFunc, MoveWarioBallAfterKick, 0, ALL_REGISTERS) { Shoot(gb).move_wario_ball_after_kick(); }
PORT_LOCAL_EX(ShootFunc, DoPreKickingXMovement, 0, ALL_REGISTERS) { Shoot(gb).prekick_x_movement(); }
PORT_LOCAL_EX(ShootFunc, MoveLeftOrRight, 0, ALL_REGISTERS) { Shoot(gb).move_left_or_right(); }
PORT_LOCAL_EX(ShootFunc, BallForm, 0, ALL_REGISTERS) { Shoot(gb).ball_form(); }
PORT_LOCAL_EX(ShootFunc, Func_56af0, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_28); }
PORT_LOCAL_EX(ShootFunc, Func_56b20, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_00); }
PORT_LOCAL_EX(ShootFunc, Func_56b2a, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_LAND); }
PORT_LOCAL_EX(ShootFunc, Func_56b47, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_WALK); }
PORT_LOCAL_EX(ShootFunc, Func_56b96, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_VANISH_TOUCH); }
PORT_LOCAL_EX(ShootFunc, Func_56bae, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_BUMP_LEFT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56bb8, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_BUMP_RIGHT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56bd1, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_STANDING_FALL_START); }
PORT_LOCAL_EX(ShootFunc, Func_56bdb, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_14); }
PORT_LOCAL_EX(ShootFunc, Func_56be3, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_15); }
PORT_LOCAL_EX(ShootFunc, Func_56bf1, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_STUN_LEFT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56bf8, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_STUN_RIGHT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56bff, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_STUN_LEFT); }
PORT_LOCAL_EX(ShootFunc, Func_56c0d, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_STUN_RIGHT); }
PORT_LOCAL_EX(ShootFunc, Func_56c1b, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56c3d, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(ShootFunc, Func_56c49, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_ATTACKED_LEFT); }
PORT_LOCAL_EX(ShootFunc, Func_56cdb, 0, ALL_REGISTERS) { Shoot(gb).ball_move(); }
PORT_LOCAL_EX(ShootFunc, Func_56d1c, 0, ALL_REGISTERS) { Shoot(gb).run_ball(OBJSTATE_SPECIAL_1); }
PORT_LOCAL_EX(ShootFunc, DefeatRise, 0, ALL_REGISTERS) { Shoot(gb).defeat_rise(); }
PORT_LOCAL_EX(ShootFunc, DefeatSuspendAndFall, 0, ALL_REGISTERS) { Shoot(gb).defeat_suspend(); }
PORT_EX(DoPreKickingJumpYMovement, 0, ALL_REGISTERS) { Shoot(gb).prekick_y_movement(REG_BC(gb)); }
PORT_EX(ApplyYOffsetOnKickedWarioBall, 0, ALL_REGISTERS) { Shoot(gb).kicked_ball_y_offset(REG_BC(gb)); }
PORT_EX(Func_5725b, 0, ALL_REGISTERS) { Shoot(gb).move_wario_up_by_neg(gb->cpu.b); }
PORT_EX(ShootGoalCounterFunc, 0, ALL_REGISTERS) { Shoot(gb).goal_counter(wl3::level::SHOOT_UPDATE_SCORE); }
PORT_EX(WarioGoalCounterFunc, 0, ALL_REGISTERS) { Shoot(gb).goal_counter(wl3::level::WARIO_UPDATE_SCORE); }
PORT_LOCAL_EX(ShootGoalCounterFunc, UpdateScore, 0, ALL_REGISTERS) { Shoot(gb).update_score(wShootGoals, true); }
PORT_LOCAL_EX(WarioGoalCounterFunc, UpdateScore, 0, ALL_REGISTERS) { Shoot(gb).update_score(wWarioGoals, false); }

PORT_EX(GKTortoiseFunc, 0, ALL_REGISTERS) { GKTortoise(gb).start(); }
PORT_LOCAL_EX(GKTortoiseFunc, Main, 0, ALL_REGISTERS) { GKTortoise(gb).main(); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_56edd, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_DEFEATED); }
PORT_LOCAL_EX(GKTortoiseFunc, Ducking, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_DUCKING); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_56f27, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_WAITING); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_56f2e, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_WATCHING); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_56fef, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_STOOD_BACK); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_57021, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_CAUGHT); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_57039, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_THROW_WARIO); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_5707b, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_CARRY_SHOOT); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_5710f, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_THROW_SHOOT); }
PORT_LOCAL_EX(GKTortoiseFunc, Func_57198, 0, ALL_REGISTERS) { GKTortoise(gb).run(wl3::level::GK_CARRY_WARIO); }
PORT_EX(GKTortoisePlatformFunc, 0, ALL_REGISTERS) { GKTortoise(gb).platform(); }
PORT_LOCAL_EX(GKTortoisePlatformFunc, MoveLeft, 0, ALL_REGISTERS) { GKTortoise(gb).platform_move_left(); }
PORT_LOCAL_EX(GKTortoisePlatformFunc, MoveUpAndDown, 0, ALL_REGISTERS) { GKTortoise(gb).platform_move_up_and_down(); }
