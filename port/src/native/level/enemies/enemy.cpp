#include "enemy.hpp"
#include "../../data/level/enemies/enemy.hpp"

namespace wl3::level {

namespace {

constexpr uint8_t STRONG_SHAKE = 0x10;
constexpr uint8_t LYING_FRAMES = 100;

} // namespace

// Most states come in pairs, for the left (even) and the right
void Enemy::run(uint8_t which)
{
	const Side side = which & 1 ? RIGHT : LEFT;
	if (which >= kind_.num_states) {
		impossible(gb_);
		return;
	}
	switch (which) {
	case OBJSTATE_00: reset(); return;
	case OBJSTATE_LAND: start_walking(); return;
	case OBJSTATE_BUMP_LEFT_START:
	case OBJSTATE_BUMP_RIGHT_START: start_bumped(side); return;
	case OBJSTATE_ATTACKED_LEFT_START:
	case OBJSTATE_ATTACKED_RIGHT_START: attacked(side); return;
	case OBJSTATE_PICKED_UP_LEFT_START:
	case OBJSTATE_PICKED_UP_RIGHT_START: start_picked_up(side); return;
	case OBJSTATE_WOBBLE_LEFT_START:
	case OBJSTATE_WOBBLE_RIGHT_START: start_wobble(side); return;
	case OBJSTATE_VANISH_TOUCH: pounded(); return;
	case OBJSTATE_0B:
	case OBJSTATE_0C:
	case OBJSTATE_0D:
	case OBJSTATE_0E: touched(which); return;
	case OBJSTATE_0F: start_lying(); return;
	case OBJSTATE_10: start_getting_up(); return;
	case OBJSTATE_STANDING_FALL_START: start_standing_fall(); return;
	case OBJSTATE_12: start_wobbling_fall(); return;
	case OBJSTATE_TURN_AROUND_START: start_turning(); return;
	case OBJSTATE_14:
	case OBJSTATE_15: start_knocked_off(side); return;
	case OBJSTATE_STUN_LEFT_START:
	case OBJSTATE_STUN_RIGHT_START: start_stunned(side); return;
	case OBJSTATE_18:
	case OBJSTATE_19: start_carried(side); return;
	case OBJSTATE_1A: start_hop(); return;
	case OBJSTATE_1B: hop(); return;
	case OBJSTATE_1C: start_wobbling(); return;
	case OBJSTATE_28:
	case OBJSTATE_29: flung(side); return;

	case OBJSTATE_WALK: walk(); return;
	case OBJSTATE_BUMP_LEFT:
	case OBJSTATE_BUMP_RIGHT: bumped_by(side); return;
	case OBJSTATE_3F: lying(); return;
	case OBJSTATE_40: getting_up(); return;
	case OBJSTATE_STANDING_FALL: standing_fall(); return;
	case OBJSTATE_TURN_AROUND: turning(); return;
	case OBJSTATE_STUN_LEFT:
	case OBJSTATE_STUN_RIGHT: stunned(side); return;
	case OBJSTATE_48:
	case OBJSTATE_49: carried(side); return;
	case OBJSTATE_FULL_THROW_LEFT_START:
	case OBJSTATE_FULL_THROW_RIGHT_START: start_fully_thrown(side); return;
	case OBJSTATE_FULL_THROW_LEFT:
	case OBJSTATE_FULL_THROW_RIGHT: fully_thrown(side); return;
	default:
		if (!run_shared(which))
			own_state(which);
		return;
	}
}

// -- What it does -----------------------------------------------------------

void Enemy::init(uint16_t update)
{
	flags() &= ~OBJFLAG_INVISIBLE;
	set_update(update);
	substate() &= ~OBJSUBFLAG_UNINITIALISED;
}

void Enemy::reset()
{
	set_interaction(OBJ_INTERACTION_01);
	set_hit_box();
	state() = OBJSTATE_FALL;
	face_wario();
	var3() = 0;
	show(kind_.standing);
}

void Enemy::own_state(uint8_t) { reset(); }

void Enemy::start_walking()
{
	set_interaction(OBJ_INTERACTION_01);
	state() = OBJSTATE_WALK;
	show(kind_.standing);
}

void Enemy::start_turning()
{
	enter(OBJSTATE_TURN_AROUND, kind_.turning, kind_.turn_frames);
	set_hit_box();
	set_interaction(OBJ_INTERACTION_01);
}

void Enemy::turning()
{
	if (!shaken() && turned(kind_.turns_at))
		state() = OBJSTATE_LAND;
}

// -- What's done to it ------------------------------------------------------

void Enemy::start_bumped(Side from)
{
	enter(by_side(from, OBJSTATE_BUMP_LEFT, OBJSTATE_BUMP_RIGHT), kind_.bumped, 12);
	var2() = 2;
	set_hit_box();
	set_interaction(OBJ_INTERACTION_01);
}

void Enemy::knock(uint8_t new_state, Look look, uint8_t speed)
{
	state() = new_state;
	no_actions();
	substate() &= OBJSUBFLAGS_MASK;
	var3() = 0;
	var2() = speed;
	show(look);
}

bool Enemy::shrugs_off(uint8_t power) const
{
	return kind_.tough && !wario_.transformation() && bosses_.effective_power_up() < power && (interaction() & INTERACTION_MASK);
}

void Enemy::attacked(Side from)
{
	if (shrugs_off(GARLIC))
		state() = by_side(from, OBJSTATE_WOBBLE_LEFT_START, OBJSTATE_WOBBLE_RIGHT_START);
	else
		knock(by_side(from, OBJSTATE_ATTACKED_LEFT, OBJSTATE_ATTACKED_RIGHT), kind_.knocked, kind_.tough ? 1 : 2);
}

void Enemy::flung(Side to) { knock(by_side(to, OBJSTATE_58, OBJSTATE_59), kind_.knocked, 2); }

void Enemy::pounded()
{
	if (!object_.action() || !shrugs_off(SUPER_JUMP_SLAM_OVERALLS)) {
		vanish(true);
		return;
	}
	play_sfx(SFX_014);
	start_wobble(wario_side());
}

void Enemy::touched(uint8_t) { reset(); }

void Enemy::start_picked_up(Side side)
{
	const uint16_t steps = kind_.heavy ? (side == LEFT ? tables::START_PICKED_UP_LEFT : tables::START_PICKED_UP_NOT_LEFT)
		: (side == LEFT ? tables::START_PICKED_UP_LEFT_2 : tables::START_PICKED_UP_NOT_LEFT_2);
	state() = by_side(side, OBJSTATE_PICKED_UP_LEFT, OBJSTATE_PICKED_UP_RIGHT);
	var3() = steps >> 8;
	var2() = steps & 0xff;
	var1() = 1;
	picked_up(other(side));
}

void Enemy::start_carried(Side side)
{
	state() = by_side(side, OBJSTATE_48, OBJSTATE_49);
	show(kind_.hit);
	set_hit_box();
	flags() |= OBJFLAG_GRABBED;
	carried(side);
}

// It faces the way Wario does
void Enemy::carried(Side side)
{
	if ((wario_.direction() ? RIGHT : LEFT) == side) {
		held(side);
		return;
	}
	turn_round();
	start_carried(other(side));
}

void Enemy::start_fully_thrown(Side side) { fully_thrown(side); }

void Enemy::start_wobble(Side side)
{
	no_actions_for(15);
	enter(by_side(side, OBJSTATE_WOBBLE_LEFT, OBJSTATE_WOBBLE_RIGHT), kind_.hit, 4);
	set_hit_box();
	become_harmless();
	var2() = 2;
	var3() = 0;
}

void Enemy::start_standing_fall()
{
	state() = OBJSTATE_STANDING_FALL;
	var3() = 0;
	show(kind_.standing);
}

void Enemy::start_wobbling_fall()
{
	no_actions_for(31);
	state() = OBJSTATE_42;
	var3() = 0;
	become_harmless();
}

void Enemy::start_knocked_off(Side side)
{
	state() = by_side(side, OBJSTATE_44, OBJSTATE_45);
	show(kind_.hit);
	set_hit_box();
	become_harmless();
	var2() = 2;
	var3() = 0;
}

void Enemy::start_stunned(Side side)
{
	state() = by_side(side, OBJSTATE_STUN_LEFT, OBJSTATE_STUN_RIGHT);
	show(kind_.hit);
	set_hit_box();
	become_harmless();
	stunned(side);
}

void Enemy::stunned(Side side)
{
	if (var2())
		slide(side);
	else
		state() = OBJSTATE_0F;
}

void Enemy::start_lying()
{
	state() = OBJSTATE_3F;
	state_duration() = LYING_FRAMES;
	let_go();
	lying();
}

void Enemy::lying()
{
	if (shaken(OBJSTATE_1C))
		return;
	if (count_down())
		state() = OBJSTATE_10;
	else
		fall_if_no_floor(OBJSTATE_12);
}

void Enemy::start_getting_up()
{
	state() = OBJSTATE_40;
	var3() = 0;
	state_duration() = 7;
	getting_up();
}

void Enemy::getting_up()
{
	if (count_down())
		state() = OBJSTATE_00;
	else
		rise();
}

// -- Tools ------------------------------------------------------------------

void Enemy::enter(uint8_t new_state, Look look, uint8_t frames)
{
	state() = new_state;
	show(look);
	state_duration() = frames;
}

bool Enemy::wario_ahead(uint8_t limit) const
{
	const uint8_t dx = dx_from_wario();
	return facing_right() ? dx >= static_cast<uint8_t>(-limit) : dx < limit;
}

bool Enemy::notices_wario(uint8_t distance_y, uint8_t distance_x, uint8_t new_state, Look look, uint8_t frames)
{
	if (!wario_level(distance_y) || !wario_near(distance_x))
		return false;
	const Side side = dx_from_wario() >= 0x80 ? RIGHT : LEFT;
	if (side == facing())
		enter(new_state, look, frames);
	else
		state() = OBJSTATE_TURN_AROUND_START;
	return true;
}

bool Enemy::shaken() { return shaken(OBJSTATE_WOBBLE_LEFT_START | (random_byte(gb_) & 1)); }

bool Enemy::shaken(uint8_t new_state)
{
	if (camera_.ground_shake_counter() < STRONG_SHAKE)
		return false;
	state() = new_state;
	return true;
}

bool Enemy::on_floor()
{
	look_at(y(), x());
	if (!floor()) {
		state() = OBJSTATE_STANDING_FALL_START;
		return false;
	}
	y() = blocks_state_.pos_y();
	return true;
}

bool Enemy::at_edge_by(uint8_t reach)
{
	const uint8_t in_block = x() & 0x0f;
	const bool over = facing_right() ? static_cast<uint8_t>(in_block + reach) >= 0x10 : in_block < reach;
	return over && !(block_beside(facing_right()) & 0x0f);
}

bool Enemy::at_wall_by(uint8_t reach)
{
	look_at(y() - 4, facing_right() ? x() + reach : x() - reach);
	return solid();
}

bool Enemy::walk_on(uint8_t half_width)
{
	if (at_edge(half_width) || at_wall(half_width))
		return false;
	move_ahead_slowly();
	return true;
}

bool Enemy::turned(uint8_t turns_at)
{
	if (state_duration() == turns_at) {
		state_duration() = state_duration() - 1;
		turn_round();
		return false;
	}
	if (count_down())
		return true;
	fall_if_no_floor(OBJSTATE_STANDING_FALL_START);
	return false;
}

bool Enemy::start_rolling(uint8_t side_state)
{
	if (side_state != OBJSTATE_0B && side_state != OBJSTATE_0C)
		return false;
	state() = side_state == OBJSTATE_0B ? OBJSTATE_3B : OBJSTATE_3C;
	restart_animation();
	var2() = 2;
	return true;
}

bool Enemy::rolled(Side side)
{
	restart_animation(); // (it stays on the first frame)
	if (!var2())
		return true;
	slide(side);
	return false;
}

void Enemy::restart_animation()
{
	frame_duration() = 0;
	object_.frameset_offset() = 0;
}

} // namespace wl3::level
