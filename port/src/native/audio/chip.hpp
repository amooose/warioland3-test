// The sound chip: what the engine plays on. Its registers are the four
// channels' (rAUD1... to rAUD4...), the mix (rAUDTERM, rAUDVOL) and the wave
// channel's samples.
#pragma once

#include "../native.hpp"

namespace wl3::audio {

class SoundChip {
public:
	explicit SoundChip(GB *gb) : gb_(gb) {}
	Byte operator[](uint16_t reg) const { return Byte(gb_, reg); }

private:
	GB *gb_;
};

} // namespace wl3::audio
