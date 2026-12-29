#include "swallowed.hpp"
#include "../../data/named.hpp"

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
	wario_.state() = WST_SWALLOWED;
	stop_everything();
	zero(sound_.sfx_loop_counter(), wario_.walk_vel_index(), wario_.jump_vel_table(), wario_.jump_vel_index(),
		wario_.is_turning());
	wario_.is_intangible() = TRUE;
	wario_.auto_move_state() = 1; // until the enemy spits him out
	set_pal(rom::WARIO_DEFAULT_PAL.addr);
	wario_.direction() = interaction_.direction();
	animate(LOOK, INSIDE);
}

void Swallowed::update()
{
	if (wario_.is_turning()) {
		wario_.is_turning() = FALSE;
		flip_dir();
		animate(INSIDE, OAM3);
	} else {
		anim(OAM3);
	}
	if (wario_.auto_move_state())
		return;
	wario_.direction() = DIRECTION_LEFT;
	enter_launched();
}

void Swallowed::enter_launched()
{
	wario_.is_intangible() = FALSE;
	wario_.transformation() = TRANSFORMATION_LAUNCHED;
	touch_states(TOUCH_VANISH, 0x02);
	wario_.state() = WST_LAUNCHED;
	stop_everything();
	zero(sound_.sfx_loop_counter(), wario_.walk_vel_index(), wario_.jump_vel_table(), wario_.jump_vel_index());
	collision_box(-1, -15, -9, 9);
	set_pal(rom::WARIO_DEFAULT_PAL.addr);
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
	wario_.state() = WST_LAUCH_CRASH;
	animate(CRASH, OAM3);
}

void Swallowed::update_crash()
{
	if (anim_and_ended(OAM3))
		recover_in_water();
}

} // namespace wl3::level::wario
