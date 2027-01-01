// Wormwould (wormwould.asm), the boss worm in the sand: it comes up on the
// side away from Wario, shoots rolling rocks high or low, and burrows again
// (moving to the other side when Wario's near); smashed three times it's
// beaten. And the rolling rocks and the palm trees (with their spawner).
// See object.hpp.
#include "../object.hpp"
#include "../../../coop/coop.hpp"
#include "../../data/level/bosses/wormwould.hpp"

namespace wl3::level {

namespace {

constexpr uint8_t WORMWOULD_IDLE_DURATION = 43;
constexpr uint8_t WORMWOULD_SHOOT_ROCK_DURATION = 69;
constexpr uint8_t WORMWOULD_BURROW_DELAY = 26;
constexpr uint8_t WORMWOULD_HURT_DURATION = 50;
constexpr uint8_t WORMWOULD_UNDERGROUND_DURATION = 30;

class Wormwould : public Object {
public:
	explicit Wormwould(GB *gb) : Object(gb, BANK_WormwouldFunc) {}

	void start(); // WormwouldFunc
	void init(); // .Init
	void do_nothing() { no_actions(); } // .DoNothing
	void main(); // .Main
	void underground(); // .Underground
	void defeated_raise(); // .DefeatedRaise
	void defeated_wait(); // .DefeatedWait
	void defeated_fall(); // .DefeatedFall

private:
	uint16_t frameset(uint16_t left, uint16_t right) { return facing_right() ? right : left; }
	void leave();
	void change_side(); // .check_change_side
	void set_burrowing();
	void start_shoot();
	void set_idle();
	void spawn_rock(uint16_t left, uint16_t right);
};

class WormwouldHelper : public Object {
public:
	explicit WormwouldHelper(GB *gb) : Object(gb, BANK_WormwouldFunc) {}

