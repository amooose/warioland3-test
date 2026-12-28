// Home's Wario primitives; see wario.hpp.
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
	Memory mem(gb);
	mem.camera_x_delta() = static_cast<uint8_t>(mem.camera_x_delta() + delta);
	move_pos(mem.wario_x(), delta);
}

void move_wario_y(GB *gb, int delta, bool with_camera)
{
	Memory mem(gb);
	if (with_camera)
		mem.camera_y_delta() = static_cast<uint8_t>(mem.camera_y_delta() + delta);
	move_pos(mem.wario_y(), delta);
}

void clear_particles(GB *gb)
{
	fill(gb, &GameState(gb).particles(), 0, PARTICLE_STRUCT_LENGTH * MAX_NUM_PARTICLES + 2);
}

void do_ground_shake(GB *gb, uint8_t frames)
{
	Memory mem(gb);
	if (mem.ground_shake_counter())
		return;
	mem.ground_shake_counter() = frames;
	mem.is_wario_ground_shaking() = 0;
}

void open_action_help(GB *gb)
{
	Memory mem(gb);
	mem.state() = ST_ACTION_HELP;
	mem.sub_state() = 0;
}

namespace {

bool falling(Memory mem)
{
	return mem.jump_vel_index() >= FALLING_JUMP_VEL_INDEX;
}

} // namespace

void cap_walk_vel(GB *gb)
{
	Memory mem(gb);
	bool fall = falling(mem);
	if (mem.walk_vel_index() >= (fall ? 0x08 : 0x10))
		mem.walk_vel_index() = fall ? 0x04 : 0x0c;
}

namespace {

// count palettes from src to the palette data register
void apply_pals(GB *gb, Source src, uint16_t data_reg, int count)
{
	Memory mem(gb);
	for (int i = 0; i < count * PAL_SIZE; i++)
		mem[data_reg] = src.read(gb, static_cast<uint32_t>(i));
}

} // namespace

void clear_transformation_values(GB *gb)
{
	Memory mem(gb);
	if (mem.transformation() == TRANSFORMATION_BLIND) { // .RestoreBlindPalettes
		mem[rBGPI] = BGPI_AUTOINC | 0;
		apply_pals(gb, GameState(gb).bg_pals(), rBGPD, 8);
		mem[rOBPI] = OBPI_AUTOINC | (3 * PAL_SIZE);
		apply_pals(gb, GameState(gb).ob_pals(3), rOBPD, 4);
	}
	zero(mem.invincible_counter(), mem.transformation(), mem.transformation_progress(), mem.sting_touch_state(),
		mem.touch_state(), mem.spike_reaction(), mem.is_intangible(), mem.auto_move_state(), mem.invisible_frame(),
		mem.swimming_direction_input());
	mem.transformation_duration() = 0;
}

} // namespace wl3::home
