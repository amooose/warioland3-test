// Wario's walking and getting hurt (src/home/wario_mechanics1.asm); see
// wario.hpp.
#include "wario.hpp"

#include "../routines.hpp"
#include "floor_transition.hpp"
#include "memory.hpp"
#include "pals.hpp"
#include "system.hpp"
#include "../level/wario/transitions.hpp"
#include "../data/named.hpp"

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
	const state::Wario wario(gb);
	uint8_t table = wario.jump_vel_table();
	if (table < JUMP_VEL_KNOCK_BACK || table > JUMP_VEL_BOUNCY_HIGH_JUMP)
		return;
	uint8_t index = wario.jump_vel_index();
	auto vel = static_cast<int8_t>(mem[static_cast<uint16_t>(tables[table - 1] + index)]);
	if (vel < 0) { // rising
		move_wario_y(gb, vel);
		wario.jump_vel_index() = static_cast<uint8_t>(index + 1);
		return;
	}
	wario.do_full_jump() = FALSE;
	move_wario_y(gb, vel);
	index = static_cast<uint8_t>(index + 1);
	wario.jump_vel_index() = index < MAX_JUMP_VEL_INDEX ? index : MAX_JUMP_VEL_INDEX;
}

namespace {

// ApplyWalkVelocity: from $1b, wWalkVelIndex goes back to $18
uint8_t walk_velocity(GB *gb)
{
	const state::Wario wario(gb);
	uint8_t index = wario.walk_vel_index();
	uint8_t vel = rom::WALK_VEL_TABLE.at(gb)[index];
	wario.walk_vel_index() = index == 0x1b ? (index & 0xfc) : static_cast<uint8_t>(index + 1);
	return vel;
}

// ApplySlopedWalkVelocity: walking up a slope, back to 4 from 8
uint8_t sloped_walk_velocity(GB *gb)
{
	const state::Wario wario(gb);
	if (wario.walk_vel_index() >= 0x08)
		wario.walk_vel_index() = 0x04;
	return walk_velocity(gb);
}

} // namespace

uint8_t apply_walk_velocity(GB *gb, bool right)
{
	const state::Wario wario(gb);
	bool facing_right = wario.direction() != DIRECTION_LEFT;
	if (facing_right != right) { // turning: from a standstill
		wario.walk_vel_index() = 0;
		return walk_velocity(gb);
	}
	if (wario.slope_interaction() >> (right ? RIGHT_SLOPE_F : LEFT_SLOPE_F) & 1)
		return sloped_walk_velocity(gb);
	return walk_velocity(gb);
}

void trigger_floor_transition(GB *gb, bool update_y)
{
	const state::Wario wario(gb);
	const state::Blocks blocks(gb);
	if (update_y) { // update_pos_y
		wario.y() = blocks.pos_y();
	}
	handle_floor_transition(gb);
}

static void back_to_normal(GB *gb)
{
	const state::Wario wario(gb);
	update_level_music(gb);
	set_wario_pal(gb, rom::WARIO_DEFAULT_PAL.addr);
	level::wario::go(gb, wario.jump_vel_table() ? level::wario::FALL : level::wario::STAND);
	play_sfx(gb, SFX_RECOVERY); // PlayRecoverySFX
}

void recover_from_transformation(GB *gb, bool invincible)
{
	const state::Wario wario(gb);
	clear_transformation_values(gb);
	if (invincible)
		wario.invincible_counter() = 0x10;
	back_to_normal(gb);
}

} // namespace wl3::home
