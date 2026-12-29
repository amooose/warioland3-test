// The pause menu (src/engine/pause), as C++: the menu over the level
// (return, save, Action Help, back to the map) with the level's keys and
// treasures, and its state table.
//
// The save screens and saving (save.asm) are `SaveScreen`, the checksums
// and save validation `SaveData`.
#pragma once

#include "../menu_object.hpp"
#include "../routines.hpp"
#include "../data/named.hpp"

namespace wl3::pause {

// DrawLevelObjectsAfterLevelReturn: the level's objects, Wario and V-Blank
// function again
void draw_level(GB *gb);

void return_from_action_help(GB *gb); // ReturnToPauseMenuFromActionHelp

class PauseMenu {
public:
	explicit PauseMenu(GB *gb) : gb_(gb), mem_(gb, rom::PAUSE_MENU_STATE_TABLE_BANK), routines_(gb, rom::PAUSE_MENU_STATE_TABLE_BANK) {}

	void run_state(); // _PauseMenuStateTable
	void return_from_action_help(); // _ReturnToPauseMenuFromActionHelp
	void draw(MenuObject obj); // LoadPauseMenuSprite

private:
	MenuObject object(int n) const { return menu_object(gb_, n); }
	MenuObject cursor() const { return object(2); }

	// pause_menu_1.asm
	void init(); // InitPauseMenu
	void init_menu(); // InitPauseMenu_SkipBackupVRAM
	void show(MenuObject obj, uint8_t y, uint8_t x, uint8_t attributes, uint16_t frameset);
	void update(); // UpdatePauseMenu
	void exit(); // ExitPauseMenu

	// pause_menu_2.asm
	void print_music_coins(); // PrintNumberMusicCoins
	void handle_input(); // HandlePauseMenuInput
	// the cursor on an option (or, with select, chosen)
	void highlight(uint8_t selection, uint8_t y, uint8_t x, uint16_t frameset);
	void highlight_save();
	void highlight_action_help();
	void highlight_to_map();
	void highlight_return();
	void choose(uint16_t frameset, uint16_t sfx); // the cursor's chosen animation
	// by the transformation: owl, rail, vampire, or none
	uint16_t transformation_frameset(uint16_t owl, uint16_t rail, uint16_t vampire, uint16_t other) const;
	bool time_attack() const { return has_bit(state::Progress(gb_).game_mode_flags(), MODE_TIME_ATTACK_F); }

	// bank7d.asm
	void load_gfx(); // LoadPauseMenuGfx
	void draw_maps(); // Func_1f403f
	void draw_time(uint16_t coord, const Big16 &time);

	GB *gb_;
	Memory mem_;
	state::ActionHelp action_help_{gb_};
	state::Animation animation_{gb_};
	state::Game game_{gb_};
	state::Input input_{gb_};
	state::Progress progress_{gb_};
	state::Room room_{gb_};
	state::Sound sound_{gb_};
	state::Wario wario_{gb_};
	Display display_{gb_};
	Routines routines_;
};

// save.asm: the save screen, and writing the game or the level in progress
// to SRAM with checksums and backups.
class SaveScreen {
public:
	explicit SaveScreen(GB *gb) : gb_(gb), mem_(gb, rom::HANDLE_SAVE_COMPLETE_BOX_BANK), routines_(gb, rom::HANDLE_SAVE_COMPLETE_BOX_BANK) {}

	void init(bool backup); // InitSaveScreen, InitSaveScreenAndBackupVRAM
	void fill_bar(); // FillSaveScreenBar
	void save(); // Save
	void save_level(); // SaveLevel
	void handle_complete_box(); // HandleSaveCompleteBox
	void transition_after_save(); // TransitionAfterSave

private:
	void mark(uint8_t step);
	uint16_t write_check_values(uint16_t dest, const uint8_t (&values)[4]);
	uint16_t copy(Source src, uint16_t dest, uint8_t count); // returns the end
	uint16_t copy_treasures(uint16_t dest);
	void save_game_data(uint16_t dest);
	void save_level_data(uint16_t dest);
	uint16_t checksum(uint16_t sum, uint16_t dest);
	void write_sum(uint16_t dest, uint16_t sum);
	void write_echoes(uint8_t step, uint16_t echo1, uint16_t echo2, uint16_t sum);
	void switch_sram(uint8_t bank); // sramswitch
	void show_complete_box();
	void load_pals(); // LoadSaveScreenPals
	void load_gfx(); // LoadSaveScreenGfx
	void draw_box(uint16_t attrmap, uint16_t tilemap); // DrawSaveInProgressBox, DrawSaveCompleteBox

	GB *gb_;
	Memory mem_;
	state::Game game_{gb_};
	state::Input input_{gb_};
	state::Object object_{gb_};
	state::Progress progress_{gb_};
	state::Room room_{gb_};
	state::Save save_{gb_};
	state::Screen screen_{gb_};
	state::VBlank vblank_{gb_};
	Display display_{gb_};
	Routines routines_;
};

// checksum.asm and validate_save.asm: the save's checksums, and on boot
// checking the save and its backups, keeping the newest good copy.
// Checksums are 16-bit byte sums, stored high byte first.
class SaveData {
public:
	explicit SaveData(GB *gb) : gb_(gb), mem_(gb, rom::VALIDATE_SAVE_DATA_BANK) {}

	void validate(); // ValidateSaveData
	void increment_save_counter(); // IncrementSaveCounter
	uint16_t game_data_checksum(); // CalculateGameDataChecksum
	uint16_t wram_data_checksum(); // CalculateWRAMDataChecksum
	uint16_t backup_sram_checksum1(); // CalculateBackupSRAMChecksum1
	uint16_t backup_sram_checksum2(); // CalculateBackupSRAMChecksum2
	void back_up_sram(); // Func_1f14c6

private:
	// checksum.asm
	uint16_t sum(uint16_t sum, Source &from, uint16_t count);
	uint16_t sum_long(uint16_t sum, Source &from, uint16_t count);
	uint16_t level_data_checksum(Source from); // Func_1f0b5b
	uint16_t backup_sram_checksum(uint8_t bank, Source start, Source sram2);

	// validate_save.asm
	bool check_vals(uint16_t addr, const uint8_t (&vals)[4]) const; // CheckSaveVals1/2
	uint16_t game_data_checksum_at(Source from); // Func_1f0d60.CalculateChecksumAtHL
	void match_checksums(uint16_t sum, uint16_t echo1, uint16_t echo2); // .GetMatchingChecksum
	bool checksum_ok(uint16_t sum) const;
	void check(); // Func_1f0d60
	void restore(); // Func_1f1246
	void restore_game_data(Source src);
	void restore_wram(Source src);
	void restore_backup_sram();
	void copy_sram(uint8_t from, uint8_t to); // a whole SRAM bank
	void copy(Source src, Place dest, uint16_t count);

	void mark(uint8_t step);
	void clear_check_vals(uint16_t addr);
	void clear_save(uint8_t step, uint16_t addr);
	uint16_t read_sum(uint16_t addr) const;
	void write_sum(uint16_t addr, uint16_t sum);
	void write_sums(uint8_t step, const uint16_t (&dest)[3], uint16_t sum);
	void switch_sram(uint8_t bank); // sramswitch

	GB *gb_;
	Memory mem_;
	state::Game game_{gb_};
	state::Golf golf_{gb_};
	state::Object object_{gb_};
	state::Progress progress_{gb_};
	state::Save save_{gb_};
};

void validate_save_data(GB *gb); // ValidateSaveData, when the game starts

} // namespace wl3::pause
