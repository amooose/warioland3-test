#include "zombie.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioZombieGfx, ADDR_WarioZombieGfx, BANK_OAM_1fc48b, ADDR_OAM_1fc48b, OAM2};
constexpr Animation STAND_STILL{ADDR_Frameset_1fc8b6, ADDR_Frameset_1fc8b9};
constexpr Animation WALK{ADDR_Frameset_1fc870, ADDR_Frameset_1fc879};
constexpr Animation TURN{ADDR_Frameset_1fc89d, ADDR_Frameset_1fc894};
constexpr Animation RISE{ADDR_Frameset_1fc8a6, ADDR_Frameset_1fc8ab};
constexpr Animation DROP{ADDR_Frameset_1fc8b0, ADDR_Frameset_1fc8b3};
constexpr Animation COLLAPSE{ADDR_Frameset_1fc948, ADDR_Frameset_1fc953};
constexpr Animation MELT{ADDR_Frameset_1fc8bc, ADDR_Frameset_1fc8d5}; // on a thin floor
constexpr Animation SLIP{ADDR_Frameset_1fc928, ADDR_Frameset_1fc92b};
constexpr Animation REFORM{ADDR_Frameset_1fc8ee, ADDR_Frameset_1fc90b};
constexpr Animation KNOCKED_BACK{ADDR_Frameset_1fc92e, ADDR_Frameset_1fc93b};
constexpr Animation WRITHE{ADDR_Frameset_1fc882, ADDR_Frameset_1fc88b};

constexpr uint8_t PAL_BYTES = 16; // a step of the palettes he recovers by

} // namespace

void Zombie::enter_standing()
{
	mem_.wario_state() = WST_ZOMBIE_IDLING;
	stand_collision_box();
	touch_states(TOUCH_VANISH, 0x02);
	stop_everything();
	reset_jump();
	mem_.invisible_frame() = 0;
	home::update_level_music(gb_);
	set_pal(ADDR_WarioZombiePal);
	animate(LOOK, STAND_STILL);
}

void Zombie::update_standing()
{
	look_at_ankles();
	if (!still_in(WST_ZOMBIE_IDLING))
		return;
	const bool ground = centre_collision();
	if (!still_in(WST_ZOMBIE_IDLING))
		return;
	if (!ground) {
		fall();
		return;
	}
	update_pos_y();
	anim(OAM2);
	stand_by_input();
}

void Zombie::stand_by_input()
{
	if (held(PAD_A)) {
		jump();
		return;
	}
	if (held(PAD_RIGHT | PAD_LEFT)) {
		enter_walking();
		return;
	}
	if (!centre_collision()) {
		fall();
		return;
	}
	if (inc_long_counter() >= 2) // left alone for 512 frames
		enter_writhing();
}

void Zombie::enter_writhing()
{
	mem_.wario_state() = WST_ZOMBIE_WRITHING;
	animate(WRITHE, OAM2);
}

void Zombie::update_writhing()
{
	anim(OAM2);
	if (mem_.joypad_down())
		enter_standing();
}

void Zombie::enter_walking()
{
	mem_.sfx_loop_counter() = 0;
	mem_.walk_vel_index() = 0;
	reset_state_counters();
	mem_.wario_state() = WST_ZOMBIE_WALKING;
	animate(WALK, OAM2);
}

void Zombie::update_walking()
{
	if (room_transition_check())
		return;
	sfx_loop(36, SFX_ZOMBIE_WALK);
	anim(OAM2);
	walk_by_input();
	if (!still_in(WST_ZOMBIE_WALKING))
		return;
	if (centre_collision())
		update_pos_y();
	else
		fall();
}

void Zombie::walk_by_input()
{
	if (held(PAD_A)) {
		jump();
		return;
	}
	bool turned;
	if (!walk_or_turn(&turned))
		enter_standing();
	else if (turned)
		enter_turning();
	else
		cap_walk(0x04, 0x00);
}

void Zombie::enter_turning()
{
	mem_.wario_state() = WST_ZOMBIE_TURNING;
	animate(TURN, OAM2);
}

void Zombie::update_turning()
{
	if (anim_and_ended(OAM2))
		enter_walking();
}

// ---------------------------------------------------------------------------
// In the air, and through floors

void Zombie::jump()
{
	mem_.wario_state_counter() = 0;
	mem_.jump_vel_index() = 0;
	enter_airborne(RISE);
}

