#include "magic.hpp"
#include "../../data/named.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioMagicGfx, ADDR_WarioMagicGfx, BANK_OAM_1dcd60, ADDR_OAM_1dcd60, OAM3};
constexpr Animation RISE{ADDR_Frameset_1dcfb0};
constexpr uint8_t STOP_FRAMES = 32;

} // namespace

void Magic::enter_rising()
{
	particle_at_wario(PARTICLE_MAGIC_1);
	particle_at_wario(PARTICLE_MAGIC_2);
	wario_.state() = WST_MAGIC_RISING;
	stand_collision_box();
	stop_everything();
	sound_.sfx_loop_counter() = 0;
	wario_.jump_vel_index() = 0;
	wario_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	home::update_level_music(gb_);
	set_pal(rom::WARIO_MAGIC_PAL);
	animate(LOOK, RISE);
}

void Magic::update_rising()
{
	look_at_ankles();
	if (up_collision()) {
		particle_at_wario(PARTICLE_MAGIC_STOP);
		wario_.state() = WST_MAGIC_STOPPING;
		wario_.state_counter() = 0;
		reset_anim();
		anim(OAM3);
		return;
	}
	sfx_loop(12, SFX_07D);
	anim(OAM3);
	move_y(-1);
	up_floor_transition();
}

void Magic::update_stopping()
{
	if (inc_counter() >= STOP_FRAMES)
		recover();
}

} // namespace wl3::level::wario
