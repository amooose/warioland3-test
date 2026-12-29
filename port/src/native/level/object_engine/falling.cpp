#include "shared_states.hpp"
#include "../../data/level/object_engine/falling.hpp"

namespace wl3::level {

namespace {

constexpr uint8_t OFF_SCREEN_MARGIN = 40;
constexpr uint8_t SLOPE_SIDE_MASK = 0x0f; // of wObjSlopeInteraction: LEFT_SLOPE, RIGHT_SLOPE

} // namespace

// -- Helpers ----------------------------------------------------------------

uint16_t SharedStates::edge(Side side, uint16_t from_x) const
{
	return static_cast<uint16_t>(side == LEFT ? from_x - static_cast<uint8_t>(-object_.coll_box_left())
		: from_x + object_.coll_box_right());
}

void SharedStates::move_by_var2(Side side)
{
	if (side == LEFT)
		move_left_by_var2();
	else
		move_right_by_var2();
}

// Well off the side of the screen, a thrown object hits nothing any more
void SharedStates::let_go_off_screen(Side side)
{
	const uint8_t place = static_cast<uint8_t>(screen_x() + OFF_SCREEN_MARGIN);
	if (side == LEFT ? place >= 0xf0 : place < 0x10)
		let_go();
}

uint8_t SharedStates::next_y_speed(Speeds speeds)
{
	const uint16_t page = speeds.light & 0xff00;
	const uint8_t at = static_cast<uint8_t>(var3() + (is_heavy() ? speeds.heavy : speeds.light));
	uint8_t speed = table_byte(static_cast<uint16_t>(page | at));
	if (speed == TABLE_END)
		speed = table_byte(static_cast<uint16_t>(page | static_cast<uint8_t>(at - 1)));
	else
		var3() = var3() + 1;
	return speed;
}

// -- Falling ----------------------------------------------------------------

void SharedStates::fall_and_land(uint8_t land_state)
{
	look_at(y(), x());
	object_.slope_interaction() = 0;
	if (!landing_floor()) {
		if (wario_.is_in_water_or_sand())
			state() = OBJSTATE_VANISH_TOUCH;
		return;
	}
	y() = blocks_state_.pos_y();
	const uint8_t slope = object_.slope_interaction();
	if (!slope) {
		state() = land_state;
		return;
	}
	var2() = 2;
	stun((slope & SLOPE_SIDE_MASK) == RIGHT_SLOPE ? LEFT : RIGHT);
}

// Down the slope, the faster it fell the longer
void SharedStates::stun(Side side)
{
	const uint8_t speed = object_.fall_speed();
	if (speed < 2)
		state() = by_side(side, OBJSTATE_STUN_LEFT_START, OBJSTATE_STUN_RIGHT_START);
	else if (speed < 3)
		state() = by_side(side, OBJSTATE_20, OBJSTATE_21);
	else if (speed < 4)
		state() = by_side(side, OBJSTATE_22, OBJSTATE_23);
	else
		state() = by_side(side, OBJSTATE_24, OBJSTATE_25);
}

void SharedStates::fall()
{
	const uint8_t speed = next_y_speed({rom::FALLING_Y_VEL_LIGHT, rom::FALLING_Y_VEL_HEAVY});
	object_.fall_speed() = speed;
	y() = static_cast<uint16_t>(y() + speed);
	fall_and_land(OBJSTATE_LAND);
}

void SharedStates::fall_standing()
{
	if (frame_duration() >= 3) // its animation goes 4 times as fast
		frame_duration() = frame_duration() - 3;
	const uint8_t speed = next_y_speed({rom::STANDING_FALL_Y_VEL_LIGHT, rom::STANDING_FALL_Y_VEL_HEAVY});
	object_.fall_speed() = speed;
	move_y(speed);
	fall_and_land(OBJSTATE_TURN_AROUND_START);
}

void SharedStates::fall_wobbling()
{
	const uint8_t speed = next_y_speed({tables::FALL_WOBBLING, tables::FALL_WOBBLING_2});
	object_.fall_speed() = speed;
	move_y(speed);
	fall_and_land(OBJSTATE_0F);
}

void SharedStates::rise()
{
	const uint8_t speed = next_y_speed({tables::RISE, tables::RISE_2});
	object_.fall_speed() = speed;
	y() = static_cast<uint16_t>(y() + speed - 0x100);
}

void SharedStates::start_hop()
{
	state() = OBJSTATE_1B;
	var3() = 0;
	state_duration() = 7;
}

void SharedStates::hop()
{
	state_duration() = state_duration() - 1;
	if (state_duration())
		rise();
	else
		state() = OBJSTATE_STANDING_FALL_START;
}

void SharedStates::start_wobbling()
{
	state() = random_byte(gb_) & 1 ? OBJSTATE_WOBBLE_LEFT : OBJSTATE_WOBBLE_RIGHT;
	var3() = 0;
	var2() = 1;
	state_duration() = 4;
}

void SharedStates::fall_if_no_floor(uint8_t falling_state)
{
	look_at(y(), x());
	if (!floor())
		state() = falling_state;
}

void SharedStates::fly_in_arc(Side side, bool attacked)
{
	uint8_t distance = var2();
	if (attacked && bosses_.effective_power_up() >= GARLIC)
		distance = static_cast<uint8_t>(distance * 4);
	x() = static_cast<uint16_t>(side == LEFT ? x() - distance : x() + distance);
	const uint8_t speed = next_y_speed({tables::FLY_IN_ARC, tables::FLY_IN_ARC_2});
	object_.fall_speed() = speed;
	move_y(speed);
	no_actions();
}

// -- Tumbling ---------------------------------------------------------------

void SharedStates::start_tumbling(Side side)
{
	state() = by_side(side, OBJSTATE_56, OBJSTATE_57);
	var3() = 0;
	tumble(side);
}

void SharedStates::tumble(Side side)
{
	move_by_var2(side);
	let_go_off_screen(side);
	const uint8_t speed = next_y_speed({rom::FALLING_Y_VEL_LIGHT, rom::FALLING_Y_VEL_HEAVY});
	object_.fall_speed() = speed;
	y() = static_cast<uint16_t>(y() + speed);

	look_at(y(), x());
	object_.slope_interaction() = 0;
	wario_.touched_floor() = 0;
	if (landing_floor()) {
		land_tumbling(side);
		return;
	}
	if (wario_.is_in_water_or_sand()) {
		state() = OBJSTATE_VANISH_TOUCH;
		return;
	}
	look_at(y() - 4, edge(side));
	if (wall())
		state() = by_side(other(side), OBJSTATE_14, OBJSTATE_15);
}

// A slope down its way keeps it going; flat ground slows it down
void SharedStates::land_tumbling(Side side)
{
	y() = blocks_state_.pos_y();
	const uint8_t uphill = side == LEFT ? LEFT_SLOPE : RIGHT_SLOPE;
	const uint8_t downhill = side == LEFT ? RIGHT_SLOPE : LEFT_SLOPE;
	const uint8_t slope = object_.slope_interaction() & SLOPE_SIDE_MASK;
	if (slope == uphill)
		var2() = 1;
	else if (slope != downhill && var2())
		var2() = var2() - 1;
	stun(side);
}

// -- Bumped -----------------------------------------------------------------

void SharedStates::bumped(Side side)
{
	if (var2()) {
		slide(side);
		return;
	}
	state_duration() = state_duration() - 1;
	if (!state_duration())
		state() = OBJSTATE_TURN_AROUND_START;
}

void SharedStates::slide(Side side)
{
	look_at(y() - 4, edge(side));
	if (wall()) {
		play_sfx(SFX_01A);
		state() = by_side(other(side), OBJSTATE_STUN_LEFT_START, OBJSTATE_STUN_RIGHT_START);
		slow_down();
		return;
	}
	move_by_var2(side);
	let_go_off_screen(side);

	look_at(y(), x());
	object_.slope_interaction() = 0;
	const bool on_slope = floor() == ON_SLOPE;
	y() = blocks_state_.pos_y();
	if (on_slope) {
		let_go();
		const bool faces_right = object_.slope_interaction() & RIGHT_SLOPE;
		if (faces_right != (side == LEFT)) // it slides back down
			state() = by_side(other(side), OBJSTATE_STUN_LEFT_START, OBJSTATE_STUN_RIGHT_START);
		else if (state() != by_side(side, OBJSTATE_STUN_LEFT, OBJSTATE_STUN_RIGHT))
			state() = by_side(side, OBJSTATE_14, OBJSTATE_15);
		return;
	}
	blocks_state_.pos_x() = edge(side);
	if (!ground_ahead()) {
		blocks_state_.pos_x() = edge(other(side));
		if (!ground_ahead())
			state() = by_side(side, OBJSTATE_14, OBJSTATE_15); // off the edge
	}
	slow_down();
}

void SharedStates::slow_down()
{
	if (game_.global_counter() % (is_heavy() ? 4 : 8) == 0)
		var2() = var2() - 1;
}

// -- Vanishing --------------------------------------------------------------

void SharedStates::become_stars(uint16_t update)
{
	object_.current().update_function() = update;
	object_.id() = (rom::STARS_FUNC.bank - OBJECT_FUNCTIONS_1_BANK) << 4;
	object_.current().oam_ptr() = sprites::BECOME_STARS;
	object_.current().frameset_ptr() = frames::BECOME_STARS;
	frame_duration() = 0;
	object_.frameset_offset() = 0;
	state_duration() = 33;
	flags() = (flags() & ~OBJFLAG_GRABBED) | OBJFLAG_NO_COLLISION;
	no_actions();
	y() = static_cast<uint16_t>(y() - 8);
}

void SharedStates::vanish(bool sfx)
{
	if (sfx)
		play_sfx(SFX_VANISH);
	substate() &= OBJSUBFLAGS_MASK;
	become_stars(rom::STARS_FUNC.addr);
}

void SharedStates::vanish_for_good()
{
	play_sfx(SFX_VANISH);
	become_stars(code::VANISH_FOR_GOOD);
}

void SharedStates::knocked(Side side, bool attacked)
{
	fly_in_arc(side, attacked);
}

static const ObjectUpdates UPDATES{
	{OBJECT_UPDATE(Func_3317), [](GB *gb) { SharedStates(gb).knocked(SharedStates::LEFT, true); }},
	{OBJECT_UPDATE(Func_3326), [](GB *gb) { SharedStates(gb).knocked(SharedStates::RIGHT, true); }},
	{OBJECT_UPDATE(Func_33f8), [](GB *gb) { SharedStates(gb).knocked(SharedStates::LEFT, false); }},
	{OBJECT_UPDATE(Func_3407), [](GB *gb) { SharedStates(gb).knocked(SharedStates::RIGHT, false); }},
};

} // namespace wl3::level
