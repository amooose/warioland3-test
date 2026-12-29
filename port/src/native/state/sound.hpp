// The sound asked for.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Sound : public Storage {
public:
	using Storage::Storage;

	uint8_t &sound_muted() const { return field<uint8_t, 0>(wSoundMuted); }
	uint8_t &sfx_loop_counter() const { return field<uint8_t, 0>(wSFXLoopCounter); }
	uint8_t &sfx_timer() const { return field<uint8_t, 3>(wSFXTimer); }
	Big16 &music_id_backup() const { return hram_field<Big16>(hMusicIDBackup); }
	Big16 &sfx() const { return hram_field<Big16>(hSFXID); }
	Big16 &music() const { return hram_field<Big16>(hMusicID); }
};

} // namespace wl3::state
