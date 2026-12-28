// Anonster (anonster.asm): the spider boss. It walks along the ceiling,
// dropping silk strands that float down and settle (Wario can throw them
// at it), drops to the ground, makes waves and rushes; hit from behind it
// climbs back up. And its silk strands, its waves, and the silk platforms
// left when it's beaten. See object.hpp.
#include "../object_engine/shared_states.hpp"

namespace wl3::level {

namespace {

constexpr uint16_t A(uint16_t offset) { return static_cast<uint16_t>(ADDR_AnonsterFunc + offset); }
constexpr uint16_t L(uint16_t offset) { return static_cast<uint16_t>(ADDR_AnonsterSilkFunc + offset); }

constexpr uint16_t ENTER = A(0x24); // .Func_50024
constexpr uint16_t HIDDEN = A(0x5e); // .Func_5005e
constexpr uint16_t WALK = A(0x7f); // .Func_5007f
constexpr uint16_t SILK_TIME = A(0x16f); // .Func_5016f
constexpr uint16_t DROP_SILK1 = A(0x1c4); // .Func_501c4
constexpr uint16_t DROP_SILK2 = A(0x200); // .Func_50200
constexpr uint16_t DROP_SILK3 = A(0x23d); // .Func_5023d
constexpr uint16_t CLIMB_START = A(0x282); // .Func_50282
constexpr uint16_t CLIMB = A(0x293); // .Func_50293
constexpr uint16_t RUN_TO_WARIO = A(0x2d1); // .Func_502d1
constexpr uint16_t DROP = A(0x34c); // .Func_5034c
constexpr uint16_t LAND = A(0x397); // .Func_50397
constexpr uint16_t GROUND = A(0x41d); // .Func_5041d
constexpr uint16_t HURT = A(0x5be); // .Func_505be
constexpr uint16_t HURT2 = A(0x5f4); // .Func_505f4
constexpr uint16_t HURT3 = A(0x610); // .Func_50610
constexpr uint16_t CLIMB_BACK = A(0x635); // .Func_50635
constexpr uint16_t TANGLED = A(0x650); // .Func_50650
constexpr uint16_t TANGLED2 = A(0x66c); // .Func_5066c
constexpr uint16_t DEFEATED = A(0x689); // .Func_50689
constexpr uint16_t FALL_AWAY = A(0x705); // .Func_50705

constexpr uint16_t PLATFORMS_CREATE3 = ADDR_SilkPlatformsFunc + 0x16; // .CreatePlatform3
constexpr uint16_t PLATFORMS_CREATE2 = ADDR_SilkPlatformsFunc + 0x1e; // .CreatePlatform2
constexpr uint16_t PLATFORMS_CREATE1 = ADDR_SilkPlatformsFunc + 0x26; // .CreatePlatform1
constexpr uint16_t PLATFORMS_WAIT = ADDR_SilkPlatformsFunc + 0x47; // .Wait

constexpr uint16_t FLOAT_LEFT = L(0x0); // .FloatLeft
constexpr uint16_t FLOAT_RIGHT = L(0x3f); // .FloatRight
constexpr uint16_t VANISHING = L(0x145); // .Func_508be
constexpr uint16_t LANDED = L(0x154); // .Func_508cd

class Anonster : public SharedStates {
public:
	explicit Anonster(GB *gb) : SharedStates(gb, BANK_AnonsterFunc) {}

	void start(); // AnonsterFunc
	void enter(); // .Func_50024
	void hidden(); // .Func_5005e
	void walk(); // .Func_5007f
	void silk_time(); // .Func_5016f
	void drop_silk(uint16_t left, uint16_t right, uint8_t last, uint16_t next); // .Func_501c4, ...
	void climb_start(); // .Func_50282
	void climb(); // .Func_50293
	void run_to_wario(); // .Func_502d1
	void drop(); // .Func_5034c
	void land(); // .Func_50397
	void ground(); // .Func_5041d
	void hurt(); // .Func_505be
	void hurt2(); // .Func_505f4
	void hurt3(); // .Func_50610
	void climb_back(); // .Func_50635
	void tangled(); // .Func_50650
	void tangled2(); // .Func_5066c
	void defeated(); // .Func_50689
	void fall_away(); // .Func_50705
	void update_pal(); // UpdateAnonsterPal

private:
	uint16_t facing(uint16_t left, uint16_t right) { return facing_right() ? right : left; }
	void face_wario();
	void hide(); // .asm_50031
	void walk_frameset(); // .asm_5018e
	void walk_ceiling(); // .asm_5017f
	void back_to_walking(); // .asm_50266
	bool wall_ahead(uint8_t right_offset, uint8_t left_offset);
	void ground_box(); // .asm_50388
	void stand(); // .asm_5043b
	void tangle(); // .asm_504b1
	void rush(); // .asm_504fe
	bool busy();
	void hit(); // .asm_5054b
};

class AnonsterHelper : public SharedStates {
public:
	explicit AnonsterHelper(GB *gb) : SharedStates(gb, BANK_AnonsterFunc) {}

