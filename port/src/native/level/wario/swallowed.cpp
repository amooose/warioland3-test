#include "swallowed.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioLaunchGfx, ADDR_WarioLaunchGfx, BANK_OAM_1dc3cd, ADDR_OAM_1dc3cd, OAM3};
constexpr Look LAUNCHED_LOOK{BANK_WarioLaunchGfx, ADDR_WarioLaunchGfx, BANK_OAM_1dc449, ADDR_OAM_1dc449, OAM3};
constexpr Animation INSIDE{ADDR_Frameset_1dc40f, ADDR_Frameset_1dc42c};
constexpr Animation FLYING{ADDR_Frameset_1dc904, ADDR_Frameset_1dc8fb};
constexpr Animation CRASH{ADDR_Frameset_1dc926, ADDR_Frameset_1dc90d};

} // namespace

void Swallowed::enter()
{
	mem_.wario_state() = WST_SWALLOWED;
	stop_everything();
	zero(mem_.sfx_loop_counter(), mem_.walk_vel_index(), mem_.jump_vel_table(), mem_.jump_vel_index(),
		mem_.is_turning());
	mem_.is_intangible() = TRUE;
	mem_.auto_move_state() = 1; // until the enemy spits him out
	set_pal(ADDR_WarioDefaultPal);
	mem_.direction() = mem_.obj_direction();
	animate(LOOK, INSIDE);
}

void Swallowed::update()
{
	if (mem_.is_turning()) {
		mem_.is_turning() = FALSE;
		flip_dir();
		animate(INSIDE, OAM3);
	} else {
		anim(OAM3);
	}
	if (mem_.auto_move_state())
		return;
	mem_.direction() = DIRECTION_LEFT;
	enter_launched();
}

void Swallowed::enter_launched()
{
	mem_.is_intangible() = FALSE;
	mem_.transformation() = TRANSFORMATION_LAUNCHED;
	touch_states(TOUCH_VANISH, 0x02);
	mem_.wario_state() = WST_LAUNCHED;
	stop_everything();
	zero(mem_.sfx_loop_counter(), mem_.walk_vel_index(), mem_.jump_vel_table(), mem_.jump_vel_index());
	collision_box(-1, -15, -9, 9);
	set_pal(ADDR_WarioDefaultPal);
	animate(LAUNCHED_LOOK, FLYING);
}

void Swallowed::update_launched()
{
	if (room_transition_check())
		return;
	sfx_loop(134, SFX_04C);
	anim(OAM3);
	if (!front_collision()) {
		move_by_dir(2);
		return;
	}
	play_sfx(SFX_048);
	mem_.wario_state() = WST_LAUCH_CRASH;
	animate(CRASH, OAM3);
}

void Swallowed::update_crash()
{
	if (anim_and_ended(OAM3))
		recover_in_water();
}

} // namespace wl3::level::wario
