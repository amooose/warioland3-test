#include "puffy.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioPuffyGfx, ADDR_WarioPuffyGfx, BANK_OAM_1dc93f, ADDR_OAM_1dc93f, OAM3};
constexpr Animation INFLATE{ADDR_Frameset_1dccc0, ADDR_Frameset_1dccc9};
constexpr Animation RISE{ADDR_Frameset_1dcd4e, ADDR_Frameset_1dcd57};
constexpr Animation TURN{ADDR_Frameset_1dcce3, ADDR_Frameset_1dccd8};
constexpr Animation HIT_CEILING{ADDR_Frameset_1dccee, ADDR_Frameset_1dcd1e};
constexpr Animation DEFLATE{ADDR_Frameset_1dcd01, ADDR_Frameset_1dcd31};

} // namespace

void Puffy::enter_inflating()
{
	mem_.transformation() = TRANSFORMATION_PUFFY_WARIO;
	mem_.sting_touch_state() = TOUCH_VULNERABLE;
	mem_.touch_state() = TOUCH_BUMP;
	mem_.spike_reaction() = 0x01;
	play_sfx(SFX_025);
	mem_.wario_state() = WST_PUFFY_INFLATING;
	stand_collision_box();
	stop_everything();
	reset_jump();
	zero(mem_.swim_vel_index(), mem_.water_surface_floating_counter(), mem_.water_current(),
		mem_.last_water_current(), mem_.cur_water_current());
	home::update_level_music(gb_);
	animate(LOOK, INFLATE);
}

void Puffy::update_inflating()
{
	if (anim_and_ended(mem_.wario_oam_bank()))
		enter_rising();
}

void Puffy::enter_rising()
{
	mem_.wario_state() = WST_PUFFY_RISING;
	mem_.sfx_loop_counter() = 0;
	mem_.jump_vel_table() = JUMP_VEL_KNOCK_BACK;
	set_pal(ADDR_WarioDefaultPal);
	animate(RISE, mem_.wario_oam_bank());
}

void Puffy::update_rising()
{
	if (room_transition_check())
		return;
	sfx_loop(32, SFX_PUFF_RAISE);
	anim(mem_.wario_oam_bank());
	if (!float_up(WST_PUFFY_RISING))
		return;
	up_floor_transition();
	if (drift())
		enter_turning();
}

// A pixel every other frame
bool Puffy::float_up(uint8_t state)
{
	if (mem_.global_counter() % 2 == 0)
		move_y(-1);
	const bool ceiling = up_collision();
	if (!still_in(state))
		return false;
	if (ceiling)
		enter_deflating();
	return !ceiling;
}

void Puffy::enter_turning()
{
	flip_dir();
	mem_.wario_state() = WST_PUFFY_TURNING;
	animate(TURN, mem_.wario_oam_bank());
}

void Puffy::update_turning()
{
	anim(mem_.wario_oam_bank());
	if (float_up(WST_PUFFY_TURNING) && anim_ended())
		enter_rising();
}

void Puffy::enter_deflating()
{
	play_sfx(SFX_027);
	mem_.wario_state() = WST_PUFFY_DEFLATING;
	reset_state_counters();
	mem_.is_intangible() = TRUE;
	animate(HIT_CEILING, mem_.wario_oam_bank());
}

void Puffy::update_deflating()
{
	if (!mem_.wario_state_counter()) {
		if (!anim_and_ended(mem_.wario_oam_bank()))
			return;
		mem_.wario_state_counter() = 1;
		reset_anim();
		change_animation(DEFLATE);
	}
	recover_after_animation(mem_.wario_oam_bank());
}

} // namespace wl3::level::wario
