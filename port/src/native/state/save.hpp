// Saving.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Save : public Storage {
public:
	using Storage::Storage;

	uint8_t &counter() const { return field<uint8_t, 0>(wSaveCounter); }
	uint8_t &level_time_attack_scores() const { return field<uint8_t, 0>(wLevelTimeAttackScores); }
	uint8_t &bar_step() const { return field<uint8_t, 0>(wcee4); }
	Big16 &checksum() const { return field<Big16, 0>(wChecksum); }
	uint8_t &good_save_copies() const { return field<uint8_t, 0>(wceee); }
	uint8_t &restored_save_copies() const { return field<uint8_t, 0>(wceef); }
	uint8_t &checksum_mismatches() const { return field<uint8_t, 0>(wChecksumMismatches); }
	uint8_t &check_step() const { return field<uint8_t, 0>(wcef1); }
	// the saved checksums to try after wChecksum
	Big16 &second_checksum() const { return field<Big16, 0>(wcee9); }
	Big16 &third_checksum() const { return field<Big16, 0>(wceeb); }
};

} // namespace wl3::state