	void platforms(); // SilkPlatformsFunc
	void create_platform(uint16_t params, uint16_t next); // .asm_50746
	void platforms_wait(); // .Wait
	void platform(); // SilkPlatformFunc
	void silk_float(bool right); // AnonsterSilkFunc (.FloatLeft), .FloatRight
	void landed(); // .Func_508cd
	void vanishing(); // .Func_508be
	void destroy() { flags() = 0; } // .destroy
	void run(uint8_t which);
	void wave(); // AnonsteWaveFunc

private:
	void fall_off(); // .Func_50898
	void drift(); // .asm_507f7
	void sink(); // .asm_50855
	void turn_at_random(); // .asm_50849
	void knocked(uint8_t s); // .asm_50a13
	void knocked_low(uint8_t s);
	void lift(Side facing);
	void grab(Side facing);
	void hold(Side facing);
	void lie();
};

} // namespace

// carry if the object is left of Wario
void Anonster::face_wario()
{
	face(wario_side());
}

void Anonster::start()
{
	mem_.is_boss_battle() = TRUE;
	var2() = 27;
	move_up_by_var2();
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	substate() = (substate() & 0xf0) | 0x04;
	state_duration() = 40;
	set_update(ENTER);
	enter();
}

void Anonster::enter()
{
	if (!count_down())
		return;
	mem_.boss_state() = BOSS_REGULAR;
	home::update_level_music(gb_);
	hide();
}

// up in the ceiling
void Anonster::hide()
{
	set_frameset(facing(ADDR_Frameset_693c4, ADDR_Frameset_693d5));
	state_duration() = 80;
	set_update(HIDDEN);
	set_box(-29, -4, -9, 8);
	interaction() &= ~(1 << 7);
}

void Anonster::hidden()
{
	no_actions();
	if (!count_down())
		return;
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(WALK);
	state() = 0;
	var3() = 0;
	var2() = 0;
	state_duration() = 0;
}

void Anonster::walk_frameset()
{
	set_frameset(facing(ADDR_Frameset_693f9, ADDR_Frameset_69424));
	state_duration() = 32;
}

void Anonster::walk_ceiling()
{
	apply_y_movement_loop(ADDR_Data_60790);
}

// a wall ahead (Func_3513) at the given x offsets
bool Anonster::wall_ahead(uint8_t right_offset, uint8_t left_offset)
{
	look_at(y() - 4, facing_right() ? x() + right_offset : x() - left_offset);
	return solid();
}

// walks along the ceiling, turning at walls; after a while (var3 $4f
// twice, with no transient objects about) it's time to drop silk; at
// state $28/$29 it climbs
void Anonster::walk()
{
	no_actions();
	if ((state() & 0xfe) == 0x28) {
		set_frameset(facing(ADDR_Frameset_6943c, ADDR_Frameset_69441));
		state_duration() = 0;
		set_update(CLIMB_START);
		return;
	}
	flags() &= ~OBJFLAG_NO_COLLISION;
	walk_ceiling();
	if (state_duration()) {
		if (!count_down())
			return;
		set_frameset(facing(ADDR_Frameset_693c4, ADDR_Frameset_693d5));
		return;
	}
	if (var3() == 79 && ++var2() >= 2) {
		uint8_t n = 0;
		routines_.in_bank(BANK__CountActiveTransientObjects, ADDR__CountActiveTransientObjects,
			[&] { n = count_active_transient_objects(gb_); });
		if (!n) {
			var2() = 0;
			var3() = 0;
			set_update(SILK_TIME);
			face_wario();
			set_frameset(facing_right() ? ADDR_Frameset_69411 : ADDR_Frameset_693e6);
			return;
		}
	}
	if (var3() == 1)
		play_sfx(SFX_0B0);
	bool right = facing_right();
	if (!wall_ahead(0x10, 0x11)) {
		if (right)
			move_right();
		else
			move_left();
		return;
	}
	set_frameset(right ? ADDR_Frameset_69512 : ADDR_Frameset_69446);
	state_duration() = 10;
	turn_round();
}

void Anonster::back_to_walking()
{
	set_update(SILK_TIME);
	set_frameset(facing(ADDR_Frameset_69402, ADDR_Frameset_6942d));
	walk_ceiling();
}

// drops silk at var3 $1f, goes back to walking at $4f
void Anonster::silk_time()
{
	no_actions();
	if (var3() == 31) {
		set_update(DROP_SILK1);
		walk_frameset();
		return;
	}
	if (var3() != 79) {
		walk_ceiling();
		return;
	}
	set_update(WALK);
	bool right = facing_right();
	var3() = 0;
	set_frameset(right ? ADDR_Frameset_693d5 : ADDR_Frameset_693c4);
	state_duration() = 0;
}

// drops a silk strand at duration $18; then the next, or back to walking
// if it has `last` hits left (or after the last)
void Anonster::drop_silk(uint16_t left, uint16_t right, uint8_t last, uint16_t next)
{
	no_actions();
	if (count_down()) {
		if (last && (substate() & 0x0f) != last) {
			set_update(next);
			walk_frameset();
			return;
		}
		back_to_walking();
		return;
	}
	if (state_duration() != 24)
		return;
	play_sfx(SFX_07E);
	create_object_at_offset(facing(left, right));
}

void Anonster::climb_start()
{
	set_update(CLIMB);
	play_sfx(SFX_0B1);
	climb();
}

// climbs to the top of the screen, then turns towards Wario
void Anonster::climb()
{
	no_actions();
	if (state_duration()) {
		if (!count_down())
			return;
		var1() = 3;
		set_update(RUN_TO_WARIO);
		return;
	}
	if (screen_y() >= 0x08) {
		move_up_slowly();
		return;
	}
	state_duration() = 60;
	face_wario();
}

void Anonster::ground_box()
{
	set_box(-16, 0, -16, 15);
}

// runs along the ceiling to above Wario (turning at walls var1 times at
// most), then drops
void Anonster::run_to_wario()
{
	if ((mem_.wario_screen_x_pos() & 0xfe) != (screen_x() & 0xfe)) {
		bool right = facing_right();
		if (!wall_ahead(0x10, 0x11)) {
			move_fast(right ? RIGHT : LEFT);
			return;
		}
		turn_round();
		if (--var1())
			return;
	}
	flags() &= ~OBJFLAG_NO_COLLISION;
	var3() = 0;
	set_update(DROP);
	interaction() = (interaction() & HEAVY_OBJ) | OBJ_INTERACTION_48 | HEAVY_OBJ;
	set_box(-24, -8, -12, 11);
	set_frameset(ADDR_Frameset_6944d);
}

// drops to the ground
void Anonster::drop()
{
	bool landed = false;
	if (screen_y() >= 0x50) {
		look_at(y(), x());
		landed = landing_floor();
	}
	if (!landed) {
		apply_y_movement(ADDR_Data_607f0);
		return;
	}
	stand_on_floor();
	set_update(LAND);
	set_frameset(ADDR_Frameset_69450);
	state_duration() = 32;
	ground_box();
}

// lands (shaking the ground), then turns to Wario
void Anonster::land()
{
	uint8_t d = --state_duration();
	if (d == 0x18) {
		play_sfx(SFX_061);
		ground_shake(0x18);
		return;
	}
	if (d)
		return;
	set_update(GROUND);
	state() = OBJSTATE_5A;
	face_wario();
	set_frameset(facing_right() ? ADDR_Frameset_694c9 : ADDR_Frameset_694d0);
	state_duration() = 7;
	var1() = 2;
}

// stands, facing its direction
void Anonster::stand()
{
	bool right = facing_right();
	mem_.cur_obj_coll_box_right() = right ? 0x07 : 0x10;
	mem_.cur_obj_coll_box_left() = right ? 0xef : 0xf8;
	set_bottom(0);
	set_top(-16);
	set_interaction(OBJ_INTERACTION_48);
	set_frameset(right ? ADDR_Frameset_69496 : ADDR_Frameset_69485);
	state_duration() = 0;
	state() = 0;
}

// tangled up by Ball o' String Wario
void Anonster::tangle()
{
	set_frameset(facing(ADDR_Frameset_69554, ADDR_Frameset_6954d));
	state_duration() = 7;
	set_update(TANGLED);
	ground_box();
}

// rushes, until a wall
void Anonster::rush()
{
	uint16_t frameset;
	if (!facing_right()) {
		if (!wall_ahead(0, 0x14)) {
			move_left();
			return;
		}
		frameset = ADDR_Frameset_69573;
	} else {
		mem_.pos_y() = y();
		uint16_t x_pos = static_cast<uint16_t>(x() + 0x17);
		mem_.pos_x() = x_pos;
		if (floor()) {
			move_right();
			return;
		}
		frameset = ADDR_Frameset_69568;
	}
	set_frameset(frameset);
	state_duration() = 14;
}

// counts the state duration down to standing, turning around at 7; false
// if it had run out
bool Anonster::busy()
{
	if (!state_duration())
		return false;
	uint8_t d = --state_duration();
	if (!d) {
		stand();
		return true;
	}
	if (d == 0x07)
		turn_round();
	return true;
}

// hit: it's hurt only from behind
void Anonster::hit()
{
	bool c = left_of_wario();
	if (facing_right() ? c : !c) {
		stand();
		return;
	}
	set_interaction(OBJ_INTERACTION_0B);
	play_sfx(SFX_VANISH);
	decrement_boss_hits();
	set_frameset(facing(ADDR_Frameset_694a7, ADDR_Frameset_694b8));
	if ((substate() & 0x0f) == 1) { // defeated
		state_duration() = 172;
		substate() &= OBJSUBFLAG_HDIR;
		set_update(DEFEATED);
		stop_music2(mem_);
		return;
	}
	state_duration() = 86;
	flags() &= ~OBJFLAG_NO_COLLISION;
	set_update(HURT);
	update_pal();
}

// on the ground: makes waves, rushes at Wario, turns
void Anonster::ground()
{
	switch (state()) {
	case 0x00: {
		if (busy())
			return;
		if (mem_.global_counter() & 1)
			return;
		bool c = screen_x() < mem_.wario_screen_x_pos();
		bool right = facing_right();
		if (right ? !c : c) {
			rush();
			return;
		}
		set_frameset(right ? ADDR_Frameset_69474 : ADDR_Frameset_69463);
		state_duration() = 93;
		state() = OBJSTATE_5B;
		return;
	}
	case 0x5b: // makes waves
		if (count_down()) {
			if (!--var1()) {
				tangle();
				return;
			}
			state() = OBJSTATE_5C;
			set_frameset(facing(ADDR_Frameset_69485, ADDR_Frameset_69496));
			return;
		}
		if (state_duration() != 43)
			return;
		play_sfx(SFX_07E);
		create_object_at_offset(facing(ADDR_ObjParams_AnonsterWaveLeft, ADDR_ObjParams_AnonsterWaveRight));
		return;
	case 0x5c:
		if (mem_.transformation() == TRANSFORMATION_BALL_O_STRING_WARIO) {
			tangle();
			return;
		}
		if (busy())
			return;
		if (frame_duration() >= 3)
			frame_duration() -= 0x03;
		if (!(mem_.global_counter() & 0x0f))
			play_sfx(SFX_0AF);
		rush();
		return;
	case 0x5a:
		if (!count_down())
			return;
		stand();
		return;
	case 0x0a:
		hit();
		return;
	default:
		stand();
		return;
	}
}

void Anonster::hurt()
{
	no_actions();
	if (state_duration() == 78)
		play_sfx(SFX_0B1);
	if (!count_down())
		return;
	set_frameset(facing(ADDR_Frameset_6953c, ADDR_Frameset_69543));
	state_duration() = 14;
	set_update(HURT2);
	ground_box();
}

void Anonster::hurt2()
{
	no_actions();
	if (!count_down())
		return;
	set_frameset(ADDR_Frameset_6951e);
	state_duration() = 51;
	set_update(HURT3);
}

void Anonster::hurt3()
{
	no_actions();
	if (!count_down())
		return;
	set_frameset(ADDR_Frameset_69519);
	var3() = 0;
	set_update(CLIMB_BACK);
	play_sfx(SFX_0B2);
}

// climbs back up, then hides in the ceiling again
void Anonster::climb_back()
{
	no_actions();
	if (screen_y() >= 0x10) {
		apply_y_movement(ADDR_Data_607e0);
		return;
	}
	if (mem_.transformation() != TRANSFORMATION_BALL_O_STRING_WARIO)
		hide();
}

void Anonster::tangled()
{
	no_actions();
	if (!count_down())
		return;
	set_frameset(ADDR_Frameset_694e1);
	state_duration() = 45;
	set_update(TANGLED2);
}

void Anonster::tangled2()
{
	no_actions();
	if (!count_down())
		return;
	set_frameset(ADDR_Frameset_6944d);
	var3() = 0;
	set_update(CLIMB_BACK);
}

// falls off the screen
void Anonster::fall_away()
{
	no_actions();
	apply_y_movement(ADDR_Data_60180);
	if (!facing_right())
		move_right();
	else
		move_left();
}

void Anonster::defeated()
{
	no_actions();
	if (!state_duration()) {
		set_update(FALL_AWAY);
		play_sfx(SFX_0A3);
		fall_away();
		return;
	}
	if (state_duration() == 164)
		play_sfx(SFX_0B1);
	if (!count_down())
		return;
	set_block_object(0x05);
	mem_.boss_state() = BOSS_DEFEATED;
	home::update_level_music(gb_);
	mem_.is_boss_battle() = 0;
	set_frameset(facing(ADDR_Frameset_694d7, ADDR_Frameset_694dc));
	state() = OBJSTATE_48;
	face_wario();
	var3() = 0;
	flags() |= OBJFLAG_PRIORITY;
}

// red when it has 2 hits left, green at 3
void Anonster::update_pal()
{
	uint8_t hits = substate() & 0x0f;
	uint16_t pals;
	if (hits == 0x03)
		pals = ADDR_UpdateAnonsterPal + 0x1e; // .Pals_50ab4
	else if (hits == 0x02)
		pals = ADDR_UpdateAnonsterPal + 0x26; // .Pals_50abc
	else
		return;
	copy_and_apply_ob_pals(pals, wTempPals2 + 7 * PAL_SIZE, 1, 7);
}

// spawns the three silk platforms one after the other
void AnonsterHelper::platforms()
{
	set_update(PLATFORMS_CREATE1);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	substate() |= OBJSUBFLAG_UNK_4;
	state_duration() = 40;
	// the asm falls into .asm_50746 with stale bc and de, but $28 can't count
	// down to 0 here, so they're never used
	no_actions();
	frame_duration() = 2;
	--state_duration();
}

void AnonsterHelper::create_platform(uint16_t params, uint16_t next)
{
	no_actions();
	frame_duration() = 2;
	if (!count_down())
		return;
	state_duration() = 50;
	set_update(next);
	create_object_at_offset(params);
}

void AnonsterHelper::platforms_wait()
{
	no_actions();
	frame_duration() = 2;
}

void AnonsterHelper::platform()
{
	one_way_platform();
	if (!state_duration())
		return;
	--state_duration();
	move_down_slowly();
}

void AnonsterHelper::wave()
{
	if (state())
		destroy();
}

// falls off: disappears after a while
void AnonsterHelper::fall_off()
{
	no_actions();
	set_update(VANISHING);
	set_frameset(ADDR_Frameset_6955b);
	state_duration() = 29;
	flags() |= OBJFLAG_NO_COLLISION;
	flags() &= ~OBJFLAG_GRABBED;
	play_sfx(SFX_0A1);
}

void AnonsterHelper::turn_at_random()
{
	if (!(mem_[rDIV] & 1))
		turn_round();
}

// hit, or sinks a pixel every 4 frames until it lands
void AnonsterHelper::sink()
{
	if (uint8_t s = state()) {
		if (s < 0x0b)
			fall_off();
		else
			destroy();
		return;
	}
	if (mem_.global_counter() & 0x03)
		return;
	move_down();
	look_at(y(), x());
	if (!landing_floor())
		return;
	set_frameset(ADDR_Frameset_694f5);
	state_duration() = 100;
	set_update(LANDED);
	set_interaction(OBJ_INTERACTION_00);
}

// drifts with the wind, turning at walls and (at var2 $2e) at random
void AnonsterHelper::drift()
{
	if (screen_y() >= 0xb0) {
		destroy();
		return;
	}
	uint16_t y_pos = static_cast<uint16_t>(y() - 4);
	mem_.pos_y() = y_pos;
	bool right = facing_right();
	apply_x_movement_loop(right ? ADDR_Data_60800 : ADDR_Data_60830);
	uint16_t x_pos = x();
	x_pos = right ? static_cast<uint16_t>(x_pos - 5) : static_cast<uint16_t>(x_pos + 4);
	mem_.pos_x() = x_pos;
	if (solid())
		turn_round();
	else if (var2() == 46)
		turn_at_random();
	sink();
}

// floats sideways while the state duration lasts, turning at walls
void AnonsterHelper::silk_float(bool right)
{
	if (!state_duration()) {
		drift();
		return;
	}
	move_fast(right ? RIGHT : LEFT);
	look_at(y() - 4, right ? x() + 4 : x() - 5);
	if (solid()) {
		set_update(right ? FLOAT_LEFT : FLOAT_RIGHT);
		face(right ? LEFT : RIGHT);
		return;
	}
	if (count_down())
		turn_at_random();
	sink();
}

// knocked away
void AnonsterHelper::knocked(uint8_t s)
{
	state() = s;
	var3() = 0;
	var2() = 2;
	no_actions();
}

// knocked away, unless it's high on the screen
void AnonsterHelper::knocked_low(uint8_t s)
{
	if (screen_y() < 0x50) {
		vanish(true);
		return;
	}
	knocked(s);
}

void AnonsterHelper::lift(Side facing)
{
	state() = by_side(facing, OBJSTATE_PICKED_UP_RIGHT, OBJSTATE_PICKED_UP_LEFT);
	var3() = 65;
	var2() = by_side(facing, 0xe0, 0xc0);
	var1() = 1;
	picked_up(facing);
}

// grabbed: turns with Wario
void AnonsterHelper::grab(Side facing)
{
	state() = by_side(facing, OBJSTATE_48, OBJSTATE_49);
	flags() |= OBJFLAG_GRABBED;
	hold(facing);
}

void AnonsterHelper::hold(Side facing)
{
	if (facing == (mem_.direction() ? RIGHT : LEFT)) {
		held(facing);
		return;
	}
	turn_round();
	grab(other(facing));
}

void AnonsterHelper::vanishing()
{
	no_actions();
	if (count_down())
		destroy();
}

// flickers at the end, then disappears
void AnonsterHelper::lie()
{
	if (count_down()) {
		destroy();
		return;
	}
	if (state_duration() < 60) {
		if ((mem_.global_counter() & 0x07) < 0x04)
			flags() |= OBJFLAG_INVISIBLE;
		else
			flags() &= ~OBJFLAG_INVISIBLE;
	}
	fall_if_no_floor(OBJSTATE_12);
}

// on the ground: Wario can knock it about and throw it
void AnonsterHelper::landed()
{
	flags() &= ~OBJFLAG_INVISIBLE;
	uint8_t sy = screen_y();
	if (sy >= 0xb0 && sy < 0xc0) {
		fall_off();
		return;
	}
	uint8_t s = state();
	if (s > OBJSTATE_59) {
		unrealistic();
		return;
	}
	run(s);
}

void AnonsterHelper::run(uint8_t which)
{
	switch (which) {
	case OBJSTATE_00:
	case OBJSTATE_0F:
		state() = OBJSTATE_3F;
		flags() &= ~OBJFLAG_GRABBED;
		state_duration() = 120;
		return;
	case OBJSTATE_ATTACKED_LEFT_START: knocked(OBJSTATE_ATTACKED_LEFT); return;
	case OBJSTATE_ATTACKED_RIGHT_START: knocked(OBJSTATE_ATTACKED_RIGHT); return;
	case OBJSTATE_PICKED_UP_LEFT_START: lift(RIGHT); return;
	case OBJSTATE_PICKED_UP_RIGHT_START: lift(LEFT); return;
	case OBJSTATE_VANISH_TOUCH: vanish(true); return;
	case OBJSTATE_12:
		no_actions_for(31);
		state() = OBJSTATE_42;
		var3() = 0;
		return;
	case OBJSTATE_14: enter_tumble(LEFT); return;
	case OBJSTATE_15: enter_tumble(RIGHT); return;
	case OBJSTATE_18: grab(LEFT); return;
	case OBJSTATE_19: grab(RIGHT); return;
	case OBJSTATE_28: knocked_low(OBJSTATE_58); return;
	case OBJSTATE_29: knocked_low(OBJSTATE_59); return;
	case OBJSTATE_3F: lie(); return;
	case OBJSTATE_48: hold(LEFT); return;
	case OBJSTATE_49: hold(RIGHT); return;
	case OBJSTATE_20:
	case OBJSTATE_21:
	case OBJSTATE_22:
	case OBJSTATE_23:
	case OBJSTATE_24:
	case OBJSTATE_25:
	case OBJSTATE_BUMP_LEFT:
	case OBJSTATE_BUMP_RIGHT:
	case OBJSTATE_STANDING_FALL: fall_off(); return;
	default:
		if (!run_shared(which))
			fall_off();
		return;
	}
}

} // namespace wl3::level

