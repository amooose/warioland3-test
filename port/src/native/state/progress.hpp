// What the player has done and collected.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Progress : public Storage {
public:
	using Storage::Storage;

	uint8_t &time_attack_result() const { return field<uint8_t, 0>(wTimeAttackResult); }
	uint8_t &all_musical_coins_level() const { return field<uint8_t, 0>(wAllMusicalCoinsLevel); }
	Big16 &num_coins() const { return field<Big16, 0>(wNumCoins); }
	uint8_t &level() const { return field<uint8_t, 0>(wLevel); }
	Big16 &num_collected_treasures() const { return field<Big16, 0>(wNumCollectedTreasures); }
	uint8_t &day_night() const { return field<uint8_t, 0>(wDayNight); }
	uint8_t &power_up_level() const { return field<uint8_t, 0>(wPowerUpLevel); }
	uint8_t &game_mode_flags() const { return field<uint8_t, 0>(wGameModeFlags); }
	uint8_t &language() const { return field<uint8_t, 0>(wLanguage); }
	uint8_t &key_and_treasure_flags() const { return field<uint8_t, 0>(wKeyAndTreasureFlags); }
	uint8_t &num_musical_coins() const { return field<uint8_t, 0>(wNumMusicalCoins); }
	uint8_t &is_minigame_cleared() const { return field<uint8_t, 0>(wIsMinigameCleared); }
	uint8_t &level_end_screen() const { return field<uint8_t, 0>(wLevelEndScreen); }
	uint8_t &next_treasure() const { return field<uint8_t, 2>(wNextTreasure); }
	uint8_t &ow_level() const { return field<uint8_t, 2>(wOWLevel); }
	uint8_t &is_night() const { return field<uint8_t, 2>(w2d011); }
	uint8_t &event_with_cutscene() const { return field<uint8_t, 2>(wEventWithCutscene); }
	uint8_t &cur_event() const { return field<uint8_t, 2>(wCurEvent); }
	uint8_t &crayon_flags() const { return field<uint8_t, 2>(wCrayonFlags); }
	uint8_t &event_status() const { return field<uint8_t, 2>(w2d065); }
	uint8_t &time_attack_score_hi() const { return field<uint8_t, 2>(w2d0ee); }
	uint8_t &time_attack_score_lo() const { return field<uint8_t, 2>(w2d0ef); }
	uint8_t &is_next_objective_the_temple() const { return field<uint8_t, 2>(wIsNextObjectiveTheTemple); }
	uint8_t &event_treasure3() const { return field<uint8_t, 2>(w2dffd); }
	uint8_t &event_treasure2() const { return field<uint8_t, 2>(w2dffe); }
	uint8_t &event_treasure1() const { return field<uint8_t, 2>(w2dfff); }
	uint8_t &flagged_level() const { return hram_field<uint8_t>(hffa0); }
	Big16 &level_time_word() const { return field<Big16, 0>(wLevelTime); } // minutes and seconds
	Big16 &shown_best_time() const { return field<Big16, BANK_w3d511>(w3d511); }
	// The n-th of an array's
	uint8_t &level_time() const { return field<uint8_t, 0>(wLevelTime); }
	uint8_t &level_time(int n) const { return field<uint8_t, 0>(static_cast<uint16_t>(wLevelTime + n)); } // minutes, seconds, frames
	// what the save keeps: treasures by bit, best times, coins by level's bit
	uint8_t &treasures_collected() const { return field<uint8_t, BANK_wTreasuresCollected>(wTreasuresCollected); }
	uint8_t &treasures_collected(int n) const { return *bytes<BANK_wTreasuresCollected>(wTreasuresCollected + n); }
	uint8_t &musical_coin_flags() const { return field<uint8_t, 0>(wMusicalCoinFlags); }
	uint8_t &musical_coin_flags(int n) const { return *bytes<BANK_wMusicalCoinFlags>(wMusicalCoinFlags + n); }
	Big16 &best_time(int level) const { return field<Big16, BANK_wLevelTimeAttackScores>(static_cast<uint16_t>(wLevelTimeAttackScores + level * 2)); }
};

} // namespace wl3::state
