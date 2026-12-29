#include "split.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioSnowballGfx, ADDR_WarioSnowballGfx, BANK_OAM_1ffa12, ADDR_OAM_1ffa12, OAM2};
constexpr Animation HIT{ADDR_Frameset_1ffd16, ADDR_Frameset_1ffd10};
constexpr Animation KNOCKED_BACK{ADDR_Frameset_1ffd19, ADDR_Frameset_1ffd13};
constexpr Animation FALL_APART{ADDR_Frameset_1ffccf, ADDR_Frameset_1ffc8e};

} // namespace

void Split::enter_hit()
{
	wario_.state() = WST_SPLIT_HIT;
	stand_collision_box();
	stop_everything();
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	wario_.jump_vel_index() = 0x0e;
	home::update_level_music(gb_);
	set_pal(rom::WARIO_SPLIT_PAL);
	wario_.direction() = interaction_.direction();
	animate(LOOK, HIT);
}

void Split::update_hit()
{
	if (!anim_and_ended(OAM2))
		return;
	wario_.state() = WST_SPLIT_KNOCKED_BACK;
	animate(KNOCKED_BACK, OAM2);
}

void Split::update_knocked_back()
{
	if (transition_or_water())
		return;
	home::apply_jump_velocity(gb_);
	if (!airborne_collision()) {
		coast();
		home::cap_walk_vel(gb_);
		down_floor_transition();
		return;
	}
	play_sfx(SFX_044);
	animate(FALL_APART, OAM2);
	land_apart();
}

void Split::land_apart()
{
	home::trigger_floor_transition(gb_);
	wario_.state() = WST_SPLITTING;
	reset_jump();
}

void Split::update_falling_apart()
{
	if (anim_and_ended(OAM2)) {
		put_together();
		return;
	}
	if (centre_collision())
		return;
	wario_.state() = WST_SPLITTING_AIRBORNE;
	start_falling(JUMP_VEL_NORMAL);
}

void Split::update_falling_apart_airborne()
{
	if (transition_or_water())
		return;
	if (anim_and_ended(OAM2)) {
		put_together();
		return;
	}
	home::apply_jump_velocity(gb_);
	if (airborne_collision())
		land_apart();
	else
		down_floor_transition();
}

void Split::put_together()
{
	flip_dir();
	recover();
}

} // namespace wl3::level::wario
