// The credits.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Credits : public Storage {
public:
	using Storage::Storage;

	uint8_t &page() const { return field<uint8_t, 0>(wCreditsPage); }
	uint8_t &text_buffer() const { return field<uint8_t, 0>(wCreditsTextBuffer); }
	uint8_t &text_pals() const { return field<uint8_t, 0>(wCreditsTextPals); }
	uint8_t &music_box_var() const { return field<uint8_t, 3>(wCreditsMusicBoxVar); }
	Big16 &music_box_oam_ptr() const { return field<Big16, 3>(wCreditsMusicBoxOAMPtr); }
	uint8_t &music_box_animation_ended() const { return field<uint8_t, 3>(wCreditsMusicBoxAnimationEnded); }
	uint8_t &music_box_oam_bank() const { return field<uint8_t, 3>(wCreditsMusicBoxOAMBank); }
	// the credits': the next line's text, palettes and place
	Big16 &next_text() const { return field<Big16, 0>(wCreditsTextPtr); }
	Big16 &next_pals() const { return field<Big16, 0>(wCreditsPalsMapPtr); }
	Big16 &next_row() const { return field<Big16, 0>(wCreditsBGMapPtr); }
};

} // namespace wl3::state
