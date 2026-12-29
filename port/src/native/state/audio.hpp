// The sound engine.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Audio : public Storage {
public:
	using Storage::Storage;

	uint8_t &engine_flags() const { return field<uint8_t, 3>(wAudioEngineFlags); }
	uint8_t &bank_backup() const { return field<uint8_t, 3>(wAudioBankBackup); }
	Little16 &bank_callback() const { return field<Little16, 3>(wAudioBankCallback); }
	uint8_t &sfx_base_tempo() const { return field<uint8_t, 3>(wSFXBaseTempo); }
	uint8_t &sfx_tempo_mult() const { return field<uint8_t, 3>(wSFXTempoMult); }
	uint8_t &sfx_tempo() const { return field<uint8_t, 3>(wSFXTempo); }
	uint8_t &music_base_tempo() const { return field<uint8_t, 3>(wMusicBaseTempo); }
	uint8_t &music_tempo_mult() const { return field<uint8_t, 3>(wMusicTempoMult); }
	uint8_t &music_tempo() const { return field<uint8_t, 3>(wMusicTempo); }
	uint8_t &num_audio_channels() const { return field<uint8_t, 3>(wNumAudioChannels); }
	Little16 &cur_channel_ptr() const { return field<Little16, 3>(wCurChannelPtr); }
	uint8_t &num_tracks() const { return field<uint8_t, 3>(wNumTracks); }
	Little16 &cur_track_ptr() const { return field<Little16, 3>(wCurTrackPtr); }
	uint8_t &cur_sound_register() const { return field<uint8_t, 3>(wCurSoundRegister); }
	Little16 &cmd_ptr() const { return field<Little16, 3>(wAudioCmdPtr); }
	uint8_t &cur_channel_flags() const { return field<uint8_t, 3>(wCurChannelFlags); }
	uint8_t &frequency_drift_counter() const { return field<uint8_t, 3>(w3d01a); }
	Little16 &loaded_music() const { return field<Little16, 3>(wLoadedMusic); }
	uint8_t &cur_wave_sample() const { return field<uint8_t, 3>(wCurWaveSample); }
	uint8_t &vibrato_value() const { return field<uint8_t, 3>(wVibratoValue); }
	uint8_t &cmd_arg() const { return field<uint8_t, 3>(wAudioCmdArg); }
	uint8_t &music_fade_out_period() const { return field<uint8_t, 3>(wMusicFadeOutPeriod); }
	uint8_t &music_fade_out_timer() const { return field<uint8_t, 3>(wMusicFadeOutTimer); }
	uint8_t &music_fade_out_volume_mult() const { return field<uint8_t, 3>(wMusicFadeOutVolumeMult); }
	uint8_t &active_channels() const { return field<uint8_t, 3>(wActiveChannels); }
	uint8_t &music_channels_off() const { return field<uint8_t, 3>(w3d025); }
	uint8_t &sound_bank() const { return field<uint8_t, 3>(wSoundBank); }
	Little16 &cur_sound_id() const { return field<Little16, 3>(wCurSoundID); }
	uint8_t &sound_engine_param1() const { return field<uint8_t, 3>(wSoundEngineParam1); }
	uint8_t &temp_track_priority() const { return field<uint8_t, 3>(wTempTrackPriority); }
	uint8_t &sound_engine_param2() const { return field<uint8_t, 3>(wSoundEngineParam2); }
	uint8_t &temp_track_owner() const { return field<uint8_t, 3>(wTempTrackUnk02); }
	uint8_t &sound_engine_param3() const { return field<uint8_t, 3>(wSoundEngineParam3); }
	uint8_t &sound_engine_param4() const { return field<uint8_t, 3>(wSoundEngineParam4); }
	uint8_t &num_channels() const { return field<uint8_t, 3>(wNumChannels); }
	uint8_t &sound_priority() const { return field<uint8_t, 3>(wSoundPriority); }
	uint8_t &start_channel() const { return field<uint8_t, 3>(wStartChannel); }
	uint8_t &mod() const { return hram_field<uint8_t>(hffac); }
	// how far the SFX and the music are to their next beat
	Little16 &sfx_beat() const { return field<Little16, 3>(w3d008); }
	Little16 &music_beat() const { return field<Little16, 3>(w3d00d); }
};

} // namespace wl3::state