using wl3::level::Anonster;
using wl3::level::AnonsterHelper;

PORT_EX(AnonsterFunc, 0, ALL_REGISTERS) { Anonster(gb).start(); }
PORT_LOCAL_EX(AnonsterFunc, Func_50024, 0, ALL_REGISTERS) { Anonster(gb).enter(); }
PORT_LOCAL_EX(AnonsterFunc, Func_5005e, 0, ALL_REGISTERS) { Anonster(gb).hidden(); }
PORT_LOCAL_EX(AnonsterFunc, Func_5007f, 0, ALL_REGISTERS) { Anonster(gb).walk(); }
PORT_LOCAL_EX(AnonsterFunc, Func_5016f, 0, ALL_REGISTERS) { Anonster(gb).silk_time(); }
PORT_LOCAL_EX(AnonsterFunc, Func_501c4, 0, ALL_REGISTERS)
{
	Anonster(gb).drop_silk(ADDR_ObjParams_AnonsterSilk1Left, ADDR_ObjParams_AnonsterSilk1Right, 0x04, wl3::level::DROP_SILK2);
}
PORT_LOCAL_EX(AnonsterFunc, Func_50200, 0, ALL_REGISTERS)
{
	Anonster(gb).drop_silk(ADDR_ObjParams_AnonsterSilk2Left, ADDR_ObjParams_AnonsterSilk2Right, 0x03, wl3::level::DROP_SILK3);
}
PORT_LOCAL_EX(AnonsterFunc, Func_5023d, 0, ALL_REGISTERS)
{
	Anonster(gb).drop_silk(ADDR_ObjParams_AnonsterSilk3Left, ADDR_ObjParams_AnonsterSilk3Right, 0, 0);
}
PORT_LOCAL_EX(AnonsterFunc, Func_50282, 0, ALL_REGISTERS) { Anonster(gb).climb_start(); }
PORT_LOCAL_EX(AnonsterFunc, Func_50293, 0, ALL_REGISTERS) { Anonster(gb).climb(); }
PORT_LOCAL_EX(AnonsterFunc, Func_502d1, 0, ALL_REGISTERS) { Anonster(gb).run_to_wario(); }
PORT_LOCAL_EX(AnonsterFunc, Func_5034c, 0, ALL_REGISTERS) { Anonster(gb).drop(); }
PORT_LOCAL_EX(AnonsterFunc, Func_50397, 0, ALL_REGISTERS) { Anonster(gb).land(); }
PORT_LOCAL_EX(AnonsterFunc, Func_5041d, 0, ALL_REGISTERS) { Anonster(gb).ground(); }
PORT_LOCAL_EX(AnonsterFunc, Func_505be, 0, ALL_REGISTERS) { Anonster(gb).hurt(); }
PORT_LOCAL_EX(AnonsterFunc, Func_505f4, 0, ALL_REGISTERS) { Anonster(gb).hurt2(); }
PORT_LOCAL_EX(AnonsterFunc, Func_50610, 0, ALL_REGISTERS) { Anonster(gb).hurt3(); }
PORT_LOCAL_EX(AnonsterFunc, Func_50635, 0, ALL_REGISTERS) { Anonster(gb).climb_back(); }
PORT_LOCAL_EX(AnonsterFunc, Func_50650, 0, ALL_REGISTERS) { Anonster(gb).tangled(); }
PORT_LOCAL_EX(AnonsterFunc, Func_5066c, 0, ALL_REGISTERS) { Anonster(gb).tangled2(); }
PORT_LOCAL_EX(AnonsterFunc, Func_50689, 0, ALL_REGISTERS) { Anonster(gb).defeated(); }
PORT_LOCAL_EX(AnonsterFunc, Func_50705, 0, ALL_REGISTERS) { Anonster(gb).fall_away(); }
PORT_EX(UpdateAnonsterPal, 0, ALL_REGISTERS) { Anonster(gb).update_pal(); }