void Zombie::fall()
{
	mem_.wario_state_counter() = 1;
	mem_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	enter_airborne(DROP);
}

void Zombie::enter_airborne(Animation animation)
{
	mem_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	mem_.wario_state_cycles() = 0;
	mem_.wario_state() = WST_ZOMBIE_AIRBORNE;
	animate(animation, OAM2);
}

void Zombie::update_airborne()
{
	if (transition_or_water() || !still_in(WST_ZOMBIE_AIRBORNE))
		return;
	drop();
	if (!still_in(WST_ZOMBIE_AIRBORNE))
		return;
	if (first_animation_ended()) {
		reset_anim();
		mem_.wario_state_counter() = 1;
		change_animation(DROP);
	}
	anim(OAM2);
	if (!still_in(WST_ZOMBIE_AIRBORNE))
		return;
	if (rising()) {
		if (hit_ceiling(WST_ZOMBIE_AIRBORNE))
			fall();
	} else if (landed() && still_in(WST_ZOMBIE_AIRBORNE)) {
		enter_landing();
	}
}

// Straight down at first after a floor (wWarioStateCycles)
void Zombie::drop()
{
	home::apply_jump_velocity(gb_);
	if (const uint8_t wait = mem_.wario_state_cycles()) {
		mem_.wario_state_cycles() = wait - 1;
		return;
	}
	steer();
	cap_walk(0x04, 0x00);
}

void Zombie::enter_landing()
{
	play_sfx(SFX_02A);
	touch_states(TOUCH_BUMP, 0x02);
	reset_jump();
	mem_.wario_state() = WST_ZOMBIE_LANDING;
	mem_.wario_state_counter() = GET_UP;
	reset_anim();
	if (on_thin_floor()) {
		mem_.wario_state_counter() = SLIP_THROUGH;
		animate(MELT, OAM2);
	} else {
		animate(COLLAPSE, OAM2);
	}
}

bool Zombie::on_thin_floor()
{
	collision(BANK_Func_19a77, ADDR_Func_19a77, check_sides);
	return mem_.touched_floor();
}

void Zombie::update_landing()
{
	if (!anim_and_ended(OAM2))
		return;
	if (mem_.wario_state_counter() == SLIP_THROUGH)
		enter_slipping_through_floor();
	else
		enter_standing();
}

void Zombie::enter_slipping_through_floor()
{
	start_falling(JUMP_VEL_NORMAL);
	mem_.wario_state_cycles() = 6;
	mem_.wario_state() = WST_ZOMBIE_SLIPPING_THROUGH_FLOOR;
	animate(SLIP, OAM2);
}

void Zombie::update_slipping_through_floor()
{
	if (transition_or_water() || !still_in(WST_ZOMBIE_SLIPPING_THROUGH_FLOOR))
		return;
	drop();
	anim(OAM2);
	if (!still_in(WST_ZOMBIE_SLIPPING_THROUGH_FLOOR) || !landed(WST_ZOMBIE_SLIPPING_THROUGH_FLOOR))
		return;
	enter_landing();
	mem_.wario_animation_ended() = FALSE;
	mem_.wario_state_counter() = SLIPPED_THROUGH;
	animate(REFORM, OAM2);
}

// ---------------------------------------------------------------------------

void Zombie::enter_knocked_back()
{
	if (still_in(WST_ZOMBIE_KNOCK_BACK) || still_in(WST_ZOMBIE_SLIPPING_THROUGH_FLOOR) || still_in(WST_ZOMBIE_LANDING))
		return;
	reset_jump();
	mem_.wario_state() = WST_ZOMBIE_KNOCK_BACK;
	animate(KNOCKED_BACK, OAM2);
}

void Zombie::update_knocked_back()
{
	if (anim_and_ended(OAM2))
		enter_standing();
}

void Zombie::enter_recovering()
{
	mem_.wario_state() = WST_ZOMBIE_RECOVERING;
	reset_state_counters();
}

// Every 4 frames, 7 palettes to white and 3 back
void Zombie::update_recovering()
{
	if (mem_.global_counter() % 4)
		return;
	const uint8_t step = inc_counter();
	if (step == 11) {
		recover();
		return;
	}
	const uint8_t pal = step < 8 ? step : mem_.wario_state_cycles() - 1;
	mem_.wario_state_cycles() = pal;
	set_pal(static_cast<uint16_t>(ADDR_WarioZombiePal + static_cast<uint8_t>(pal * PAL_BYTES)));
}

} // namespace wl3::level::wario
