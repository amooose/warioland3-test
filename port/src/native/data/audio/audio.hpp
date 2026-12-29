// Where the ROM has the data audio uses.
#pragma once

#include "../named.hpp"

namespace wl3::audio {

constexpr uint8_t AUDIO_ENGINE_BANK = BANK__InitAudio;      // BANK("Audio Engine")
// What says a deferred update is waiting: the address the original resumes
// it from
constexpr uint16_t UPDATE_AUDIO_CALLBACK = ADDR_AudioFunc_UpdateAudio + 3;

} // namespace wl3::audio
