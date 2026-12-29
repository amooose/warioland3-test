// Where the game is: its state and what every state shares.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Game : public Storage {
public:
	using Storage::Storage;

	uint8_t &sram_bank() const { return field<uint8_t, 0>(wSRAMBank); }
	uint8_t &global_counter() const { return field<uint8_t, 0>(wGlobalCounter); }
	uint8_t &reset_disabled() const { return field<uint8_t, 0>(wResetDisabled); }
	uint8_t &state() const { return field<uint8_t, 0>(wState); }
	uint8_t &sub_state() const { return field<uint8_t, 0>(wSubState); }
	uint8_t &temp_ie() const { return field<uint8_t, 0>(wTempIE); }
	uint8_t &temp_bank() const { return field<uint8_t, 0>(wTempBank); }
	uint8_t &musical_coin_visual_counter() const { return field<uint8_t, 0>(wMusicalCoinVisualCounter); }
	uint8_t &unused_c186() const { return field<uint8_t, 0>(wUnused_c186); }
	uint8_t &rom_bank() const { return field<uint8_t, 0>(wROMBank); }
	uint8_t &pending_sub_state() const { return field<uint8_t, 0>(wPendingSubState); }
	uint8_t &transition_param() const { return field<uint8_t, 0>(wTransitionParam); }
	uint8_t &clear_tiles_queued() const { return field<uint8_t, 0>(wcee4); }
	uint8_t &timer() const { return field<uint8_t, 0>(wTimer); }
	uint8_t &num_music_boxes() const { return field<uint8_t, 0>(wNumMusicBoxes); }
	uint8_t &obj1_sub_state() const { return field<uint8_t, 1>(wObj1SubState); }
	uint8_t &got_sun_medallion() const { return field<uint8_t, 2>(wGotSunMedallion); }
	uint8_t &has_magnifying_glass() const { return field<uint8_t, 2>(wHasMagnifyingGlass); }
	uint8_t &pause_menu_selection() const { return field<uint8_t, 3>(wPauseMenuSelection); }
	uint8_t &clear_screen_wario_var() const { return field<uint8_t, 3>(wClearScreenWarioVar); }
	uint8_t &game_over_wario_var() const { return field<uint8_t, 3>(wGameOverWarioVar); }
	uint8_t &unused_fffd() const { return hram_field<uint8_t>(hUnused_fffd); }
	uint8_t &cgb() const { return hram_field<uint8_t>(hCGB); }
	Little16 &timer_word() const { return field<Little16, 0>(wTimer); } // where it counts in 16 bits
};

} // namespace wl3::state
