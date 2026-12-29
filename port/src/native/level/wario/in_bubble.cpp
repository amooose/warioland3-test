#include "in_bubble.hpp"
#include "../../data/level/wario/in_bubble.hpp"

namespace wl3::level::wario {

namespace {

constexpr Look LOOK{BANK_WarioBubbleGfx, ADDR_WarioBubbleGfx, BANK_OAM_1fd87c, ADDR_OAM_1fd87c, OAM2};
constexpr Animation FLOAT{ADDR_Frameset_1fdb2c};
constexpr uint8_t DRIFT_FRAMES = 47; // one way

} // namespace

void InBubble::enter()
{
	wario_.state() = WST_IN_BUBBLE;
	stand_collision_box();
	stop_everything();
	sound_.sfx_loop_counter() = 0;
	reset_jump();
	home::update_level_music(gb_);
	set_pal(rom::WARIO_BUBBLE_PAL);
	wario_.direction() = interaction_.direction();
	wario_.state_counter() = interaction_.direction(); // the way it drifts
	animate(LOOK, FLOAT);
}

void InBubble::update()
{
	look_at_ankles();
	if (!blocks_state_.water_interaction()) {
		burst();
		return;
	}
	sfx_loop(14, SFX_023);
	anim(OAM2);
	if (game_.global_counter() % 2)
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
			wario_.jump_vel_index() = 0;
			return;
		}
	} else {
		wario_.direction() = wario_.state_counter();
		if (!front_collision()) {
			const uint8_t frame = wario_.jump_vel_index();
			move_by_dir(moves::DRIFT_SIDEWAYS.at(gb_)[frame]);
			wario_.jump_vel_index() = frame + 1;
			if (wario_.jump_vel_index() < DRIFT_FRAMES)
				return;
		}
	}
	// the other way
	const uint8_t way = wario_.state_counter() ^ 1;
	wario_.state_counter() = way;
	wario_.direction() = way;
	wario_.jump_vel_index() = 0;
}

void InBubble::burst()
{
	particle_at_wario(PARTICLE_BUBBLE_BURST);
	recover();
}

} // namespace wl3::level::wario
