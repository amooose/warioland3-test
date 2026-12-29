// The bosses' battles.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Bosses : public Storage {
public:
	using Storage::Storage;

	uint8_t &switch_state_updated() const { return field<uint8_t, 0>(wSwitchStateUpdated); }
	uint8_t &switch_state() const { return field<uint8_t, 0>(wSwitchState); }
	uint8_t &boss_state() const { return field<uint8_t, 0>(wBossState); }
	uint8_t &flame_block_cleared() const { return field<uint8_t, 1>(wFlameBlockCleared); }
	uint8_t &doll_boy_no_flashing_barrel() const { return field<uint8_t, 1>(wDollBoyNoFlashingBarrel); }
	uint8_t &doll_boy_remaining_parts() const { return field<uint8_t, 1>(wDollBoyRemainingParts); }
	uint8_t &num_lit_torches() const { return field<uint8_t, 1>(wNumLitTorches); }
	uint8_t &shoot_goals() const { return field<uint8_t, 1>(wShootGoals); }
	uint8_t &wario_goals() const { return field<uint8_t, 1>(wWarioGoals); }
	uint8_t &doll_boy_active_barrels() const { return field<uint8_t, 1>(wDollBoyActiveBarrels); }
	uint8_t &jamano_active_skulls() const { return field<uint8_t, 1>(wJamanoActiveSkulls); }
	uint8_t &muddee_ambush_state() const { return field<uint8_t, 1>(wMuddeeAmbushState); }
	uint8_t &shoot_can_turn_around() const { return field<uint8_t, 1>(wShootCanTurnAround); }
	uint8_t &wolfenboss_next_attack() const { return field<uint8_t, 1>(wWolfenbossNextAttack); }
	uint8_t &jamano_circling_skulls() const { return field<uint8_t, 1>(w1d147); }
	uint8_t &muddee_hit_state() const { return field<uint8_t, 1>(w1d147); }
	uint8_t &pesce_knocks() const { return field<uint8_t, 1>(w1d147); }
	uint8_t &scowler_flash_frames() const { return field<uint8_t, 1>(w1d147); }
	uint8_t &yellow_belly_hit() const { return field<uint8_t, 1>(w1d147); }
	uint8_t &doll_boy_fall_immediately_middle_barrel() const { return field<uint8_t, 1>(wDollBoyFallImmediatelyMiddleBarrel); }
	uint8_t &shoot_ball_state() const { return field<uint8_t, 1>(wShootBallState); }
	uint8_t &wolfenboss_igaguri_or_kuri_active() const { return field<uint8_t, 1>(wWolfenbossIgaguriOrKuriActive); }
	uint8_t &doll_boy_hammer_range() const { return field<uint8_t, 1>(wDollBoyHammerRange); }
	uint8_t &wolfenboss_remaining_hits() const { return field<uint8_t, 1>(wWolfenbossRemainingHits); }
	uint8_t &jamano_skulls_out() const { return field<uint8_t, 1>(w1d149); }
	uint8_t &wolfenboss_consecutive_spirals() const { return field<uint8_t, 1>(wWolfenbossConsecutiveSpirals); }
	uint8_t &effective_power_up() const { return field<uint8_t, 1>(wEffectivePowerUp); }
};

} // namespace wl3::state
