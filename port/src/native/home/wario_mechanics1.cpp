// Wario's walking and getting hurt (src/home/wario_mechanics1.asm); see
// wario.hpp.
#include "wario.hpp"

#include "../routines.hpp"
#include "floor_transition.hpp"
#include "memory.hpp"
#include "pals.hpp"
#include "system.hpp"
#include "../level/wario/transitions.hpp"

namespace wl3::home {

void apply_jump_velocity(GB *gb)
{
	static const uint16_t tables[] = {
		ADDR_JumpVelTable_KnockBack,      // JUMP_VEL_KNOCK_BACK
		ADDR_JumpVelTable_Normal,         // JUMP_VEL_NORMAL
		ADDR_JumpVelTable_HighJump,       // JUMP_VEL_HIGH_JUMP
		ADDR_JumpVelTable_BouncyJump,     // JUMP_VEL_BOUNCY_JUMP
		ADDR_JumpVelTable_BouncyHighJump, // JUMP_VEL_BOUNCY_HIGH_JUMP
	};
	Memory mem(gb);
	uint8_t table = mem.jump_vel_table();
	if (table < JUMP_VEL_KNOCK_BACK || table > JUMP_VEL_BOUNCY_HIGH_JUMP)
		return;
	uint8_t index = mem.jump_vel_index();
	auto vel = static_cast<int8_t>(mem[static_cast<uint16_t>(tables[table - 1] + index)]);
	if (vel < 0) { // rising
		move_wario_y(gb, vel);
		mem.jump_vel_index() = static_cast<uint8_t>(index + 1);
		return;
	}
	mem.do_full_jump() = FALSE;
	move_wario_y(gb, vel);
	index = static_cast<uint8_t>(index + 1);
	mem.jump_vel_index() = index < MAX_JUMP_VEL_INDEX ? index : MAX_JUMP_VEL_INDEX;
}

namespace {

// ApplyWalkVelocity: from $1b, wWalkVelIndex goes back to $18
uint8_t walk_velocity(Memory mem)
{
	uint8_t index = mem.walk_vel_index();
	uint8_t vel = ROM(mem.gb(), WalkVelTable)[index];
	mem.walk_vel_index() = index == 0x1b ? (index & 0xfc) : static_cast<uint8_t>(index + 1);
	return vel;
}

// ApplySlopedWalkVelocity: walking up a slope, back to 4 from 8
uint8_t sloped_walk_velocity(Memory mem)
{
	if (mem.walk_vel_index() >= 0x08)
		mem.walk_vel_index() = 0x04;
	return walk_velocity(mem);
}

} // namespace

uint8_t apply_walk_velocity(GB *gb, bool right)
{
	Memory mem(gb);
	bool facing_right = mem.direction() != DIRECTION_LEFT;
	if (facing_right != right) { // turning: from a standstill
		mem.walk_vel_index() = 0;
		return walk_velocity(mem);
	}
	if (mem.wario_slope_interaction() >> (right ? RIGHT_SLOPE_F : LEFT_SLOPE_F) & 1)
		return sloped_walk_velocity(mem);
	return walk_velocity(mem);
}

void trigger_floor_transition(GB *gb, bool update_y)
{
	Memory mem(gb);
	if (update_y) { // update_pos_y
		mem.wario_y() = mem.pos_y();
	}
	handle_floor_transition(gb);
}

static void back_to_normal(GB *gb)
{
	Memory mem(gb);
	update_level_music(gb);
	set_wario_pal(gb, ADDR_WarioDefaultPal);
	level::wario::go(gb, mem.jump_vel_table() ? level::wario::FALL : level::wario::STAND);
	play_sfx(mem, SFX_RECOVERY); // PlayRecoverySFX
}

void recover_from_transformation(GB *gb, bool invincible)
{
	Memory mem(gb);
	clear_transformation_values(gb);
	if (invincible)
		mem.invincible_counter() = 0x10;
	back_to_normal(gb);
}

} // namespace wl3::home
