#include "ice_skating.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioBubbleGfx, ADDR_WarioBubbleGfx, BANK_OAM_1fdb6d, ADDR_OAM_1fdb6d, OAM2};
constexpr Animation FREEZE{ADDR_Frameset_1fdd8b, ADDR_Frameset_1fdd82};
constexpr Animation SKATE{ADDR_Frameset_1fdd97, ADDR_Frameset_1fdd94};
constexpr Animation CRASH{ADDR_Frameset_1fdda7, ADDR_Frameset_1fdd9a};

} // namespace

void IceSkating::enter_start()
{
	mem_.wario_state() = WST_ICE_SKATIN_START;
	stand_collision_box();
	stop_everything();
	mem_.invisible_frame() = 0;
	reset_jump();
	home::update_level_music(gb_);
	set_pal(ADDR_WarioIceSkatinPal);
	mem_.direction() = mem_.obj_direction();
	animate(LOOK, FREEZE);
}

void IceSkating::update_start()
{
	if (!anim_and_ended(OAM2))
		return;
	mem_.walk_vel_index() = 0;
	enter_skating();
}

void IceSkating::enter_skating()
{
	mem_.wario_state() = WST_ICE_SKATIN;
	mem_.sfx_loop_counter() = 0;
	animate(SKATE, OAM2);
}

void IceSkating::update_skating()
{
	if (room_transition_check())
		return;
	if (front_collision()) {
		bounce_off();
		return;
	}
	sfx_loop(12, SFX_ZIP_LINE_SLIDE);
	anim(OAM2);
	walk_with_velocity(facing_right());
	limit_speed();
	if (centre_collision()) {
		update_pos_y();
		return;
	}
	mem_.wario_state() = WST_ICE_SKATIN_AIRBORNE;
	start_falling(JUMP_VEL_NORMAL);
}

void IceSkating::update_airborne()
{
	if (room_transition_check())
		return;
	if (mem_.water_interaction()) {
		enter_crash();
		return;
	}
	if (front_collision()) {
		bounce_off();
		return;
	}
	anim(OAM2);
	home::apply_jump_velocity(gb_);
	coast();
	limit_speed();
	if (!still_in(WST_ICE_SKATIN_AIRBORNE) || !landed(WST_ICE_SKATIN_AIRBORNE))
		return;
	mem_.walk_vel_index() = 0x10;
	enter_skating();
}

void IceSkating::bounce_off()
{
	move_by_dir(-3);
	enter_crash();
}

void IceSkating::enter_crash()
{
	play_sfx(SFX_02E);
	mem_.wario_state() = WST_ICE_SKATIN_CRASH;
	flip_dir();
	animate(CRASH, OAM2);
}

void IceSkating::update_crash()
{
	if (!anim_and_ended(OAM2))
		return;
	particle_at_wario(PARTICLE_ICE);
	recover();
}

} // namespace wl3::level::wario
