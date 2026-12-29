// The map's palettes and fades.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class MapPals : public Storage {
public:
	using Storage::Storage;

	uint8_t &transition_state() const { return field<uint8_t, 2>(wOWPalTransitionState); }
	uint8_t &transition_counter() const { return field<uint8_t, 2>(wOWPalTransitionCounter); }
	uint8_t &config1() const { return field<uint8_t, 2>(wPalConfig1); }
	uint8_t &config1_register() const { return field<uint8_t, 2>(wPalConfig1Register); }
	uint8_t &config1_total_steps() const { return field<uint8_t, 2>(wPalConfig1TotalSteps); }
	uint8_t &config2() const { return field<uint8_t, 2>(wPalConfig2); }
	uint8_t &config2_register() const { return field<uint8_t, 2>(wPalConfig2Register); }
	uint8_t &config2_total_steps() const { return field<uint8_t, 2>(wPalConfig2TotalSteps); }
	uint8_t &config_to_fade() const { return field<uint8_t, 2>(wPalConfigToFade); }
	uint8_t &fade_repeat() const { return field<uint8_t, 2>(wPalFadeRepeat); }
	uint8_t &cur_pal_total_steps() const { return field<uint8_t, 2>(wCurPalTotalSteps); }
	uint8_t &colour_fade_diff() const { return field<uint8_t, 2>(wColourFadeDiff); }
	uint8_t &colour_fade_accumulator() const { return field<uint8_t, 2>(wColourFadeAccumulator); }
	uint8_t &day_night_transistion_steps() const { return field<uint8_t, 2>(wDayNightTransistionSteps); }
	uint8_t &fading_colours() const { return field<uint8_t, 2>(w2d807); }
	uint8_t &colour_fade_step() const { return field<uint8_t, 2>(wColourFadeStep); }
	uint8_t &transition_delay() const { return field<uint8_t, 2>(w2d809); }

	PalConfig at(uint16_t base) const; // wPalConfig1 or 2
	PalConfig bg() const; // the BG palettes to load or fade
	PalConfig objects() const; // the objects'
};

} // namespace wl3::state
