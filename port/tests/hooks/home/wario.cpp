// The tests' entry points into home/wario.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/wario.cpp"
#include "flags.hpp"
#include "hook.hpp"

using namespace wl3::home;
namespace flags = wl3::flags;

namespace {

// a = the position's new high byte, f from its adc / sbc 0
void moved_regs(GB *gb, uint16_t pos, uint8_t hi, uint8_t lo, bool down)
{
	uint8_t b = gb->cpu.b;
	if (down) {
		bool carry = lo + b > 0xff;
		gb->cpu.a = static_cast<uint8_t>(hi + carry);
		gb->cpu.f = flags::add(hi, 0, carry);
	} else {
		bool borrow = lo < b;
		gb->cpu.a = static_cast<uint8_t>(hi - borrow);
		gb->cpu.f = flags::sub(hi, 0, borrow);
	}
	(void)pos;
}

// b = how far; right and down add, left and up subtract
void move_hook(GB *gb, uint16_t pos, bool add, bool camera)
{
	wl3::Memory mem(gb);
	uint8_t hi = mem.word_be(pos).hi(), lo = mem.word_be(pos).lo();
	int delta = add ? gb->cpu.b : -gb->cpu.b;
	if (pos == wWarioXPos)
		move_wario_x(gb, delta);
	else
		move_wario_y(gb, delta, camera);
	moved_regs(gb, pos, hi, lo, add);
}

} // namespace

PORT_EX(MoveWarioRight, 0, 0) { move_hook(gb, wWarioXPos, true, true); }
PORT_EX(MoveWarioLeft, 0, 0) { move_hook(gb, wWarioXPos, false, true); }
PORT_EX(MoveWarioDown, 0, 0) { move_hook(gb, wWarioYPos, true, true); }
PORT_EX(MoveWarioUp, 0, 0) { move_hook(gb, wWarioYPos, false, true); }
PORT_EX(MoveWarioDown_WithoutCameraOffset, 0, 0) { move_hook(gb, wWarioYPos, true, false); }
PORT_EX(MoveWarioUp_WithoutCameraOffset, 0, 0) { move_hook(gb, wWarioYPos, false, false); }

PORT_EX(ClearParticles, 0, 0)
{
	clear_particles(gb);
	SET_HL(gb, wParticles + PARTICLE_STRUCT_LENGTH * MAX_NUM_PARTICLES + 2);
	gb->cpu.b = 0;
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z | FLAG_N; // the fill's dec b, after xor a
}

// b = the frames
PORT_EX(DoGroundShake, 0, 0)
{
	uint8_t counter = wl3::state::Camera(gb).ground_shake_counter();
	do_ground_shake(gb, gb->cpu.b);
	gb->cpu.a = counter;
	gb->cpu.f = flags::and_(counter);
	if (!counter) {
		gb->cpu.a = 0;
		gb->cpu.f = FLAG_Z; // xor a
	}
}

PORT_EX(OpenActionHelp, 0, 0)
{
	open_action_help(gb);
	gb->cpu.a = ST_ACTION_HELP;
	SET_HL(gb, wState + 1); // wSubState
}

// a and f from the cap's cp (then the cap, if it applied)
PORT_EX(Func_1762, 0, 0)
{
	const wl3::state::Wario wario(gb);
	wl3::Memory mem(gb);
	uint8_t walk = wario.walk_vel_index();
	bool fall = wario.jump_vel_index() >= FALLING_JUMP_VEL_INDEX;
	cap_walk_vel(gb);
	gb->cpu.f = flags::cp(walk, fall ? 0x08 : 0x10);
	gb->cpu.a = wario.walk_vel_index();
}

// after Blind, the palette copies' hl, b and c
PORT_EX(ClearTransformationValues, 0, 0)
{
	bool blind = wl3::state::Wario(gb).transformation() == TRANSFORMATION_BLIND;
	clear_transformation_values(gb);
	if (blind) {
		SET_HL(gb, wTempPals2 + 3 * PAL_SIZE + 4 * PAL_SIZE);
		gb->cpu.b = 0;
		gb->cpu.c = static_cast<uint8_t>(rOBPD);
	}
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z; // xor a
}
