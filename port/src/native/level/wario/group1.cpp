// Wario's states, the first group (src/engine/level/wario_states_1.asm),
// as himself: which class updates each state, the update every frame that
// leads to all four groups, and the original's routines by name, for the
// callers elsewhere and for the tests.
#include "../frame.hpp"
#include "attacking.hpp"
#include "crouching.hpp"
#include "entering.hpp"
#include "holding.hpp"
#include "hurt.hpp"
#include "in_air.hpp"
#include "on_foot.hpp"
#include "rolling.hpp"
#include "swimming.hpp"

namespace wl3::level {

using namespace wario;

namespace {

void update_wario_states_group1(GB *gb, uint8_t state)
{
	switch (state) {
	case WST_IDLING: OnFoot(gb).update_standing(); return;
	case WST_WALKING: OnFoot(gb).update_walking(); return;
	case WST_TURNING: OnFoot(gb).update_turning(); return;

	case WST_AIRBORNE: InAir(gb).update(); return;
	case WST_LANDING: InAir(gb).update_landing(); return;
	case WST_SMASH_ATTACKING: InAir(gb).update_smashing(); return;

	case WST_ATTACKING: Attacking(gb).update(); return;
	case WST_ATTACKING_AIRBORNE: Attacking(gb).update_airborne(); return;

	case WST_CROUCHING: Crouching(gb).update(); return;
	case WST_CROUCH_WALKING: Crouching(gb).update_walking(); return;
	case WST_CROUCH_AIRBORNE: Crouching(gb).update_airborne(); return;
	case WST_CROUCH_SLIDING: Crouching(gb).update_sliding(); return;

	case WST_SLIDING: Rolling(gb).update_sliding(); return;
	case WST_ROLLING: Rolling(gb).update(); return;
	case WST_ROLLING_AIRBORNE: Rolling(gb).update_airborne(); return;

	case WST_DIVING: Swimming(gb).update_diving(); return;
	case WST_SUBMERGED: Swimming(gb).update_submerged(); return;
	case WST_WATER_SURFACE_IDLING: Swimming(gb).update_on_surface(); return;
	case WST_WATER_SURFACE_MOVING: Swimming(gb).update_moving_on_surface(); return;
	case WST_TRYING_SUBMERGE: Swimming(gb).update_trying_to_submerge(); return;
	case WST_UNDERWATER_THRUSTING: Swimming(gb).update_thrusting(); return;
	case WST_SWIM_KNOCK_BACK: Swimming(gb).update_knock_back(); return;
	case WST_WATER_STUNG: Swimming(gb).update_stung(); return;

	case WST_PICKING_UP: Holding(gb).update_picking_up(); return;
	case WST_GRAB_IDLING: Holding(gb).update_standing(); return;
	case WST_GRAB_WALKING: Holding(gb).update_walking(); return;
	case WST_GRAB_AIRBORNE: Holding(gb).update_airborne(); return;
	case WST_GRAB_SMASH_ATTACKING: Holding(gb).update_smashing(); return;
	case WST_THROW_CHARGING: Holding(gb).update_charging(); return;
	case WST_THROW_FULLY_CHARGED: Holding(gb).update_charged(); return;
	case WST_THROWING: Holding(gb).update_throwing(); return;
	case WST_THROWING_AIRBORNE: Holding(gb).update_throwing_airborne(); return;

	case WST_BUMPING: Hurt(gb).update_bumping(); return;
	case WST_ENEMY_BUMPING: Hurt(gb).update_bumping_enemy(); return;
	case WST_STUNG: Hurt(gb).update_stung(); return;
	case WST_STUNG_RECOVERY: Hurt(gb).update_recovering_from_sting(); return;
	case WST_PICKED_UP: Hurt(gb).update_picked_up(); return;
	case WST_GROUND_SHAKE_STUNNED: Hurt(gb).update_stunned(); return;

	case WST_ENTERING_DOOR: Entering(gb).update_door(); return;
	case WST_PIPE_GOING_DOWN: Entering(gb).update_pipe_down(); return;
	case WST_PIPE_GOING_UP: Entering(gb).update_pipe_up(); return;
	}
	if (state <= WST_TELEPORTING) // the unused states
		home::reset(gb);
	else if (gb->test.active) // the asm jumps through whatever follows its table
		gb->test.unrealistic = true;
}

} // namespace

void update_wario_states(GB *gb)
{
	Memory mem(gb);
	if (mem.coin_cooldown())
		mem.coin_cooldown() = static_cast<uint8_t>(mem.coin_cooldown() - 1);
	Hurt(gb).update_ground_shake();
	Hurt(gb).update_invincibility();

	const uint8_t state = mem.wario_state();
	Routines routines(gb);
	if (state < WARIO_STATES_GROUP_1)
		update_wario_states_group1(gb, state);
	else if (state < WARIO_STATES_GROUP_2)
		routines.in_bank(BANK_UpdateWarioStates_Group2, ADDR_UpdateWarioStates_Group2,
			[&] { update_wario_states_group2(gb); });
	else if (state < WARIO_STATES_GROUP_3)
		routines.in_bank(BANK_UpdateWarioStates_Group3, ADDR_UpdateWarioStates_Group3,
			[&] { update_wario_states_group3(gb); });
	else
		routines.in_bank(BANK_UpdateWarioStates_Group4, ADDR_UpdateWarioStates_Group4,
			[&] { update_wario_states_group4(gb); });
}

} // namespace wl3::level
