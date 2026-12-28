#include "on_rail.hpp"

namespace wl3::level::wario {

void OnRail::update()
{
	if (first_animation_ended()) { // he has grabbed it
		mem_.wario_state_counter() = 1;
		reset_anim();
		change_animation(Animation(ADDR_Frameset_1feeb4));
	}
	anim(OAM2);
	if (pressed(PAD_B))
		recover_vulnerable();
	else if (pressed(PAD_A))
		let_go(JUMP);
	else if (!mem_.auto_move_state())
		let_go(FALL_ROLLING);
}

void OnRail::let_go(Transition next)
{
	home::clear_transformation_values(gb_);
	home::update_level_music(gb_);
	set_pal(ADDR_WarioDefaultPal);
	go(next);
}

} // namespace wl3::level::wario