PORT_EX(SilkPlatformsFunc, 0, ALL_REGISTERS) { AnonsterHelper(gb).platforms(); }
PORT_LOCAL_EX(SilkPlatformsFunc, CreatePlatform3, 0, ALL_REGISTERS)
{
	AnonsterHelper(gb).create_platform(ADDR_ObjParams_SilkPlatform3, wl3::level::PLATFORMS_WAIT);
}
PORT_LOCAL_EX(SilkPlatformsFunc, CreatePlatform2, 0, ALL_REGISTERS)
{
	AnonsterHelper(gb).create_platform(ADDR_ObjParams_SilkPlatform2, wl3::level::PLATFORMS_CREATE3);
}
PORT_LOCAL_EX(SilkPlatformsFunc, CreatePlatform1, 0, ALL_REGISTERS)
{
	AnonsterHelper(gb).create_platform(ADDR_ObjParams_SilkPlatform1, wl3::level::PLATFORMS_CREATE2);
}
PORT_LOCAL_EX(SilkPlatformsFunc, Wait, 0, ALL_REGISTERS) { AnonsterHelper(gb).platforms_wait(); }
PORT_EX(SilkPlatformFunc, 0, ALL_REGISTERS) { AnonsterHelper(gb).platform(); }
PORT_EX(AnonsteWaveLFunc_Left, 0, ALL_REGISTERS)
{
	wl3::Routines(gb).call(ADDR_MoveObjectLeft_Fast);
	AnonsterHelper(gb).wave();
}
PORT_EX(AnonsterWaveFunc_Right, 0, ALL_REGISTERS)
{
	wl3::Routines(gb).call(ADDR_MoveObjectRight_Fast);
	AnonsterHelper(gb).wave();
}
PORT_EX(AnonsteWaveFunc, 0, ALL_REGISTERS) { AnonsterHelper(gb).wave(); }

