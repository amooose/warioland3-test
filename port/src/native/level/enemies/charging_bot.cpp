#include "charging_bot.hpp"

namespace wl3::level {

namespace {

constexpr uint8_t HALF_WIDTH = 5;
constexpr uint8_t WEAPON_RIGHT = 9, WEAPON_LEFT = static_cast<uint8_t>(-10); // how far it reaches

} // namespace

void ChargingBot::set_charge_box()
{
	if (facing_right())
		set_sides(-6, 9);
	else
		set_sides(-10, 5);
}

void ChargingBot::walk()
{
	if (shaken())
		return;
	if (!ignores_wario() && notices_wario(24, 64, AIMING, weapon_.aim, weapon_.aim_frames))
		return;
	if (on_floor() && !walk_on(HALF_WIDTH))
		state() = OBJSTATE_TURN_AROUND_START;
}

void ChargingBot::own_state(uint8_t which)
{
	switch (which) {
	case AIMING: aim(); return;
	case CHARGING: charge(); return;
	case TURNING_BACK: turn_back(); return;
	case STOPPED:
		if (!shaken() && count_down())
			state() = OBJSTATE_TURN_AROUND_START;
		return;
	case OBJSTATE_3B: roll(RIGHT); return;
	case OBJSTATE_3C: roll(LEFT); return;
	}
	reset();
}

void ChargingBot::aim()
{
	if (shaken() || !count_down())
		return;
	state() = CHARGING;
	set_charge_box();
	show(weapon_.charge);
	var1() = 2;
	set_interaction(weapon_.interaction);
	draw_weapon();
}

void ChargingBot::charge()
{
	if (shaken() || !on_floor())
		return;
	if (at_edge(HALF_WIDTH) || at_wall(HALF_WIDTH))
		end_charge();
	else
		move_ahead();
}

void ChargingBot::end_charge()
{
	if (var1()) {
		enter(TURNING_BACK, weapon_.turn, 36);
		var1() = var1() - 1;
	} else {
		enter(STOPPED, weapon_.stop, weapon_.stop_frames);
	}
}

void ChargingBot::turn_back()
{
	if (shaken())
		return;
	if (state_duration() == 15) {
		state_duration() = 14;
		turn_round();
		set_charge_box();
	} else if (!count_down()) {
		fall_if_no_floor(OBJSTATE_STANDING_FALL_START);
	} else {
		state() = CHARGING;
		show(weapon_.charge);
	}
}

// Touched where it isn't sharp
void ChargingBot::touched(uint8_t side_state)
{
	if (!start_rolling(side_state))
		reset();
}

void ChargingBot::roll(Side side)
{
	if (!rolled(side))
		return;
	set_frameset(side == RIGHT ? weapon_.stop.left : weapon_.stop.right);
	state_duration() = weapon_.stop_frames;
	state() = STOPPED;
}

// -- Falling, it puts the weapon away first ---------------------------------

void ChargingBot::start_standing_fall()
{
	state() = OBJSTATE_STANDING_FALL;
	var3() = 0;
	Byte front = facing_right() ? mem_.cur_obj_coll_box_right() : mem_.cur_obj_coll_box_left();
	if (front == (facing_right() ? WEAPON_RIGHT : WEAPON_LEFT)) {
		front = facing_right() ? 5 : static_cast<uint8_t>(-6);
		show(weapon_.put_away);
		state_duration() = 14;
	} else {
		show(kind_.standing);
		state_duration() = 0;
	}
}

void ChargingBot::standing_fall()
{
	if (!state_duration())
		fall_standing();
	else if (count_down())
		show(kind_.standing);
}

} // namespace wl3::level
