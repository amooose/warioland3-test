// Home's Wario primitives; see wario.hpp.
#include "pals.hpp"
#include "wario.hpp"

#include "memory.hpp"


namespace wl3::home {

namespace {

// a big-endian 16-bit position, moved by delta
void move_pos(Big16 &pos, int delta)
{
	pos += delta;
}

} // namespace

void move_wario_x(GB *gb, int delta)
{
	const state::Camera camera(gb);
	const state::Wario wario(gb);
	camera.x_delta() = static_cast<uint8_t>(camera.x_delta() + delta);
	move_pos(wario.x(), delta);
}

void move_wario_y(GB *gb, int delta, bool with_camera)
{
	const state::Camera camera(gb);
	const state::Wario wario(gb);
	if (with_camera)
		camera.y_delta() = static_cast<uint8_t>(camera.y_delta() + delta);
	move_pos(wario.y(), delta);
}

void clear_particles(GB *gb)
{
	fill(gb, &state::Particles(gb).particles(), 0, PARTICLE_STRUCT_LENGTH * MAX_NUM_PARTICLES + 2);
}

void do_ground_shake(GB *gb, uint8_t frames)
{
	const state::Camera camera(gb);
	const state::Wario wario(gb);
	if (camera.ground_shake_counter())
		return;
	camera.ground_shake_counter() = frames;
	wario.is_wario_ground_shaking() = 0;
}

void open_action_help(GB *gb)
{
	const state::Game game(gb);
	game.state() = ST_ACTION_HELP;
	game.sub_state() = 0;
}

namespace {

bool falling(GB *gb)
{
	return state::Wario(gb).jump_vel_index() >= FALLING_JUMP_VEL_INDEX;
}

} // namespace

void cap_walk_vel(GB *gb)
{
	const state::Wario wario(gb);
	bool fall = falling(gb);
	if (wario.walk_vel_index() >= (fall ? 0x08 : 0x10))
		wario.walk_vel_index() = fall ? 0x04 : 0x0c;
}

void clear_transformation_values(GB *gb)
{
	const state::Wario wario(gb);
	const state::Screen screen(gb);
	if (wario.transformation() == TRANSFORMATION_BLIND) { // .RestoreBlindPalettes
		apply_pals(gb, screen.bg_pals(), Palettes::BACKGROUND, 0, 8);
		apply_pals(gb, screen.ob_pals(3), Palettes::SPRITES, 3, 4);
	}
	zero(wario.invincible_counter(), wario.transformation(), wario.transformation_progress(), wario.sting_touch_state(),
		wario.touch_state(), wario.spike_reaction(), wario.is_intangible(), wario.auto_move_state(), wario.invisible_frame(),
		wario.swimming_direction_input());
	wario.transformation_duration() = 0;
}

} // namespace wl3::home