PORT_EX(AnonsterSilkFunc, 0, ALL_REGISTERS) { AnonsterHelper(gb).silk_float(false); }
PORT_LOCAL_EX(AnonsterSilkFunc, FloatRight, 0, ALL_REGISTERS) { AnonsterHelper(gb).silk_float(true); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50898, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_LAND); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_508be, 0, ALL_REGISTERS) { AnonsterHelper(gb).vanishing(); }
PORT_LOCAL_EX(AnonsterSilkFunc, destroy, 0, ALL_REGISTERS) { AnonsterHelper(gb).destroy(); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_508cd, 0, ALL_REGISTERS) { AnonsterHelper(gb).landed(); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50995, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_14); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_5099d, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_15); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_509ab, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_00); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_509bb, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_3F); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_509dd, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_29); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_509ef, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_28); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a01, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_ATTACKED_LEFT_START); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a0b, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_ATTACKED_RIGHT_START); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a1e, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_PICKED_UP_LEFT_START); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a31, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_PICKED_UP_RIGHT_START); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a44, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_19); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a4e, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_49); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a5e, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_18); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a68, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_48); }
PORT_LOCAL_EX(AnonsterSilkFunc, Func_50a79, 0, ALL_REGISTERS) { AnonsterHelper(gb).run(OBJSTATE_12); }
