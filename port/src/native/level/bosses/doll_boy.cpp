// Doll Boy (doll_boy.asm), the boss on a stack of three barrels throwing
// hammers of growing range: barrels flash in turn, and attacking a
// flashing one drops him; on the floor he walks the platforms, and can be
// stunned and knocked over. And the barrels, his hammers and the hammer
// platforms (with their spawner). See object.hpp.
#include "../object_engine/shared_states.hpp"
#include "../../data/level/bosses/doll_boy.hpp"

namespace wl3::level {

namespace {

// wDollBoyActiveBarrels flags
constexpr uint8_t DOLLBOY_BARREL1 = 1 << 0; // top barrel
constexpr uint8_t DOLLBOY_BARREL2 = 1 << 1; // middle barrel
constexpr uint8_t DOLLBOY_BARREL3 = 1 << 2; // bottom barrel
constexpr uint8_t DOLLBOY_DOLL = 1 << 3;

// wDollBoyHammerRange
constexpr uint8_t HAMMER_SHORT = 1;
constexpr uint8_t HAMMER_MID_SHORT = 2;
constexpr uint8_t HAMMER_MID_LONG = 3;
constexpr uint8_t HAMMER_LONG = 4;

constexpr uint8_t BARREL_FLASH_DELAY = 70; // before a barrel starts flashing
constexpr uint8_t BARREL_FLASH_DURATION = 240;
constexpr uint8_t HAMMER_PLATFORM_DURATION = 140; // going up or down
constexpr uint8_t DOLLBOY_THROW_HAMMER_ODDS = 250; // out of 256
constexpr uint8_t DOLLBOY_START_DELAY = 40;
constexpr uint8_t DOLLBOY_THROW_HAMMER_DELAY = 56;
constexpr uint8_t DOLLBOY_WALKING_PHASE_DELAY = 80;
constexpr uint8_t DOLLBOY_JUMP_DELAY = 20;
constexpr uint8_t DOLLBOY_TURN_DELAY = 32;
constexpr uint8_t DOLLBOY_AFTER_HIT_DELAY = 60; // after hitting Wario with the hammer
constexpr uint8_t DOLLBOY_STUN_DURATION = 120;
constexpr uint8_t DOLLBOY_DEFEAT_DURATION = 43; // falling off screen

class DollBoy : public SharedStates {
public:
	explicit DollBoy(GB *gb) : SharedStates(gb, BANK_DollBoyFunc) {}

	void start(); // DollBoyFunc
	void init(); // .Init
	void barrel_phase(); // .BarrelPhase
	void init_walking_phase(); // .InitWalkingPhase
	void walking_phase(); // .WalkingPhase
	void hit_wario(); // .HitWario
	void wait_then_do_nothing(); // .WaitThenDoNothing
	void do_nothing() { no_actions(); } // .DoNothing
	void defeated(); // .Defeated
	void update_remaining_parts(); // UpdateDollBoyRemainingParts
	void ground_shake(); // DollBoyGroundShake

private:
	void copy_pals(uint16_t pals);
	void after_fall();
	void fall(uint8_t frame, uint8_t shake, uint8_t end, uint16_t movement);
	void fall_wait_1_barrel() { fall(18, 26, 30, ADDR_Data_60b80); }
	void fall_immediately() { fall(2, 10, 14, ADDR_Data_60880); }
	void set_stunned();
	void update_stunned();
	void jump_platform(uint16_t movement);
	void show_stars(uint16_t frameset, uint16_t params);
	void walk(); // .handle_walk_movement
	void switch_direction();
};

class DollBoyHelper : public SharedStates {
public:
	explicit DollBoyHelper(GB *gb) : SharedStates(gb, BANK_DollBoyFunc) {}

