#include "owl.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioHangGfx, ADDR_WarioHangGfx, BANK_OAM_1fddb4, ADDR_OAM_1fddb4, OAM2};
constexpr Animation GRAB{ADDR_Frameset_1fed53};
constexpr Animation SLOW{ADDR_Frameset_1fed7c, ADDR_Frameset_1fed91};
constexpr Animation SLOW_VERTICAL{ADDR_Frameset_1fedd0};
constexpr Animation FAST{ADDR_Frameset_1feda6, ADDR_Frameset_1fedbb};
constexpr Animation FAST_VERTICAL{ADDR_Frameset_1fede5};
constexpr Animation RELEASE{ADDR_Frameset_1fedfe};

} // namespace

void WithOwl::enter_grabbing()
{
	wario_.state() = WST_GRABBING_OWL;
	stop_moves();
	reset_jump();
	stand_collision_box();
	home::update_level_music(gb_);
	wario_.direction() = interaction_.direction();
	animate(LOOK, GRAB);
}

void WithOwl::update_grabbing()
{
	if (!anim_and_ended(OAM2))
		return;
	if (held(PAD_CTRL_PAD))
		enter_fast();
	else
		fly_ahead();
}

void WithOwl::fly_ahead()
{
	wario_.swimming_direction_input() = facing_right() ? PAD_RIGHT : PAD_LEFT;
	enter_slow();
}

void WithOwl::enter_slow()
{
	wario_.state() = WST_OWL_SLOW;
	sound_.sfx_loop_counter() = 0;
	reset_state_counters();
	animate(flying_vertically() ? SLOW_VERTICAL : SLOW, OAM2);
}

void WithOwl::enter_fast()
{
	wario_.state() = WST_OWL_FAST;
	sound_.sfx_loop_counter() = 0;
	if (held(PAD_UP)) {
		wario_.swimming_direction_input() = PAD_UP;
	} else if (held(PAD_DOWN)) {
		wario_.swimming_direction_input() = PAD_DOWN;
	} else {
		const bool right = held(PAD_RIGHT);
		wario_.direction() = right ? DIRECTION_RIGHT : DIRECTION_LEFT;
		wario_.swimming_direction_input() = right ? PAD_RIGHT : PAD_LEFT;
	}
	reset_state_counters();
	animate(flying_vertically() ? FAST_VERTICAL : FAST, OAM2);
}

bool WithOwl::taken_from_flight(uint8_t state)
{
	if (pressed(PAD_B)) {
		release();
		return true;
	}
	if (room_transition_check())
		return true;
	if (blocks_state_.water_interaction()) {
		release();
		return true;
	}
	return !still_in(state);
}

void WithOwl::update_slow()
{
	if (taken_from_flight(WST_OWL_SLOW))
		return;
	if (held(PAD_CTRL_PAD)) {
		enter_fast();
		return;
	}
	sfx_loop(32, SFX_FLAP);
	anim(OAM2);
	const uint8_t way = heading();
	const bool in_the_way = blocked(way);
	if (!still_in(WST_OWL_SLOW))
		return;
	if (in_the_way)
		turn_back(way);
	else
		move(way, 1);
}

void WithOwl::update_fast()
{
	if (taken_from_flight(WST_OWL_FAST))
		return;
	if (!held(PAD_CTRL_PAD)) {
		enter_slow();
		return;
	}
	sfx_loop(16, SFX_FLAP);
	anim(OAM2);
	const uint8_t way = heading();
	if (!held(way)) {
		enter_fast(); // another way
		return;
	}
	const bool in_the_way = blocked(way);
	if (!still_in(WST_OWL_FAST))
		return;
	if (!in_the_way)
		move(way, 2);
	else if (way == PAD_DOWN)
		update_pos_y();
}

uint8_t WithOwl::heading() const
{
	const uint8_t input = wario_.swimming_direction_input();
	for (uint8_t way : {PAD_RIGHT, PAD_UP, PAD_DOWN}) {
		if (input & way)
			return way;
	}
	return PAD_LEFT;
}

void WithOwl::turn_back(uint8_t heading)
{
	if (heading == PAD_UP || heading == PAD_DOWN) {
		wario_.swimming_direction_input() = heading == PAD_UP ? PAD_DOWN : PAD_UP;
		enter_slow();
	} else {
		wario_.direction() = heading == PAD_RIGHT ? DIRECTION_LEFT : DIRECTION_RIGHT;
		fly_ahead();
	}
}

void WithOwl::release()
{
	wario_.state() = WST_RELEASING_OWL;
	home::release_owl(gb_);
	reset_state_counters();
	animate(RELEASE, OAM2);
}

void WithOwl::update_releasing()
{
	if (!anim_and_ended(OAM2))
		return;
	wario_.state() = WST_FALLING_FROM_OWL;
	reset_state_counters();
	start_falling(JUMP_VEL_NORMAL);
}

void WithOwl::update_falling()
{
	if (transition_or_water())
		return;
	home::apply_jump_velocity(gb_);
	steer();
	cap_walk(0x08, 0x04);
	if (!airborne_collision())
		return;
	update_pos_y();
	recover();
}

} // namespace wl3::level::wario
