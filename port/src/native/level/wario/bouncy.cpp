#include "bouncy.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioBouncyGfx, ADDR_WarioBouncyGfx, BANK_OAM_1fc95e, ADDR_OAM_1fc95e, OAM2};
constexpr Animation SPRING{ADDR_Frameset_1fcc6c};
constexpr Animation ON_FLOOR{ADDR_Frameset_1fcc5f};
constexpr Animation ON_CEILING{ADDR_Frameset_1fcc75};
constexpr Animation UPSIDE_DOWN{ADDR_Frameset_1fcc82};
constexpr Animation LAND_UPSIDE_DOWN{ADDR_Frameset_1fcc85};
constexpr Animation TURN_UPRIGHT{ADDR_Frameset_1fccbf, ADDR_Frameset_1fccb2};

} // namespace

void Bouncy::enter_start()
{
	wario_.state() = WST_BOUNCY_START;
	start_falling(JUMP_VEL_NORMAL);
	collision_box(-1, -29, -9, 9);
	stop_everything();
	wario_.invisible_frame() = 0;
	wario_.walk_vel_index() = 0;
	home::update_level_music(gb_);
	set_pal(rom::WARIO_BOUNCY_PAL);
	animate(LOOK, SPRING);
	if (side_collision(false))
		move_x(2);
}

void Bouncy::update_start()
{
	if (transition_or_water())
		return;
	home::apply_jump_velocity(gb_);
	coast();
	cap_walk(0x08, 0x04);
	if (still_in(WST_BOUNCY_START) && landed(WST_BOUNCY_START))
		enter_on_floor();
}

void Bouncy::enter_on_floor()
{
	reset_jump();
	wario_.state_counter() = 0;
	wario_.walk_vel_index() = 0;
	wario_.state() = WST_BOUNCY_FLOOR;
	animate(ON_FLOOR, OAM2);
}

void Bouncy::update_on_floor()
{
	if (!tick_duration()) {
		enter_last_bounce();
		return;
	}
	flash();
	if (anim_and_ended(OAM2))
		bounce();
}

void Bouncy::bounce()
{
	wario_.jump_vel_table() = held(PAD_A) ? JUMP_VEL_BOUNCY_HIGH_JUMP : JUMP_VEL_BOUNCY_JUMP;
	wario_.jump_vel_index() = 0;
	enter_airborne();
}

void Bouncy::enter_airborne()
{
	wario_.state() = WST_BOUNCY_AIRBORNE;
	play_sfx(SFX_02B);
	animate(SPRING, OAM2);
}

void Bouncy::update_airborne()
{
	if (transition_or_water())
		return;
	if (!anim_ended()) {
		anim(OAM2);
		if (wario_.jump_vel_table() == JUMP_VEL_BOUNCY_HIGH_JUMP && anim_ended())
			particle_at_wario(PARTICLE_BOUNCY_JUMP);
	}
	if (!tick_duration()) {
		enter_upside_down();
		return;
	}
	flash();
	home::apply_jump_velocity(gb_);
	steer();
	cap_walk(0x08, 0x04);
	if (!still_in(WST_BOUNCY_AIRBORNE))
		return;
	if (rising()) {
		if (hit_ceiling(WST_BOUNCY_AIRBORNE))
			enter_on_ceiling();
	} else if (landed(WST_BOUNCY_AIRBORNE)) {
		enter_on_floor();
	}
}

void Bouncy::enter_on_ceiling()
{
	wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	wario_.state() = WST_BOUNCY_CEILING;
	animate(ON_CEILING, OAM2);
}

void Bouncy::update_on_ceiling()
{
	if (!tick_duration()) {
		enter_upside_down();
		return;
	}
	flash();
	if (!anim_and_ended(OAM2))
		return;
	wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	enter_airborne();
}

// Red and back as his time runs out
void Bouncy::flash()
{
	if (!running_out())
		return;
	const uint8_t red = wario_.state_cycles() ^ 1;
	wario_.state_cycles() = red;
	set_pal(red ? rom::WARIO_BOUNCY_RED_PAL : rom::WARIO_BOUNCY_PAL);
}

// On the frames he flashes: every 16th, then every 4th
bool Bouncy::running_out() const
{
	const uint16_t left = wario_.transformation_duration();
	if (left >= 360)
		return false;
	return game_.global_counter() % (left >= 120 ? 16 : 4) == 0;
}

// ---------------------------------------------------------------------------
// The end

void Bouncy::enter_upside_down()
{
	wario_.state() = WST_BOUNCY_UPSIDE_DOWN;
	start_falling(JUMP_VEL_NORMAL);
	wario_.state_cycles() = 0;
	touch_states(TOUCH_PASS_THROUGH, 0x02);
	set_pal(rom::WARIO_BOUNCY_PAL);
	animate(UPSIDE_DOWN, OAM2);
}

void Bouncy::update_upside_down()
{
	if (transition_or_water())
		return;
	home::apply_jump_velocity(gb_);
	if (landed() && still_in(WST_BOUNCY_UPSIDE_DOWN))
		enter_upside_down_landing();
}

void Bouncy::enter_upside_down_landing()
{
	wario_.state() = WST_BOUNCY_UPSIDE_DOWN_LANDING;
	reset_jump();
	animate(LAND_UPSIDE_DOWN, OAM2);
}

void Bouncy::update_upside_down_landing()
{
	if (anim_and_ended(OAM2))
		enter_last_bounce();
}

void Bouncy::enter_last_bounce()
{
	touch_states(TOUCH_PASS_THROUGH, 0x02);
	set_pal(rom::WARIO_BOUNCY_PAL);
	wario_.state() = WST_BOUNCY_LAST_BOUNCE;
	wario_.jump_vel_index() = 0;
	wario_.jump_vel_table() = JUMP_VEL_NORMAL;
	animate(TURN_UPRIGHT, OAM2);
}

void Bouncy::update_last_bounce()
{
	if (transition_or_water())
		return;
	if (!anim_ended())
		anim(OAM2);
	home::apply_jump_velocity(gb_);
	coast();
	cap_walk(0x08, 0x04);
	if (rising()) {
		if (hit_ceiling(WST_BOUNCY_LAST_BOUNCE))
			wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	} else if (landed() && still_in(WST_BOUNCY_LAST_BOUNCE)) {
		recover();
	}
}

} // namespace wl3::level::wario