	void barrel(uint8_t part); // DollBoyBarrelFunc
	void barrel_start_delay(); // .StartDelay
	void barrel_main(); // .Main
	void hammer(); // DollBoyHammerFunc
	void hammer_init(); // .Init
	void hammer_update(); // .Update
	void hammer_hit(Side side); // .HitLeft / .HitRight
	void platform(); // HammerPlatformFunc
	void platform_down(); // .MoveDown
	void platform_up(); // .MoveUp
	void spawner(); // HammerPlatformSpawnerFunc
	void spawner_spawn(); // .SpawnHammerPlatform
	void spawner_do_nothing(); // .DoNothing

private:
	void barrel_fall(uint8_t shake, uint8_t end, uint16_t movement);
	void end_flashing();
};

} // namespace

void DollBoy::start()
{
	room_.is_boss_battle() = TRUE;
	flags() &= ~OBJFLAG_INVISIBLE;
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	substate() = (substate() & OBJSUBFLAGS_MASK) | 0x5 | OBJSUBFLAG_HDIR;
	set_update(INIT);
	set_sides(-12, 11);
	set_bottom(0);
	set_top(-28);
	set_frameset(frames::START);
	state_duration() = DOLLBOY_START_DELAY;
}

// on screen a while: the battle starts
void DollBoy::init()
{
	if (!(flags() & OBJFLAG_ON_SCREEN))
		return;
	if (!count_down())
		return;
	set_update(BARREL_PHASE);
	bosses_.doll_boy_no_flashing_barrel() = TRUE;
	var1() = 0;
	bosses_.doll_boy_fall_immediately_middle_barrel() = 0;
	bosses_.doll_boy_hammer_range() = 0;
	bosses_.doll_boy_active_barrels() = DOLLBOY_BARREL1 | DOLLBOY_BARREL2 | DOLLBOY_BARREL3;
	bosses_.boss_state() = BOSS_REGULAR;
	home::update_level_music(gb_);
}

void DollBoy::copy_pals(uint16_t pals)
{
	copy_and_apply_ob_pals(pals, screen_.ob_pals(4), 2, 4);
}

void DollBoy::after_fall()
{
	set_frameset(frames::START);
	var1() = 0;
}

// down onto the next barrel (var3 the movement's index): the frameset at
// frame, the ground shaking at shake, landed at end
void DollBoy::fall(uint8_t frame, uint8_t shake, uint8_t end, uint16_t movement)
{
	uint8_t at = var3();
	if (at == frame) {
		set_frameset(frames::FALL);
	} else if (at == shake) {
		ground_shake();
	} else if (at == end) {
		after_fall();
		return;
	}
	apply_y_movement(movement);
}

// throws hammers; falls when a barrel under him is attacked (var1 8)
void DollBoy::barrel_phase()
{
	switch (var1()) {
	case 0x00:
		if (wario_.transformation() == TRANSFORMATION_BOUNCY_WARIO) {
			set_update(DO_NOTHING);
			bosses_.boss_state() = 0;
			return;
		}
		if (substate() == (0x2 | OBJSUBFLAG_HDIR)) { // on the floor
			set_update(INIT_WALKING_PHASE);
			set_interaction(OBJ_INTERACTION_0B);
			state_duration() = DOLLBOY_WALKING_PHASE_DELAY;
			return;
		}
		update_remaining_parts();
		if (var1() == 8)
			return;
		if (random_byte(gb_) < DOLLBOY_THROW_HAMMER_ODDS)
			return;
		set_frameset(frames::BARREL_PHASE);
		state_duration() = DOLLBOY_THROW_HAMMER_DELAY;
		var1() = 1;
		return;
	case 0x01: { // the hammer out partway, each longer than the last
		update_remaining_parts();
		if (var1() == 8)
			return;
		if (count_down()) {
			after_fall();
			return;
		}
		if (state_duration() != 19)
			return;
		uint8_t &range = bosses_.doll_boy_hammer_range();
		if (range == HAMMER_LONG)
			range = 0;
		++range;
		play_sfx(SFX_0A2);
		create_object_at_offset(rom::OBJ_PARAMS_DOLL_BOY_HAMMER);
		return;
	}
	case 0x08:
		set_frameset(frames::START);
		var1() = 9;
		var3() = 0;
		break;
	case 0x09:
		break;
	default:
		return;
	}
	// waits on the barrels still under the one attacked
	uint8_t height = substate() & 0x0f;
	uint8_t barrels = bosses_.doll_boy_active_barrels();
	if (height == 0x4) {
		if (barrels == (DOLLBOY_BARREL1 | DOLLBOY_BARREL2)) { // the bottom barrel
			bosses_.doll_boy_fall_immediately_middle_barrel() = TRUE;
			fall(34, 42, 46, tables::BARREL_PHASE);
		} else if (barrels == (DOLLBOY_BARREL1 | DOLLBOY_BARREL3)) { // the middle one
			fall_wait_1_barrel();
		} else {
			fall_immediately();
		}
		return;
	}
	if (height != 0x3) {
		fall_immediately();
		return;
	}
	if (barrels == DOLLBOY_BARREL1)
		fall_wait_1_barrel();
	else if (barrels == DOLLBOY_BARREL3 || bosses_.doll_boy_fall_immediately_middle_barrel())
		fall_immediately();
	else
		fall_wait_1_barrel();
}

void DollBoy::init_walking_phase()
{
	if (!count_down())
		return;
	set_frameset(frames::WALKING_PHASE);
	set_update(WALKING_PHASE);
	state() = 0;
	var1() = 0;
	copy_pals(rom::DOLL_BOY_GREEN_PALS);
}

void DollBoy::set_stunned()
{
	play_sfx(SFX_0A4);
	state() = OBJSTATE_5C;
	bool right = facing_right();
	var3() = 0;
	set_frameset(right ? frames::SET_STUNNED_RIGHT : frames::SET_STUNNED_LEFT);
	state_duration() = DOLLBOY_STUN_DURATION;
	var1() = 255;
	copy_pals(rom::DOLL_BOY_RED_PALS);
}

// red, until it's over (green again near the end); then faces Wario
void DollBoy::update_stunned()
{
	look_at(y(), x());
	if (!landing_floor()) {
		apply_y_movement(rom::FALLING_Y_VEL_LIGHT);
		return;
	}
	stand_on_floor();
	if (!count_down()) {
		if (state_duration() == 10)
			copy_pals(rom::DOLL_BOY_GREEN_PALS);
		return;
	}
	state() = 0;
	bool right = facing_right();
	const bool wario_right = left_of_wario();
	uint16_t frameset;
	uint8_t duration;
	if (!right) {
		frameset = wario_right ? frames::STUNNED_RIGHT : frames::STUNNED_LEFT;
		duration = wario_right ? DOLLBOY_TURN_DELAY : 0;
	} else {
		frameset = wario_right ? frames::WALKING_PHASE : frames::STUNNED_LEFT_2;
		duration = wario_right ? 0 : DOLLBOY_TURN_DELAY;
	}
	set_frameset(frameset);
	state_duration() = duration;
	var1() = 0;
	var3() = 0;
}

// to the platform below or above
void DollBoy::jump_platform(uint16_t movement)
{
	if (state_duration()) {
		--state_duration();
		return;
	}
	apply_y_movement(movement);
	if (var3() == 10)
		ground_shake();
	if (--var1())
		return;
	var1() = 60;
	state() = 0;
}

// his hammer hit Wario
void DollBoy::show_stars(uint16_t frameset, uint16_t params)
{
	set_update(HIT_WARIO);
	var3() = 0;
	bosses_.boss_state() = 0;
	stop_sfx(gb_);
	set_frameset(frameset);
	state_duration() = 1;
	create_object_at_offset(params);
}

// a step, bouncy as the foot comes down; turns at walls
void DollBoy::walk()
{
	if (object_.frameset_offset() == 0x06 && frame_duration() == 1)
		play_sfx(SFX_0A2);
	bool right = facing_right();
	look_at(y() - 4, right ? x() + 11 : x() - 12);
	if (solid()) {
		set_frameset(right ? frames::STUNNED_LEFT_2 : frames::STUNNED_RIGHT);
		state_duration() = DOLLBOY_TURN_DELAY;
		var3() = 0;
		return;
	}
	if (object_.frameset_offset() < 0x06)
		return;
	set_interaction(OBJ_INTERACTION_BOUNCY);
	move(right ? RIGHT : LEFT);
}

// turning (a hop, the ground shaking), or walking; jumps to Wario's
// platform from the middle of the room after a while
void DollBoy::switch_direction()
{
	if (state_duration()) {
		if (count_down()) {
			set_frameset(facing_right() ? frames::WALKING_PHASE : frames::STUNNED_LEFT);
			return;
		}
		if (var3() == 23) {
			turn_round();
			ground_shake();
		}
		apply_y_movement(moves::SWITCH_DIRECTION);
		return;
	}
	if (var1()) {
		--var1();
		walk();
		return;
	}
	uint8_t x_screen = screen_x();
	uint8_t wario_y = wario_.screen_y_pos();
	uint8_t own_y = screen_y();
	if (x_screen >= 0x78 || x_screen < 0x18 || wario_y < 0x28 || own_y >= 0xa0) {
		walk();
		return;
	}
	uint8_t dy = static_cast<uint8_t>(own_y - wario_y);
	uint8_t s;
	if (own_y < wario_y) {
		if (dy >= static_cast<uint8_t>(-0x1f)) {
			walk();
			return;
		}
		s = 0x5a; // to the platform below
	} else {
		if (dy < 0x20) {
			walk();
			return;
		}
		s = 0x5b; // to the platform above
	}
	state() = s;
	var3() = 0;
	var1() = 30;
	state_duration() = DOLLBOY_JUMP_DELAY;
}

// on the floor: walks, jumps between platforms; bumped, hit, stunned and
// knocked over
void DollBoy::walking_phase()
{
	set_interaction(OBJ_INTERACTION_01);
	uint8_t s = state();
	switch (s) {
	case 0x00:
		switch_direction();
		return;
	case 0x5a:
		jump_platform(tables::WALKING_PHASE);
		return;
	case 0x5b:
		jump_platform(tables::WALKING_PHASE_2);
		return;
	case 0x5c:
		update_stunned();
		return;
	case 0x02:
	case 0x03:
		state() = s == OBJSTATE_BUMP_LEFT_START ? 0x32 : 0x33;
		state_duration() = 12;
		var2() = 2;
		return;
	case 0x32:
		bumped(RIGHT);
		return;
	case 0x33:
		bumped(LEFT);
		return;
	case 0x0b:
		show_stars(frames::WALKING_PHASE_2, rom::OBJ_PARAMS_DOLL_BOY_HAMMER_STARS_LEFT);
		return;
	case 0x0c:
		show_stars(frames::WALKING_PHASE_3, rom::OBJ_PARAMS_DOLL_BOY_HAMMER_STARS_RIGHT);
		return;
	default:
		break;
	}
	s &= 0xfe;
	if (s == OBJSTATE_WOBBLE_LEFT_START) {
		set_stunned();
		return;
	}
	bool stunned = var1() == 255;
	if (s != OBJSTATE_ATTACKED_LEFT_START) {
		if (stunned) {
			set_stunned();
			return;
		}
		state_duration() = 1;
		update_stunned();
		return;
	}
	if (!stunned) {
		set_stunned();
		return;
	}
	// attacked while stunned: beaten
	state() = OBJSTATE_48;
	substate() &= OBJSUBFLAGS_MASK;
	var3() = 0;
	state_duration() = DOLLBOY_DEFEAT_DURATION;
	set_update(DEFEATED);
	flags() |= OBJFLAG_PRIORITY;
	set_block_object(0x05);
	stop_music2(gb_);
	set_frameset(frames::WALKING_PHASE_4);
}

void DollBoy::hit_wario()
{
	no_actions();
	if (state_duration()) {
		--state_duration();
		play_sfx(SFX_049);
	}
	look_at(y(), x());
	if (!landing_floor()) {
		apply_y_movement(rom::FALLING_Y_VEL_LIGHT);
		return;
	}
	stand_on_floor();
	set_update(WAIT_THEN_DO_NOTHING);
	state_duration() = DOLLBOY_AFTER_HIT_DELAY;
}

void DollBoy::wait_then_do_nothing()
{
	if (!count_down())
		return;
	set_update(DO_NOTHING);
	set_frameset(facing_right() ? frames::WAIT_THEN_DO_NOTHING_RIGHT : frames::WAIT_THEN_DO_NOTHING_LEFT);
}

// off the bottom of the screen: the boss is beaten
void DollBoy::defeated()
{
	no_actions();
	if (screen_y() >= 0xd0) {
		flags() = 0;
		bosses_.boss_state() = BOSS_DEFEATED;
		home::update_level_music(gb_);
		room_.is_boss_battle() = 0;
		ground_shake();
		return;
	}
	if (state_duration()) {
		if (state_duration() == 27) {
			stop_sfx(gb_);
			copy_pals(rom::DOLL_BOY_RED_PALS);
		}
		if (count_down())
			play_sfx(SFX_0A3);
	}
	apply_y_movement(moves::DEFEATED);
}

// a barrel attacked from under him: its bit out of the parts left (the id's
// low nibble), and down a barrel
void DollBoy::update_remaining_parts()
{
	if (substate() == 1)
		return;
	uint8_t part = object_.id() & 0x0f;
	uint8_t parts = bosses_.doll_boy_remaining_parts();
	if (!(parts & part))
		return;
	bosses_.doll_boy_remaining_parts() = static_cast<uint8_t>(~part & parts);
	var1() = 8;
	--substate();
}

void DollBoy::ground_shake()
{
	play_sfx(SFX_061);
	Object::ground_shake(24);
}

void DollBoyHelper::barrel(uint8_t part)
{
	substate() = part;
	flags() &= ~OBJFLAG_INVISIBLE;
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	set_update(BARREL_START_DELAY);
	set_frameset(frames::BARREL);
	set_sides(-8, 7);
	set_bottom(0);
	var1() = 0;
}

// until a barrel may flash
void DollBoyHelper::barrel_start_delay()
{
	frame_duration() = 2;
	if (!bosses_.doll_boy_no_flashing_barrel())
		return;
	set_update(BARREL_MAIN);
}

void DollBoyHelper::barrel_fall(uint8_t shake, uint8_t end, uint16_t movement)
{
	uint8_t at = var3();
	if (at == shake) {
		DollBoy(gb_).ground_shake();
	} else if (at == end) {
		var1() = 0;
		return;
	}
	apply_y_movement(movement);
}

void DollBoyHelper::end_flashing()
{
	set_frameset(frames::BARREL);
	set_update(BARREL_MAIN);
	bosses_.doll_boy_no_flashing_barrel() = TRUE;
}

// one barrel at a time flashes (when it's the last, or not level with
// Wario); attacked then, it's knocked out from under Doll Boy. Falls when
// one under it goes (var1 8)
void DollBoyHelper::barrel_main()
{
	switch (var1()) {
	case 0x00: {
		DollBoy(gb_).update_remaining_parts();
		if (var1() == 8)
			return;
		if ((object_.id() & 0x03) != (game_.global_counter() & 0x03))
			return;
		if (!bosses_.doll_boy_no_flashing_barrel())
			return;
		uint8_t barrels = bosses_.doll_boy_active_barrels();
		if (barrels != DOLLBOY_BARREL1 && barrels != DOLLBOY_BARREL2 && barrels != DOLLBOY_BARREL3) {
			uint8_t dy = dy_from_wario();
			if (dy < 8 || dy >= static_cast<uint8_t>(-8))
				return;
		}
		bosses_.doll_boy_no_flashing_barrel() = 0;
		state_duration() = static_cast<uint8_t>(BARREL_FLASH_DELAY + (random_byte(gb_) & 0x03));
		var1() = 1;
		return;
	}
	case 0x01:
		if (!count_down())
			return;
		set_frameset(frames::BARREL_MAIN);
		state_duration() = BARREL_FLASH_DURATION;
		var1() = 2;
		state() = 0;
		return;
	case 0x02: {
		if (wario_.transformation() == TRANSFORMATION_BOUNCY_WARIO) {
			state_duration() = 0;
			var1() = 0;
			end_flashing();
			return;
		}
		if ((flags() & OBJFLAG_ON_SCREEN) && !(game_.global_counter() & 0x07))
			play_sfx(SFX_06A);
		if (state() == OBJSTATE_ATTACKED_RIGHT_START) { // attacked
			substate() &= OBJSUBFLAGS_MASK;
			var3() = 0;
			var2() = 1;
			set_frameset(frames::BARREL);
			set_update(ATTACKED_LEFT);
			play_sfx(SFX_017);
			uint8_t id = object_.id();
			uint8_t knocked, remaining;
			if (id == DOLL_BOY_BARREL1) {
				knocked = DOLLBOY_BARREL1;
				remaining = DOLLBOY_DOLL;
			} else if (id == 0x42) {
				knocked = DOLLBOY_BARREL2;
				remaining = DOLLBOY_BARREL1 | DOLLBOY_DOLL;
			} else {
				knocked = DOLLBOY_BARREL3;
				remaining = DOLLBOY_BARREL1 | DOLLBOY_BARREL2 | DOLLBOY_DOLL;
			}
			bosses_.doll_boy_active_barrels() &= static_cast<uint8_t>(0xff ^ knocked);
			bosses_.doll_boy_remaining_parts() = remaining;
			bosses_.doll_boy_no_flashing_barrel() = TRUE;
			return;
		}
		if (!count_down())
			return;
		var1() = 0;
		end_flashing();
		return;
	}
	case 0x08:
		var1() = 9;
		var3() = 0;
		break;
	case 0x09:
		break;
	default:
		return;
	}
	if (object_.id() == DOLL_BOY_BARREL1 && bosses_.doll_boy_active_barrels() == (DOLLBOY_BARREL1 | DOLLBOY_BARREL2))
		barrel_fall(0x1a, 0x1e, tables::BARREL_MAIN);
	else
		barrel_fall(0x0a, 0x0e, tables::BARREL_MAIN_2);
}

void DollBoyHelper::hammer()
{
	set_update(HAMMER_INIT);
	flags() |= OBJFLAG_NO_COLLISION;
}

// thrown from below Wario, it flies straight right
void DollBoyHelper::hammer_init()
{
	set_update(HAMMER_UPDATE);
	uint8_t dy = dy_from_wario();
	if (dy < 0xec)
		return;
	++var1();
}

// an arc by the hammer's range; hit, it falls away
void DollBoyHelper::hammer_update()
{
	if (state()) {
		bool left = left_of_wario();
		set_update(left ? HAMMER_HIT_LEFT : HAMMER_HIT_RIGHT);
		var3() = 0;
		play_sfx(SFX_049);
		create_object_here(rom::OBJ_PARAMS_STARS_CENTRE);
		return;
	}
	if (var1()) {
		move_fast(RIGHT);
		return;
	}
	apply_y_movement(moves::HAMMER_UPDATE);
	uint16_t movement;
	switch (static_cast<uint8_t>(bosses_.doll_boy_hammer_range())) {
	case HAMMER_SHORT: movement = tables::HAMMER_UPDATE_MOVEMENT; break;
	case HAMMER_MID_SHORT: movement = tables::HAMMER_UPDATE_MOVEMENT_HAMMER_MID_SHORT; break;
	case HAMMER_MID_LONG: movement = tables::HAMMER_UPDATE_MOVEMENT_HAMMER_MID_LONG; break;
	default: movement = tables::HAMMER_UPDATE_MOVEMENT_HAMMER_MID_LONG_2; break;
	}
	apply_x_movement(movement);
}

void DollBoyHelper::hammer_hit(Side side)
{
	move(side);
	no_actions();
	apply_y_movement(moves::HAMMER_HIT);
}

void DollBoyHelper::platform()
{
	set_update(PLATFORM_MOVE_DOWN);
	var2() = object_.y().lo();
	var3() = object_.y().hi();
	platform_down();
}

// down (carrying Wario) until hit or its time's up
void DollBoyHelper::platform_down()
{
	one_way_platform();
	if (state() || !--state_duration()) {
		set_update(PLATFORM_MOVE_UP);
		state() = 0;
		return;
	}
	if (!(flags() & OBJFLAG_STEPPED)) {
		move_down_slowly();
		return;
	}
	flags() &= ~OBJFLAG_STEPPED;
	if (!(game_.global_counter() & 1))
		return;
	move_wario_down(1);
	home::handle_downwards_floor_transition(gb_);
	move_down();
}

// back up to where it started (var2, var3)
void DollBoyHelper::platform_up()
{
	one_way_platform();
	if (object_.y().lo() == var2() && object_.y().hi() == var3()) {
		set_update(PLATFORM_MOVE_DOWN);
		state() = 0;
		state_duration() = HAMMER_PLATFORM_DURATION;
		return;
	}
	if (!(flags() & OBJFLAG_STEPPED)) {
		move_up_slowly();
		return;
	}
	flags() &= ~OBJFLAG_STEPPED;
	if (!(game_.global_counter() & 1))
		return;
	move_wario_up(1);
	home::handle_upwards_floor_transition(gb_);
	move_up();
}

void DollBoyHelper::spawner()
{
	set_update(SPAWNER_SPAWN);
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	state_duration() = 150;
	spawner_do_nothing();
}

// a hammer platform after 150 frames
void DollBoyHelper::spawner_spawn()
{
	if (count_down()) {
		set_update(SPAWNER_DO_NOTHING);
		create_object_at_offset(rom::OBJ_PARAMS_HAMMER_PLATFORM);
	}
	spawner_do_nothing();
}

void DollBoyHelper::spawner_do_nothing()
{
	frame_duration() = 2;
	no_actions();
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(DollBoyFunc), [](GB *gb) { DollBoy(gb).start(); }},
	{OBJECT_UPDATE(DollBoyFunc__Init), [](GB *gb) { DollBoy(gb).init(); }},
	{OBJECT_UPDATE(DollBoyFunc__BarrelPhase), [](GB *gb) { DollBoy(gb).barrel_phase(); }},
	{OBJECT_UPDATE(DollBoyFunc__InitWalkingPhase), [](GB *gb) { DollBoy(gb).init_walking_phase(); }},
	{OBJECT_UPDATE(DollBoyFunc__WalkingPhase), [](GB *gb) { DollBoy(gb).walking_phase(); }},
	{OBJECT_UPDATE(DollBoyFunc__HitWario), [](GB *gb) { DollBoy(gb).hit_wario(); }},
	{OBJECT_UPDATE(DollBoyFunc__WaitThenDoNothing), [](GB *gb) { DollBoy(gb).wait_then_do_nothing(); }},
	{OBJECT_UPDATE(DollBoyFunc__DoNothing), [](GB *gb) { DollBoy(gb).do_nothing(); }},
	{OBJECT_UPDATE(DollBoyFunc__Defeated), [](GB *gb) { DollBoy(gb).defeated(); }},
	{OBJECT_UPDATE(DollBoyBarrel1Func), [](GB *gb) { DollBoyHelper(gb).barrel(0x03); }},
	{OBJECT_UPDATE(DollBoyBarrel2Func), [](GB *gb) { DollBoyHelper(gb).barrel(0x02); }},
	{OBJECT_UPDATE(DollBoyBarrel3Func), [](GB *gb) { DollBoyHelper(gb).barrel(0x01); }},
	{OBJECT_UPDATE(DollBoyBarrelFunc__StartDelay), [](GB *gb) { DollBoyHelper(gb).barrel_start_delay(); }},
	{OBJECT_UPDATE(DollBoyBarrelFunc__Main), [](GB *gb) { DollBoyHelper(gb).barrel_main(); }},
	{OBJECT_UPDATE(DollBoyHammerFunc), [](GB *gb) { DollBoyHelper(gb).hammer(); }},
	{OBJECT_UPDATE(DollBoyHammerFunc__Init), [](GB *gb) { DollBoyHelper(gb).hammer_init(); }},
	{OBJECT_UPDATE(DollBoyHammerFunc__Update), [](GB *gb) { DollBoyHelper(gb).hammer_update(); }},
	{OBJECT_UPDATE(DollBoyHammerFunc__HitLeft), [](GB *gb) { DollBoyHelper(gb).hammer_hit(DollBoyHelper::LEFT); }},
	{OBJECT_UPDATE(DollBoyHammerFunc__HitRight), [](GB *gb) { DollBoyHelper(gb).hammer_hit(DollBoyHelper::RIGHT); }},
	{OBJECT_UPDATE(HammerPlatformFunc), [](GB *gb) { DollBoyHelper(gb).platform(); }},
	{OBJECT_UPDATE(HammerPlatformFunc__MoveDown), [](GB *gb) { DollBoyHelper(gb).platform_down(); }},
	{OBJECT_UPDATE(HammerPlatformFunc__MoveUp), [](GB *gb) { DollBoyHelper(gb).platform_up(); }},
	{OBJECT_UPDATE(HammerPlatformSpawnerFunc), [](GB *gb) { DollBoyHelper(gb).spawner(); }},
	{OBJECT_UPDATE(HammerPlatformSpawnerFunc__SpawnHammerPlatform), [](GB *gb) { DollBoyHelper(gb).spawner_spawn(); }},
	{OBJECT_UPDATE(HammerPlatformSpawnerFunc__DoNothing), [](GB *gb) { DollBoyHelper(gb).spawner_do_nothing(); }},
};

} // namespace wl3::level
