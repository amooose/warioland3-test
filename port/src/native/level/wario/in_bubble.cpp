#include "in_bubble.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioBubbleGfx, ADDR_WarioBubbleGfx, BANK_OAM_1fd87c, ADDR_OAM_1fd87c, OAM2};
constexpr Animation FLOAT{ADDR_Frameset_1fdb2c};
constexpr uint8_t DRIFT_FRAMES = 47; // one way

} // namespace

void InBubble::enter()
{
	mem_.wario_state() = WST_IN_BUBBLE;
	stand_collision_box();
	stop_everything();
	mem_.sfx_loop_counter() = 0;
	reset_jump();
	home::update_level_music(gb_);
	set_pal(ADDR_WarioBubblePal);
	mem_.direction() = mem_.obj_direction();
	mem_.wario_state_counter() = mem_.obj_direction(); // the way it drifts
	animate(LOOK, FLOAT);
}

void InBubble::update()
{
	look_at_ankles();
	if (!mem_.water_interaction()) {
		burst();
		return;
	}
	sfx_loop(14, SFX_023);
	anim(OAM2);
	if (mem_.global_counter() % 2)
		rise();
	else
		drift_sideways();
}

void InBubble::rise()
{
	move_y(-1);
	if (up_collision())
		burst();
}

// By the d-pad, else from side to side by a table
void InBubble::drift_sideways()
{
	if (held(PAD_RIGHT | PAD_LEFT)) {
		const bool right = held(PAD_RIGHT);
		if (!side_collision(right)) {
			move_x(right ? 1 : -1);
			mem_.jump_vel_index() = 0;
			return;
		}
	} else {
		mem_.direction() = mem_.wario_state_counter();
		if (!front_collision()) {
			const uint8_t frame = mem_.jump_vel_index();
			move_by_dir(ROM(gb_, Data_2b6b4)[frame]);
			mem_.jump_vel_index() = frame + 1;
			if (mem_.jump_vel_index() < DRIFT_FRAMES)
				return;
		}
	}
	// the other way
	const uint8_t way = mem_.wario_state_counter() ^ 1;
	mem_.wario_state_counter() = way;
	mem_.direction() = way;
	mem_.jump_vel_index() = 0;
}

void InBubble::burst()
{
	particle_at_wario(PARTICLE_BUBBLE_BURST);
	recover();
}

} // namespace wl3::level::wario
