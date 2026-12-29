// The screen's scrolling and palettes.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Screen : public Storage {
public:
	using Storage::Storage;

	uint8_t &scy() const { return field<uint8_t, 0>(wSCY); }
	uint8_t &scx() const { return field<uint8_t, 0>(wSCX); }
	uint8_t &target_rgb() const { return field<uint8_t, 0>(wTargetRGB); }
	uint8_t &cur_rgb() const { return field<uint8_t, 0>(wCurRGB); }
	uint8_t &cur_red() const { return field<uint8_t, 0>(wCurRed); }
	uint8_t &cur_green() const { return field<uint8_t, 0>(wCurGreen); }
	uint8_t &cur_blue() const { return field<uint8_t, 0>(wCurBlue); }
	uint8_t &pal_fade_counter() const { return field<uint8_t, 0>(wPalFadeCounter); }
	uint8_t &fade_speed() const { return field<uint8_t, 0>(wFadeSpeed); }
	uint8_t &cutscene_wy() const { return field<uint8_t, 2>(wCutsceneWY); }
	uint8_t &cutscene_wx() const { return field<uint8_t, 2>(wCutsceneWX); }
	uint8_t &wy() const { return field<uint8_t, 2>(wWY); }
	uint8_t &wx() const { return field<uint8_t, 2>(wWX); }
	uint8_t &backup_bg_pals() const { return field<uint8_t, 3>(w3d280); }
	uint8_t &backup_scy() const { return field<uint8_t, 3>(w3d500); }
	uint8_t &backup_scx() const { return field<uint8_t, 3>(w3d501); }
	Little16 &scroll_word() const { return field<Little16, 0>(wSCY); } // the credits'
	// The buffers, from their n-th palette, line, cell...
	// the palettes to show: BG and objects'
	uint8_t *bg_pals(int pal = 0) const { return bytes<0>(wTempPals1 + pal * PAL_SIZE); }
	uint8_t *ob_pals(int pal = 0) const { return bytes<0>(wTempPals2 + pal * PAL_SIZE); }
	// the ones on the screen as they fade
	uint8_t *shown_bg_pals(int pal = 0) const { return bytes<0>(wTempBGPals + pal * PAL_SIZE); }
	uint8_t *shown_ob_pals(int pal = 0) const { return bytes<0>(wTempOBPals + pal * PAL_SIZE); }
};

} // namespace wl3::state