	void rock_rolling(uint16_t then, Side side); // RollingRockFunc_Left / _Right
	void rock_moving(Side side); // .MoveLeft / .MoveRight
	void rock(); // RollingRockFunc
	void rock_hit(); // .Hit
	void palm_tree_spawner(); // PalmTreeSpawnerFunc
	void spawn_palm_trees(); // .SpawnTrees
	void palm_tree_spawner_wait(); // .Wait
	void palm_tree(); // PalmTreeFunc
	void palm_tree_update(); // .Update
};

} // namespace

void Wormwould::start()
{
	set_update(INIT);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
	substate() = (substate() & OBJSUBFLAGS_MASK) | (3 + 1) | OBJSUBFLAG_UNK_4 | OBJSUBFLAG_HDIR;
	set_sides(-8, 7);
	set_bottom(30);
	set_frameset(frames::START);
}

// once Wario's on its floor (either, of two players): down into the sand, and
// the battle starts
void Wormwould::init()
{
	no_actions();
	const auto other = coop::partner_wario(gb_);
	if (object_.y().lo() != wario_.y().lo() && !(other && other->y == y()))
		return;
	var2() = 32;
	move_down_by_var2();
	bosses_.boss_state() = BOSS_REGULAR;
	home::update_level_music(gb_);
	room_.is_boss_battle() = TRUE;
	change_side();
}

void Wormwould::leave()
{
	if (coop::hand_over_battle(gb_))
		return;
	set_update(DO_NOTHING);
	bosses_.boss_state() = NONE;
	home::update_level_music(gb_);
}

// comes up facing Wario, moved to the other side ($70 pixels over) when
// he's behind it or close
void Wormwould::change_side()
{
	bool left_side = facing_right();
	bool change = false;
	if (flags() & OBJFLAG_ON_SCREEN) {
		uint8_t own = static_cast<uint8_t>(screen_x() + 0x2a);
		uint8_t wario = static_cast<uint8_t>(wario_.screen_x_pos() + 0x2a);
		uint8_t ahead = left_side ? static_cast<uint8_t>(wario - own) : static_cast<uint8_t>(own - wario);
		change = (left_side ? wario < own : own < wario) || ahead < 0x38;
	}
	uint16_t frameset;
	if (!change) {
		frameset = left_side ? frames::START : frames::CHANGE_SIDE_RIGHT;
	} else if (left_side) {
		face(LEFT);
		frameset = frames::CHANGE_SIDE_RIGHT;
		uint16_t x_pos = static_cast<uint16_t>(x() + 0x70);
		object_.x() = x_pos;
	} else {
		face(RIGHT);
		frameset = frames::START;
		uint16_t x_pos = static_cast<uint16_t>(x() - 0x70);
		object_.x() = x_pos;
	}
	set_frameset(frameset);
	set_update(MAIN);
	flags() &= ~OBJFLAG_INVISIBLE;
	state_duration() = 0;
	var1() = object_.y().lo();
	var2() = object_.y().hi();
	var3() = 65;
	state() = OBJSTATE_SPECIAL_1;
	set_interaction(OBJ_INTERACTION_WORMWOULD);
	play_sfx(SFX_11A);
}

void Wormwould::set_burrowing()
{
	state() = OBJSTATE_5C;
	set_frameset(frameset(frames::SET_BURROWING, frames::SET_BURROWING_2));
}

void Wormwould::start_shoot()
{
	set_frameset(frameset(frames::START_SHOOT, frames::START_SHOOT_2));
	state_duration() = WORMWOULD_SHOOT_ROCK_DURATION;
	state() = OBJSTATE_5A;
}

void Wormwould::set_idle()
{
	state() = 0;
	state_duration() = WORMWOULD_IDLE_DURATION;
}

void Wormwould::spawn_rock(uint16_t left, uint16_t right)
{
	play_sfx(SFX_TEMPLE_ROCK);
	create_object_at_offset(facing_right() ? right : left);
}

// rises ($2d), shoots ($5a high, $5b low), idles (0), burrows ($5c);
// attacked, it burrows; smashed, it's hurt
void Wormwould::main()
{
	uint8_t s = state();
	switch (s) {
	case 0x00:
		if (static_cast<uint8_t>(screen_y() + 0x20) < 0x20) {
			leave();
			return;
		}
		if (!count_down())
			return;
		start_shoot();
		return;
	case 0x34: // after an attack
		if (state_duration() == 16)
			play_sfx(SFX_0A6);
		if (!count_down())
			return;
		set_burrowing();
		return;
	case 0x5a: // a rock high
		--state_duration();
		if (state_duration() == WORMWOULD_SHOOT_ROCK_DURATION - 48) {
			spawn_rock(rom::OBJ_PARAMS_HIGH_ROLLING_ROCK_LEFT, rom::OBJ_PARAMS_HIGH_ROLLING_ROCK_RIGHT);
			return;
		}
		if (state_duration())
			return;
		set_frameset(frameset(frames::CHANGE_SIDE_RIGHT, frames::START));
		set_idle();
		return;
	case 0x2d: // rising; the low rock early in the fight
		if ((substate() & 0x0f) < 3 && var3() == 30) {
			set_frameset(frameset(frames::MAIN, frames::MAIN_2));
			state_duration() = 34;
			state() = OBJSTATE_5B;
			return;
		}
		if (--var3()) {
			move_up();
			return;
		}
		if ((substate() & 0x0f) < 3 + 1)
			start_shoot();
		else
			set_idle();
		return;
	case 0x5b: // a rock low
		--state_duration();
		if (state_duration() == 10) {
			spawn_rock(rom::OBJ_PARAMS_LOW_ROLLING_ROCK_LEFT, rom::OBJ_PARAMS_LOW_ROLLING_ROCK_RIGHT);
			return;
		}
		if (state_duration())
			return;
		state_duration() = 1;
		set_burrowing();
		return;
	case 0x5c: // down to where it rose from (slowly at first)
		if ((substate() & 0x0f) >= 3 + 1 && !state_duration() && !(game_.global_counter() & 1))
			return;
		if (object_.y().lo() != var1() || object_.y().hi() != var2()) {
			move_down();
			return;
		}
		if ((substate() & 0x0f) == 1) {
			var3() = 33;
			set_update(DEFEATED_RAISE);
			set_block_object(0x05);
			play_sfx(SFX_0A7);
			return;
		}
		state_duration() = WORMWOULD_UNDERGROUND_DURATION;
		set_update(UNDERGROUND);
		flags() |= OBJFLAG_INVISIBLE;
		return;
	default:
		break;
	}
	s &= 0xfe;
	if (s == OBJSTATE_ATTACKED_LEFT_START) {
		state() = OBJSTATE_ATTACKED_LEFT;
		set_frameset(frameset(frames::MAIN_3, frames::MAIN_4));
		state_duration() = WORMWOULD_BURROW_DELAY;
		return;
	}
	if (s == OBJSTATE_WOBBLE_LEFT_START) {
		state_duration() = 1;
		set_burrowing();
		return;
	}
	if (s == OBJSTATE_VANISH_TOUCH) { // smashed
		state() = OBJSTATE_3A;
		set_frameset(frameset(frames::MAIN_5, frames::MAIN_6));
		state_duration() = WORMWOULD_HURT_DURATION;
		set_interaction(OBJ_INTERACTION_0B);
		set_top(-16);
		decrement_boss_hits();
		var3() = 0;
		play_sfx(SFX_VANISH);
		return;
	}
	if (s == OBJSTATE_3A) { // hurt
		apply_y_movement(moves::MAIN);
		if (state_duration() == 30)
			play_sfx(SFX_0A7);
		if (!count_down())
			return;
		state() = OBJSTATE_5C;
		if ((substate() & 0x0f) == 1) {
			stop_music2(gb_);
			return;
		}
		set_top(-26);
		set_frameset(frameset(frames::MAIN_7, frames::MAIN_8));
		return;
	}
	state() = 0;
}

void Wormwould::underground()
{
	no_actions();
	if (screen_y() < 0x3a) {
		leave();
		return;
	}
	if (!count_down())
		return;
	flags() &= ~OBJFLAG_INVISIBLE;
	change_side();
}

void Wormwould::defeated_raise()
{
	no_actions();
	if (--var3()) {
		move_up_fast();
		return;
	}
	set_frameset(frameset(frames::DEFEATED_RAISE, frames::DEFEATED_RAISE_2));
	state_duration() = 30;
	set_update(DEFEATED_WAIT);
}

void Wormwould::defeated_wait()
{
	no_actions();
	if (!state_duration()) {
		set_update(DEFEATED_FALL);
		play_sfx(SFX_0A3);
		defeated_fall();
		return;
	}
	if (!count_down())
		return;
	face(wario_side());
	substate() &= ~OBJSUBFLAG_UNK_4;
	substate() &= 0x80;
	var3() = 0;
	flags() |= OBJFLAG_PRIORITY;
	bosses_.boss_state() = BOSS_DEFEATED;
	home::update_level_music(gb_);
	room_.is_boss_battle() = 0;
}

void Wormwould::defeated_fall()
{
	no_actions();
	apply_y_movement(moves::DEFEATED_FALL);
	move(other(facing()));
}

// Takes no actions for its duration, then rolls on (then: .MoveLeft /
// .MoveRight)
void WormwouldHelper::rock_rolling(uint16_t then, Side side)
{
	no_actions();
	if (count_down())
		set_update(then);
	rock_moving(side);
}

void WormwouldHelper::rock_moving(Side side)
{
	move_fast(side);
	rock();
}

// along the floor (high rocks: var1); hit, it's knocked away
void WormwouldHelper::rock()
{
	if (!state()) {
		apply_y_movement(var1() ? tables::ROCK_VAR1 : tables::ROCK_NOT_VAR1);
		return;
	}
	var3() = 0;
	set_update(ROLLING_ROCK_HIT);
	play_sfx(SFX_016);
}

void WormwouldHelper::rock_hit()
{
	no_actions();
	apply_y_movement(moves::ROCK_HIT);
	move_fast(facing());
}

void WormwouldHelper::palm_tree_spawner()
{
	set_update(PALM_TREE_SPAWN_TREES);
	substate() = (substate() & ~OBJSUBFLAG_UNINITIALISED) | OBJSUBFLAG_UNK_4;
	state_duration() = 240;
	palm_tree_spawner_wait();
}

// A short tree, a medium and a tall, 60 frames apart
void WormwouldHelper::spawn_palm_trees()
{
	switch (--state_duration()) {
	case 120: create_object_at_offset(rom::OBJ_PARAMS_PALM_TREE_SHORT); break;
	case 60: create_object_at_offset(rom::OBJ_PARAMS_PALM_TREE_MEDIUM); break;
	case 0:
		set_update(PALM_TREE_SPAWNER_WAIT);
		create_object_at_offset(rom::OBJ_PARAMS_PALM_TREE_TALL);
		break;
	}
	palm_tree_spawner_wait();
}

void WormwouldHelper::palm_tree_spawner_wait()
{
	frame_duration() = 2;
	no_actions();
}

void WormwouldHelper::palm_tree()
{
	set_update(PALM_TREE_UPDATE);
	copy_and_apply_ob_pals(rom::PALM_TREE_PALS, screen_.ob_pals(7), 1, 7);
}

// rises while var1 counts down, then (var2) opens
void WormwouldHelper::palm_tree_update()
{
	one_way_platform();
	if (var1()) {
		--var1();
		move_up();
		no_actions();
	} else if (var2()) {
		--var2();
		no_actions();
		return;
	}
	frame_duration() = 10;
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(WormwouldFunc), [](GB *gb) { Wormwould(gb).start(); }},
	{OBJECT_UPDATE(WormwouldFunc__Init), [](GB *gb) { Wormwould(gb).init(); }},
	{OBJECT_UPDATE(WormwouldFunc__DoNothing), [](GB *gb) { Wormwould(gb).do_nothing(); }},
	{OBJECT_UPDATE(WormwouldFunc__Main), [](GB *gb) { Wormwould(gb).main(); }},
	{OBJECT_UPDATE(WormwouldFunc__Underground), [](GB *gb) { Wormwould(gb).underground(); }},
	{OBJECT_UPDATE(WormwouldFunc__DefeatedRaise), [](GB *gb) { Wormwould(gb).defeated_raise(); }},
	{OBJECT_UPDATE(WormwouldFunc__DefeatedWait), [](GB *gb) { Wormwould(gb).defeated_wait(); }},
	{OBJECT_UPDATE(WormwouldFunc__DefeatedFall), [](GB *gb) { Wormwould(gb).defeated_fall(); }},
	{OBJECT_UPDATE(RollingRockFunc_Left), [](GB *gb) { WormwouldHelper(gb).rock_rolling(ROLLING_ROCK_MOVE_LEFT, WormwouldHelper::LEFT); }},
	{OBJECT_UPDATE(RollingRockFunc_Left__MoveLeft), [](GB *gb) { WormwouldHelper(gb).rock_moving(WormwouldHelper::LEFT); }},
	{OBJECT_UPDATE(RollingRockFunc_Right), [](GB *gb) { WormwouldHelper(gb).rock_rolling(ROLLING_ROCK_MOVE_RIGHT, WormwouldHelper::RIGHT); }},
	{OBJECT_UPDATE(RollingRockFunc_Right__MoveRight), [](GB *gb) { WormwouldHelper(gb).rock_moving(WormwouldHelper::RIGHT); }},
	{OBJECT_UPDATE(RollingRockFunc__Hit), [](GB *gb) { WormwouldHelper(gb).rock_hit(); }},
	{OBJECT_UPDATE(PalmTreeSpawnerFunc), [](GB *gb) { WormwouldHelper(gb).palm_tree_spawner(); }},
	{OBJECT_UPDATE(PalmTreeSpawnerFunc__SpawnTrees), [](GB *gb) { WormwouldHelper(gb).spawn_palm_trees(); }},
	{OBJECT_UPDATE(PalmTreeSpawnerFunc__Wait), [](GB *gb) { WormwouldHelper(gb).palm_tree_spawner_wait(); }},
	{OBJECT_UPDATE(PalmTreeFunc), [](GB *gb) { WormwouldHelper(gb).palm_tree(); }},
	{OBJECT_UPDATE(PalmTreeFunc__Update), [](GB *gb) { WormwouldHelper(gb).palm_tree_update(); }},
};

} // namespace wl3::level
