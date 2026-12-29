#include "crazy.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioCrazyGfx, ADDR_WarioCrazyGfx, BANK_OAM_1fccd5, ADDR_OAM_1fccd5, OAM2};
constexpr Animation SPIN{ADDR_Frameset_14ccc, ADDR_Frameset_14ce1};
constexpr Animation DIZZY{ADDR_Frameset_17ce2};
constexpr Animation STAGGER{ADDR_Frameset_1fcf9f, ADDR_Frameset_1fcf6e};
constexpr Animation TURN{ADDR_Frameset_1fcfd0, ADDR_Frameset_1fcfd7};
constexpr uint8_t SPIN_FRAMES = 128;

} // namespace

void Crazy::enter_spinning()
{
	play_sfx(SFX_042);
	wario_.state() = WST_CRAZY_SPINNING;
	stand_collision_box();
	stop_everything();
	if (wario_.jump_vel_table())
		wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	home::update_level_music(gb_);
	wario_.direction() = interaction_.direction();
	animate(TURNING_LOOK, SPIN);
}

void Crazy::update_spinning()
{
	if (transition_or_water() || !on_ground())
		return;
	anim(OAM1);
	if (inc_counter() >= SPIN_FRAMES)
		enter_dizzy();
}

void Crazy::enter_dizzy()
{
	play_sfx(SFX_043);
	wario_.state() = WST_CRAZY_DIZZY;
	reset_state_counters();
	reset_jump();
	animate(DIZZY_LOOK, DIZZY);
}

void Crazy::update_dizzy()
{
	if (anim_and_ended(OAM1))
		enter_staggering();
}

void Crazy::enter_staggering()
{
	play_sfx(SFX_043);
	wario_.state() = WST_CRAZY;
	wario_.touch_state() = TOUCH_BUMP;
	wario_.sting_touch_state() = TOUCH_VULNERABLE;
	wario_.spike_reaction() = 0x01;
	wario_.walk_vel_index() = 0;
	reset_state_counters();
	reset_jump();
	animate(LOOK, STAGGER);
}

void Crazy::update_staggering()
{
	if (room_transition_check())
		return;
	anim(OAM2);
	if (pressed(PAD_A)) {
		jump();
	} else {
		stagger();
		if (still_in(WST_CRAZY) && anim_ended()) {
			if (held_ahead())
				wario_.walk_vel_index() = 0; // on the same way
			else
				enter_turning();
		}
	}
	if (still_in(WST_CRAZY) && !centre_collision()) {
		wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
		enter_airborne();
	}
}

// Three steps, by the frame (wWalkVelIndex)
void Crazy::stagger()
{
	const uint8_t frame = wario_.walk_vel_index() + 1;
	wario_.walk_vel_index() = frame;
	if (frame == 6 || frame == 18 || frame == 34)
		dust();
	else if (frame < 6 || (frame >= 9 && frame < 18) || (frame >= 21 && frame < 24))
		stagger_on(2);
	else if (frame >= 24 && frame < 34)
		stagger_on(1);
	else if (frame >= 37 && frame < 44 && game_.global_counter() % 2)
		stagger_on(1);
}

void Crazy::stagger_on(int distance)
{
	if (side_collision(facing_right()))
		enter_turning();
	else
		move_by_dir(distance);
}

void Crazy::enter_turning()
{
	wario_.state() = WST_CRAZY_TURNING;
	flip_dir();
	animate(TURN, OAM2);
}

void Crazy::update_turning()
{
	anim(OAM2);
	if (pressed(PAD_A))
		jump();
	else if (anim_ended())
		enter_staggering();
}

void Crazy::jump()
{
	wario_.jump_vel_index() = 0;
	enter_airborne();
}

void Crazy::enter_airborne()
{
	wario_.state() = WST_CRAZY_AIRBORNE;
	wario_.jump_vel_table() = JUMP_VEL_NORMAL;
	wario_.walk_vel_index() = 0;
	animate(STAGGER, OAM2);
}

void Crazy::update_airborne()
{
	if (transition_or_water())
		return;
	anim(OAM2);
	home::apply_jump_velocity(gb_);
	coast();
	cap_walk(0x10, 0x0c);
	if (rising()) {
		if (up_collision())
			wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	} else if (landed()) {
		enter_staggering();
	}
}

} // namespace wl3::level::wario
