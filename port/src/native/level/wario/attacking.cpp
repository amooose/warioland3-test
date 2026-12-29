#include "attacking.hpp"

#include "crouching.hpp"
#include "in_air.hpp"
#include "on_foot.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look ATTACKING_LOOK{BANK_WarioAttackGfx, ADDR_WarioAttackGfx, BANK_OAM_14d1b, ADDR_OAM_14d1b, OAM1};
constexpr Animation CHARGING{ADDR_Frameset_151e4, ADDR_Frameset_151fd};
constexpr Animation CHARGING_WITH_GARLIC{ADDR_Frameset_1521c, ADDR_Frameset_1522d};
constexpr Animation CHARGING_IN_AIR{ADDR_Frameset_15216, ADDR_Frameset_15219};
constexpr Animation CHARGING_IN_AIR_WITH_GARLIC{ADDR_Frameset_1523e, ADDR_Frameset_15249};

} // namespace

// -- On the ground ----------------------------------------------------------

void Attacking::enter()
{
	wario_.state() = WST_ATTACKING;
	wario_.attack_counter() = MAX_ATTACK_COUNTER;
	zero(sound_.sfx_loop_counter(), wario_.is_crouching());
	reset_state_counters();
	reset_jump();
	stand_collision_box();
	animate(ATTACKING_LOOK, has(GARLIC) ? CHARGING_WITH_GARLIC : CHARGING);
}

void Attacking::update()
{
	sfx_loop(6, has(GARLIC) ? SFX_ATTACK_POWERED_UP : SFX_ATTACK);
	anim(OAM1);
	handle_input();
	if (!still_in(WST_ATTACKING) || room_transition_check() || !still_in(WST_ATTACKING))
		return;
	const bool wall = against_wall();
	if (!still_in(WST_ATTACKING))
		return;
	if (wall) {
		bump_back(2);
		return;
	}
	if (!centre_collision()) {
		fall();
		return;
	}
	if (!still_in(WST_ATTACKING))
		return;
	if (wario_.attack_counter() < CHARGE_ATTACK_COUNTER) {
		walk_with_velocity(facing_right());
		cap_walk(0x14, 0x10);
	}
	centre_collision();
	update_pos_y();
	if (!still_in(WST_ATTACKING))
		return;

	const uint8_t left = static_cast<uint8_t>(wario_.attack_counter() - 1);
	wario_.attack_counter() = left;
	if (left)
		return;
	if (on_slippery_ground())
		go(SLIP_STANDING);
	else
		OnFoot(gb_).stand_or_walk();
}

void Attacking::handle_input()
{
	if (held_back())
		OnFoot(gb_).enter_turning();
	else if (pressed(PAD_A))
		jump();
	else if (pressed(PAD_DOWN))
		Crouching(gb_).enter_sliding();
}

// -- In the air -------------------------------------------------------------

void Attacking::jump()
{
	wario_.jump_vel_index() = 0;
	wario_.jumping_upwards() = TRUE;
	enter_airborne();
}

void Attacking::fall()
{
	wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
	enter_airborne();
}

void Attacking::enter_airborne()
{
	wario_.state() = WST_ATTACKING_AIRBORNE;
	wario_.slope_interaction() = 0;
	wario_.jump_vel_table() = has(HIGH_JUMP_BOOTS) ? JUMP_VEL_HIGH_JUMP : JUMP_VEL_NORMAL;
	animate(has(GARLIC) ? CHARGING_IN_AIR_WITH_GARLIC : CHARGING_IN_AIR);
	if (wario_.is_on_steppable_object())
		update_airborne();
}

void Attacking::update_airborne()
{
	if (left_the_air() || !still_in(WST_ATTACKING_AIRBORNE))
		return;
	sfx_loop(6, SFX_ATTACK);
	anim(OAM1);
	home::apply_jump_velocity(gb_);
	coast();
	cap_walk(0x14, 0x10);
	if (!still_in(WST_ATTACKING_AIRBORNE))
		return;
	const bool wall = against_wall();
	if (!still_in(WST_ATTACKING_AIRBORNE))
		return;
	if (wall) {
		bump_back(2);
		return;
	}
	// the charge lasts until he lands
	if (wario_.attack_counter() != 1)
		wario_.attack_counter() = static_cast<uint8_t>(wario_.attack_counter() - 1);
	if (pressed(facing_right() ? PAD_LEFT : PAD_RIGHT)) {
		wario_.attack_counter() = 0;
		InAir(gb_).fall();
		return;
	}
	if (rising()) {
		if (hit_ceiling(WST_ATTACKING_AIRBORNE) && rising())
			wario_.jump_vel_index() = FALLING_JUMP_VEL_INDEX;
		return;
	}
	if (landed() && still_in(WST_ATTACKING_AIRBORNE))
		OnFoot(gb_).enter_standing();
}

} // namespace wl3::level::wario
