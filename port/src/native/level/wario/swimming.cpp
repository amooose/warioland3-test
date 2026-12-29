#include "swimming.hpp"

#include "in_air.hpp"
#include "../../data/level/wario/swimming.hpp"

namespace wl3::level::wario {

namespace {

constexpr Animation SURFACE{ADDR_Frameset_15554, ADDR_Frameset_1555b};
constexpr Animation SINKING{ADDR_Frameset_155a0, ADDR_Frameset_155a3};
constexpr Animation TRYING_TO_SUBMERGE{ADDR_Frameset_155b0, ADDR_Frameset_155b7};
constexpr Animation FLOATING{ADDR_Frameset_15569, ADDR_Frameset_15573};
constexpr Animation KNOCKED_BACK{ADDR_Frameset_15573, ADDR_Frameset_15569};
constexpr Animation STUNG{ADDR_Frameset_15f70, ADDR_Frameset_15f7f};
constexpr Animation PADDLING{ADDR_Frameset_15576, ADDR_Frameset_1558b};
constexpr Animation THRUSTING{ADDR_Frameset_155be, ADDR_Frameset_155c5};
constexpr Animation THRUSTING_WITH_GLOVES{ADDR_Frameset_15562, ADDR_Frameset_1556c};

constexpr uint8_t THRUST_FRAMES = 40;
constexpr uint8_t STING_FRAMES = 0x78;
constexpr uint8_t LINGER_FRAMES = 15;

// The first way of a current (the d-pad's four, in the low bits), as the
// d-pad has it, or 0
uint8_t way_of(uint8_t current)
{
	for (uint8_t bit = CURRENT_RIGHT; bit <= CURRENT_DOWN; bit <<= 1)
		if (current & bit)
			return static_cast<uint8_t>(bit << 4);
	return 0;
}

uint8_t opposite(uint8_t way)
{
	return static_cast<uint8_t>(way & (PAD_RIGHT | PAD_UP) ? way << 1 : way >> 1);
}

} // namespace

// -- Diving in --------------------------------------------------------------

void Swimming::fall_in()
{
	wario_.grab_state() = 0;
	particle_on_surface(PARTICLE_SPLASH);
	play_sfx(SFX_SPLASH);
	dive_in();
}

void Swimming::dive_in()
{
	set_collision_top(STANDING_TOP);
	set_oam(SWIMMING_LOOK.oam_bank, SWIMMING_LOOK.oam);
	animate(SINKING);
	enter_diving();
}

void Swimming::sink()
{
	animate(FLOATING);
	enter_diving();
}

void Swimming::enter_diving()
{
	wario_.state() = WST_DIVING;
	wario_.collision_box_bottom() = static_cast<uint8_t>(-1);
	wario_.collision_box_left() = static_cast<uint8_t>(-9);
	wario_.collision_box_right() = 9;
	zero(wario_.is_smash_attacking(), wario_.attack_counter(), wario_.is_rolling(), wario_.swim_vel_index(),
		wario_.is_crouching(), wario_.unused_c0e0());
	reset_jump();
	reset_state_counters();
	set_pal(rom::WARIO_DEFAULT_PAL.addr);
	load_gfx(SWIMMING_LOOK.gfx_bank, SWIMMING_LOOK.gfx);
}

void Swimming::update_diving()
{
	const bool at_bottom = centre_collision();
	if (!still_in(WST_DIVING))
		return;
	if (!at_bottom) {
		steer_dive();
		const uint8_t frame = inc_counter();
		if (frame >= 14) {
			enter_submerged();
			return;
		}
		move_y(frame < 10 ? 2 : 1);
		if (!centre_collision())
			return;
	}
	update_pos_y();
	enter_submerged();
}

void Swimming::steer_dive()
{
	if (!has(SWIMMING_FLIPPERS) || !held(PAD_RIGHT | PAD_LEFT))
		return;
	face(held(PAD_RIGHT));
	if (!front_collision())
		move_by_dir(1);
}

// -- On the surface ---------------------------------------------------------

void Swimming::surface()
{
	sound_.sfx_loop_counter() = 0;
	wario_.water_surface_floating_counter() = 0;
	load_gfx(SWIMMING_LOOK.gfx_bank, SWIMMING_LOOK.gfx);
	set_oam(SWIMMING_LOOK.oam_bank, SWIMMING_LOOK.oam);
	enter_on_surface();
}

void Swimming::enter_on_surface()
{
	wario_.state() = WST_WATER_SURFACE_IDLING;
	stand_collision_box();
	reset_state_counters();
	zero(wario_.swim_vel_index(), wario_.unused_c0e0(), wario_.swimming_direction_input());
	if (!blocks_state_.water_interaction())
		blocks_state_.water_interaction() = SUBMERSIBLE_WATER;
	animate(SURFACE);
}

void Swimming::update_on_surface()
{
	wario_.swim_direction() = 0;
	look_at_ankles();
	if (!still_in(WST_WATER_SURFACE_IDLING))
		return;
	if (room_transition()) {
		home::trigger_room_transition(gb_);
		return;
	}
	sfx_loop(28, SFX_WATER_SURFACE);
	anim(OAM1);
	bob();
	handle_surface_input();
	if (!still_in(WST_WATER_SURFACE_IDLING))
		return;
	if (held(PAD_RIGHT | PAD_LEFT))
		enter_moving_on_surface();
	else
		drift_with_currents();
}

// Down for six pixels and up again, a pixel every four frames
void Swimming::bob()
{
	if (game_.global_counter() & 3)
		return;
	const uint8_t step = static_cast<uint8_t>(wario_.water_surface_floating_counter() + 1);
	wario_.water_surface_floating_counter() = step >= 12 ? 0 : step;
	home::move_wario_y(gb_, step < 7 ? 1 : -1, false); // the camera stays
}

void Swimming::handle_surface_input()
{
	if (pressed(PAD_A)) {
		InAir(gb_).jump_out_of_water();
		return;
	}
	if (pressed(PAD_B) && has(SWIMMING_FLIPPERS)) {
		if (held(PAD_UP))
			return;
		if (too_shallow()) {
			enter_trying_to_submerge();
			return;
		}
		move_y(3);
		thrust(input_.down() & PAD_CTRL_PAD);
		return;
	}
	if (!held(PAD_DOWN))
		return;
	if (!has(SWIMMING_FLIPPERS) || too_shallow())
		enter_trying_to_submerge();
	else
		enter_submerged();
}

bool Swimming::too_shallow()
{
	look_at_feet();
	return blocks_state_.water_interaction() == NON_SUBMERSIBLE_WATER;
}

void Swimming::enter_moving_on_surface()
{
	wario_.state() = WST_WATER_SURFACE_MOVING;
	stand_collision_box();
	reset_state_counters();
	wario_.swim_vel_index() = 0;
	animate(SURFACE);
}

void Swimming::update_moving_on_surface()
{
	wario_.swim_direction() = 0;
	if (room_transition_check())
		return;
	sfx_loop(28, SFX_WATER_SURFACE);
	anim(OAM1);
	bob();
	drift_with_currents();
	move_on_surface();
	handle_surface_input();
}

void Swimming::move_on_surface()
{
	if (!held(PAD_RIGHT | PAD_LEFT)) {
		enter_on_surface();
		return;
	}
	const bool right = held(PAD_RIGHT);
	if (facing_right() != right) {
		face(right);
		animate(SURFACE);
		return;
	}
	if (front_collision() || carried(CURRENT_RIGHT | CURRENT_LEFT))
		return;
	walk_with_velocity(right);
	cap_walk(0x04, 0x00);
}

void Swimming::enter_trying_to_submerge()
{
	wario_.state() = WST_TRYING_SUBMERGE;
	reset_state_counters();
	animate(TRYING_TO_SUBMERGE);
}

void Swimming::update_trying_to_submerge()
{
	if (held(PAD_DOWN))
		anim(OAM1);
	else
		enter_on_surface();
}

// -- Under water ------------------------------------------------------------

void Swimming::enter_submerged()
{
	wario_.state() = WST_SUBMERGED;
	reset_state_counters();
	zero(wario_.swim_vel_index(), wario_.unused_c0e0(), wario_.swimming_direction_input());
	const bool can_swim = has(SWIMMING_FLIPPERS) && blocks_state_.water_interaction() != NON_SUBMERSIBLE_WATER;
	if (can_swim)
		crouch_collision_box();
	animate(SWIMMING_LOOK, can_swim ? PADDLING : SINKING);
}

void Swimming::update_submerged()
{
	wario_.swim_direction() = 0;
	if (room_transition_check() || !still_in(WST_SUBMERGED))
		return;
	drift_with_currents();
	handle_submerged_input();
}

void Swimming::handle_submerged_input()
{
	if (blocks_state_.water_interaction() != NON_SUBMERSIBLE_WATER && has(SWIMMING_FLIPPERS)) {
		if (pressed(PAD_B)) {
			thrust(input_.down() & PAD_CTRL_PAD);
			return;
		}
		if (pressed(PAD_A)) {
			thrust(PAD_UP);
			return;
		}
		if (held(PAD_CTRL_PAD)) {
			swim_slowly();
			return;
		}
		if (!wario_.state_cycles()) {
			reset_anim();
			change_animation(FLOATING);
		}
	}
	anim(OAM1);
	wario_.state_cycles() = 1; // floating
	float_up();
}

void Swimming::float_up()
{
	if (up_collision()) {
		wario_.swim_direction() = PAD_UP;
		return;
	}
	if (out_of_water()) {
		surface();
		return;
	}
	if (!(game_.global_counter() & 1) && !carried(CURRENT_UP | CURRENT_DOWN))
		move_y(-1);
}

bool Swimming::out_of_water()
{
	look_at_middle();
	return !blocks_state_.water_interaction();
}

// By the d-pad, up or down one frame and sideways the next
void Swimming::swim_slowly()
{
	sfx_loop(37, SFX_00E);
	if (wario_.state_cycles()) {
		wario_.state_cycles() = 0;
		reset_anim();
		change_animation(PADDLING);
	}
	anim(OAM1);
	if (game_.global_counter() & 1) {
		if (held(PAD_RIGHT | PAD_LEFT))
			swim_sideways(held(PAD_RIGHT));
	} else if (held(PAD_UP)) {
		swim_up();
	} else if (held(PAD_DOWN)) {
		swim_down();
	}
}

void Swimming::swim_sideways(bool right)
{
	if (centre_collision())
		update_pos_y();
	if (still_in(WST_WATER_STUNG))
		return;
	if (facing_right() != right) {
		face(right);
		animate(PADDLING);
		return;
	}
	if (front_collision())
		wario_.swim_direction() = right ? PAD_RIGHT : PAD_LEFT;
	else if (!carried(CURRENT_RIGHT | CURRENT_LEFT))
		move_by_dir(1);
}

void Swimming::swim_up()
{
	if (up_collision())
		return;
	if (out_of_water())
		surface();
	else if (!carried(CURRENT_UP | CURRENT_DOWN))
		move_y(-1);
}

void Swimming::swim_down()
{
	if (centre_collision()) {
		update_pos_y();
		wario_.swim_direction() = PAD_DOWN;
	} else if (!carried(CURRENT_UP | CURRENT_DOWN)) {
		move_y(1);
	}
}

// -- Thrusting --------------------------------------------------------------

// The ways of the d-pad, or the way he faces
void Swimming::thrust(uint8_t ways)
{
	wario_.state() = WST_UNDERWATER_THRUSTING;
	crouch_collision_box();
	zero(sound_.sfx_loop_counter(), wario_.swim_vel_index(), wario_.state_cycles());
	if (!ways)
		ways = wario_.direction() == DIRECTION_RIGHT ? PAD_RIGHT : PAD_LEFT;
	wario_.swimming_direction_input() = ways;
	face(ways & PAD_LEFT ? false : ways & PAD_RIGHT ? true : facing_right());
	animate(has(PRINCE_FROGS_GLOVES) ? THRUSTING_WITH_GLOVES : THRUSTING);
}

void Swimming::update_thrusting()
{
	wario_.swim_direction() = 0;
	if (room_transition_check() || !still_in(WST_UNDERWATER_THRUSTING))
		return;
	sfx_loop(15, SFX_00F);
	anim(OAM1);
	handle_thrust();
	if (still_in(WST_UNDERWATER_THRUSTING))
		drift_with_currents();
}

void Swimming::handle_thrust()
{
	const uint8_t frame = static_cast<uint8_t>(wario_.swim_vel_index() + 1);
	wario_.swim_vel_index() = frame;
	if (frame >= THRUST_FRAMES || !held(PAD_A | PAD_B)) {
		enter_submerged();
		return;
	}
	const uint8_t ways = wario_.swimming_direction_input();
	if (ways & (PAD_RIGHT | PAD_LEFT))
		thrust_sideways(ways & PAD_RIGHT);
	else if (ways & PAD_UP)
		thrust_up();
	else if (ways & PAD_DOWN)
		thrust_down();
}

void Swimming::thrust_sideways(bool right)
{
	if (centre_collision())
		update_pos_y();
	if (still_in(WST_WATER_STUNG))
		return;
	if (side_collision(right)) {
		flip_dir();
		enter_knock_back();
		return;
	}
	const uint8_t speed = thrust_speed(PAD_UP | PAD_DOWN, rom::SWIM_DIAGONAL_VEL_TABLE);
	move_x(right ? speed : -speed);
	const uint8_t ways = wario_.swimming_direction_input();
	if (ways & PAD_UP)
		thrust_up();
	else if (ways & PAD_DOWN)
		thrust_down();
	else
		drift_vertically();
}

void Swimming::thrust_up()
{
	if (up_collision()) {
		set_blocked(PAD_UP);
		sink();
	} else if (out_of_water()) {
		surface();
	} else {
		move_y(-thrust_speed(PAD_RIGHT | PAD_LEFT, tables::THRUST_UP));
	}
}

void Swimming::thrust_down()
{
	if (centre_collision()) {
		update_pos_y();
		set_blocked(PAD_DOWN);
	} else {
		move_y(thrust_speed(PAD_RIGHT | PAD_LEFT, tables::THRUST_UP));
	}
}

// Thrusting sideways, he goes a pixel up or down by the d-pad
void Swimming::drift_vertically()
{
	if (held(PAD_DOWN)) {
		if (centre_collision()) {
			update_pos_y();
			set_blocked(PAD_DOWN);
		} else {
			move_y(1);
		}
	} else if (held(PAD_UP)) {
		if (up_collision())
			set_blocked(PAD_UP);
		else if (out_of_water())
			surface();
		else
			move_y(-1);
	}
}

// Now, one way of the thrust: slower if it also goes one of `other_ways`
uint8_t Swimming::thrust_speed(uint8_t other_ways, uint16_t diagonal) const
{
	const uint16_t speeds = wario_.swimming_direction_input() & other_ways ? diagonal : rom::SWIM_STRAIGHT_VEL_TABLE.addr;
	return mem_[static_cast<uint16_t>(speeds + wario_.swim_vel_index())];
}

void Swimming::rise(uint16_t index) { move_y(-mem_[static_cast<uint16_t>(rom::SWIM_STRAIGHT_VEL_TABLE.addr + index)]); }

// -- Hurt -------------------------------------------------------------------

// Off a wall he thrust into, facing away from it
void Swimming::enter_knock_back()
{
	play_sfx(SFX_BUMP);
	wario_.state() = WST_SWIM_KNOCK_BACK;
	reset_state_counters();
	zero(wario_.swim_vel_index(), wario_.swimming_direction_input(), wario_.unused_c0e0());
	load_gfx(SWIMMING_LOOK.gfx_bank, SWIMMING_LOOK.gfx);
	animate(KNOCKED_BACK);
}

void Swimming::update_knock_back()
{
	if (!front_collision()) {
		const uint8_t frame = inc_counter();
		if (frame < 8) {
			move_by_dir(frame < 4 ? 2 : 1);
			return;
		}
	}
	flip_dir();
	enter_submerged();
}

void Swimming::enter_stung()
{
	play_sfx(SFX_STING);
	wario_.invincible_counter() = 1;
	wario_.state() = WST_WATER_STUNG;
	zero(wario_.swim_vel_index(), wario_.jump_vel_table());
	reset_state_counters();
	wario_.is_intangible() = TRUE;
	crouch_collision_box();
	animate(AIRBORNE_LOOK, STUNG);
}

void Swimming::update_stung()
{
	anim(OAM1);
	const bool over = inc_counter() >= STING_FRAMES;
	if (up_collision()) {
		if (over) {
			wario_.swim_direction() = PAD_UP;
			recover_from_sting(&Swimming::enter_submerged);
		}
		return;
	}
	if (out_of_water()) {
		if (over)
			recover_from_sting(&Swimming::surface);
		return;
	}
	if (over) {
		recover_from_sting(&Swimming::enter_submerged);
		return;
	}
	if (game_.global_counter() & 1)
		return;
	move_y(-1);
	if (blocks_state_.water_current()) {
		blocks_state_.water_current() = 0;
		recover_from_sting(&Swimming::enter_submerged);
	}
}

void Swimming::recover_from_sting(void (Swimming::*next)())
{
	wario_.is_intangible() = FALSE;
	wario_.invincible_counter() = 0x10;
	(this->*next)();
}

// -- Water currents ---------------------------------------------------------

// Whether a current that goes one of `ways` has him, or had him just now
bool Swimming::carried(uint8_t ways) const
{
	return (blocks_state_.cur_water_current() | blocks_state_.last_water_current()) & ways;
}

void Swimming::drift_with_currents()
{
	drift_with_last_current();
	const uint8_t way = way_of(blocks_state_.water_current());
	if (!way) {
		if (blocks_state_.cur_water_current())
			linger();
		blocks_state_.cur_water_current() = 0;
		return;
	}
	const uint8_t current = static_cast<uint8_t>(way >> 4);
	if (blocks_state_.cur_water_current() & 0x0f & ~current)
		linger();
	blocks_state_.cur_water_current() = blocks_state_.water_current();
	blocks_state_.water_current() = static_cast<uint8_t>(blocks_state_.water_current() & ~current);
	push(way, 2);
}

// A current he has left carries him on for a while, its frames in the high
// nibble
void Swimming::linger()
{
	if (!blocks_state_.last_water_current())
		blocks_state_.last_water_current() = static_cast<uint8_t>(blocks_state_.cur_water_current() + (LINGER_FRAMES << 4));
}

void Swimming::drift_with_last_current()
{
	const uint8_t way = way_of(blocks_state_.last_water_current());
	if (!way)
		return;
	if (push(way, 1)) {
		const uint8_t left = static_cast<uint8_t>(blocks_state_.last_water_current() - (1 << 4));
		blocks_state_.last_water_current() = left;
		if (left & 0xf0)
			return;
	}
	blocks_state_.last_water_current() = 0;
}

// A current pushes him along, unless he swims that way already or, with
// the prince frog's gloves, against it. False if something's in the way.
bool Swimming::push(uint8_t way, int distance)
{
	if (wario_.swim_direction() & way || blocked(way))
		return false;
	const uint8_t ways = wario_.swimming_direction_input();
	const bool holds_against_it = ways & opposite(way) && has(PRINCE_FROGS_GLOVES);
	if (!(ways & way) && !holds_against_it)
		move(way, distance);
	return true;
}

} // namespace wl3::level::wario
