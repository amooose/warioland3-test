#include "thrower.hpp"

namespace wl3::level {

void Thrower::reset()
{
	Enemy::reset();
	set_sides(static_cast<int8_t>(-throwing_.half_width - 1), static_cast<int8_t>(throwing_.half_width));
	mem_.cur_obj_coll_box_bottom() = static_cast<uint8_t>(-1);
}

void Thrower::walk()
{
	if (shaken() || notices_wario(32, 64, THROWING, throwing_.aim, throwing_.aim_frames))
		return;
	if (on_floor() && !walk_on(throwing_.half_width))
		state() = OBJSTATE_TURN_AROUND_START;
}

void Thrower::start_turning() { enter(OBJSTATE_TURN_AROUND, kind_.turning, kind_.turn_frames); }

void Thrower::own_state(uint8_t which)
{
	switch (which) {
	case THROWING: throw_one(); return;
	case TURNING_TO_RUN:
		if (turned(kind_.turns_at))
			start_running();
		return;
	case RUNNING:
		if (Enemy::shaken(OBJSTATE_1C) || !on_floor())
			return;
		if (at_edge(throwing_.half_width) || at_wall(throwing_.half_width))
			enter(TURNING_BACK, throwing_.turn, throwing_.turn_frames);
		else
			move_ahead();
		return;
	case TURNING_BACK:
		if (turned(kind_.turns_at))
			enter(PAUSING, throwing_.pause, throwing_.pause_frames);
		return;
	case PAUSING:
		if (Enemy::shaken(OBJSTATE_1C))
			return;
		if (count_down())
			state() = OBJSTATE_LAND;
		else
			fall_if_no_floor(OBJSTATE_STANDING_FALL_START);
		return;
	}
	reset();
}

void Thrower::throw_one()
{
	if (Enemy::shaken(throwing_.shaken_state))
		return;
	if (state_duration() == throwing_.throws_at) {
		state_duration() = state_duration() - 1;
		if (flags() & OBJFLAG_ON_SCREEN)
			play_sfx(SFX_067);
		let_go();
		return;
	}
	if (count_down())
		enter(TURNING_TO_RUN, throwing_.turn, throwing_.turn_frames);
	else
		fall_if_no_floor(OBJSTATE_STANDING_FALL_START);
}

void Thrower::let_go() { create_object_at_offset(facing_right() ? throwing_.throw_right : throwing_.throw_left); }

void Thrower::start_running()
{
	state() = RUNNING;
	show(throwing_.run);
}

void Thrower::start_bumped(Side from)
{
	if (holds_one(frame()))
		create_object_at_offset(from == LEFT ? throwing_.bumped_left : throwing_.bumped_right);
	enter(by_side(from, OBJSTATE_BUMP_LEFT, OBJSTATE_BUMP_RIGHT), kind_.bumped, 12);
	var2() = 2;
}

// Then it runs off, away from Wario
void Thrower::bumped_by(Side from)
{
	if (var2()) {
		Enemy::bumped_by(from);
		return;
	}
	if (!count_down())
		return;
	if (facing() != from)
		start_running();
	else
		enter(TURNING_TO_RUN, throwing_.turn, throwing_.turn_frames);
}

} // namespace wl3::level
