#include "on_rail.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioHangGfx, ADDR_WarioHangGfx, BANK_OAM_1fee05, ADDR_OAM_1fee05, OAM2};
constexpr Animation GRAB{ADDR_Frameset_1feec4};
constexpr Animation HANG{ADDR_Frameset_1feeb4};

} // namespace

void OnRail::enter()
{
	wario_.state() = WST_HANGING_RAIL;
	wario_.auto_move_state() = 1; // the rail moves him
	stop_moves();
	reset_jump();
	stand_collision_box();
	home::update_level_music(gb_);
	wario_.direction() = interaction_.direction();
	animate(LOOK, GRAB);
}

void OnRail::update()
{
	if (first_animation_ended()) { // he has grabbed it
		wario_.state_counter() = 1;
		reset_anim();
		change_animation(HANG);
	}
	anim(OAM2);
	if (pressed(PAD_B))
		recover_vulnerable();
	else if (pressed(PAD_A))
		let_go(JUMP);
	else if (!wario_.auto_move_state())
		let_go(FALL_ROLLING);
}

void OnRail::let_go(Transition next)
{
	home::clear_transformation_values(gb_);
	home::update_level_music(gb_);
	set_pal(rom::WARIO_DEFAULT_PAL.addr);
	go(next);
}

} // namespace wl3::level::wario
