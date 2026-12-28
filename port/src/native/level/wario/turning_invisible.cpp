#include "turning_invisible.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioDizzyGfx, ADDR_WarioDizzyGfx, BANK_OAM_17cf7, ADDR_OAM_17cf7, OAM1};
constexpr Animation FADE{ADDR_Frameset_17e1b, ADDR_Frameset_17e3a};

} // namespace

void TurningInvisible::enter()
{
	play_sfx(SFX_03F);
	stop_everything();
	reset_jump();
	mem_.is_intangible() = TRUE;
	mem_.wario_state() = WST_TURNING_INVISIBLE;
	stand_collision_box();
	touch_states(TOUCH_NONE, 0x00);
	set_pal(ADDR_WarioDefaultPal);
	animate(LOOK, FADE);
}

void TurningInvisible::update()
{
	if (!anim_and_ended(OAM1))
		return;
	mem_.is_intangible() = FALSE;
	mem_.transformation() = TRANSFORMATION_INVISIBLE_WARIO;
	home::update_level_music(gb_);
	go(STAND);
}

} // namespace wl3::level::wario
