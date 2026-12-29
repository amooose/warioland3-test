// The save screen and saving (src/engine/pause/save/save.asm); see
// pause.hpp.
#include "pause.hpp"
#include "../home/vblank_routines.hpp"
#include "../data/pause/save.hpp"

namespace wl3::pause {

namespace {

constexpr uint8_t PROGRESS_WRAM_SIZE = 0x5b;
constexpr uint8_t PROGRESS_AND_LEVEL_WRAM_SIZE = 0xca; // with "Level WRAM"
constexpr uint16_t LEVEL_OBJECTS_WRAM_SIZE = 0x14a;
constexpr uint8_t LEVEL_OBJECTS_WRAM_BANK = 0x01;
constexpr uint8_t TREASURES_SIZE = static_cast<uint8_t>((wOWLevel - wTreasuresCollected) + 2);

// the V-Blank functions' .Func and their sizes

} // namespace

void SaveScreen::handle_complete_box()
{
	if (!has_bit(input_.pressed(), B_PAD_A)) {
		if (--game_.timer_word().lo())
			return;
		if (--game_.timer_word().hi())
			return;
	}
	game_.timer_word().lo() = 0;
	game_.timer_word().hi() = 0;
	++game_.sub_state();
}

// The progress bar fills, a tile every 4 frames (the V-Blank function
// draws it).
void SaveScreen::fill_bar()
{
	if (++game_.timer() < 0x04)
		return;
	game_.timer() = 0;
	uint8_t step = static_cast<uint8_t>(save_.bar_step() + 1);
	if (step != 0x0a) {
		save_.bar_step() = static_cast<uint8_t>(step | (1 << 7));
		++vblank_.queued_tile(0).at.lo();
		return;
	}
	save_.bar_step() = 0;
	++game_.sub_state();
}

void SaveScreen::transition_after_save()
{
	uint8_t state;
	switch (game_.transition_param()) {
	case TRANSITION_EPILOGUE_NOT_PERFECT:
	case TRANSITION_EPILOGUE_PERFECT:
		state = ST_CREDITS;
		break;
	case TRANSITION_GAME_OVER:
		state = ST_GAME_OVER;
		break;
	default: // back to the map
		routines_.disable_lcd();
		routines_.load_backup_vram();
		game_.reset_disabled() = 0;
		display_.show(LCDC_ON | LCDC_WIN_9C00 | LCDC_WIN_ON | LCDC_OBJ_16 | LCDC_OBJ_ON | LCDC_BG_ON);
		game_.state() = ST_OVERWORLD;
		game_.sub_state() = game_.pending_sub_state();
		return;
	}
	game_.reset_disabled() = 0;
	game_.state() = state;
	game_.sub_state() = 0;
}

// The "save in progress" box; with backup, the level's VRAM is kept first.
void SaveScreen::init(bool backup)
{
	game_.reset_disabled() = TRUE;
	routines_.disable_lcd();
	if (backup) {
		routines_.save_backup_vram();
		home::clear_bg_map1(gb_);
	}
	routines_.clear_virtual_oam();
	load_pals();
	load_gfx();
	draw_box(rom::SAVE_IN_PROGRESS_BOX_ATTRMAP.addr, rom::SAVE_IN_PROGRESS_BOX_TILEMAP);
	VBLANK_SAVE_SCREEN.install(gb_);
	display_.scroll_to(0, 0);
	screen_.pal_fade_counter() = 0;
	save_.bar_step() = 0;
	game_.timer() = 0;
	// the progress bar's first tile
	vblank_.queued_tile(0).at = v0BGMap0 + 0x164;
	display_.show(LCDC_DEFAULT);
	++game_.sub_state();
}

// The save step markers, the same in three places of SRAM.
void SaveScreen::mark(uint8_t step)
{
	mem_[s0a790] = step;
	mem_[s0a7e0] = step;
	mem_[s0afa0] = step;
}

// The four check values at dest (stepping within its 256 bytes); returns
// where the data goes after them.
uint16_t SaveScreen::write_check_values(uint16_t dest, const uint8_t (&values)[4])
{
	for (uint8_t value : values) {
		mem_[dest] = value;
		dest = static_cast<uint16_t>((dest & 0xff00) | static_cast<uint8_t>(dest + 1));
	}
	return dest;
}

uint16_t SaveScreen::copy(Source src, uint16_t dest, uint8_t count)
{
	routines_.copy(src, dest, count);
	return static_cast<uint16_t>(dest + count);
}

// the treasures and level data (WRAM2), after the rest
uint16_t SaveScreen::copy_treasures(uint16_t dest)
{
	dest = copy(&progress_.treasures_collected(), dest, TREASURES_SIZE);
	return dest;
}

void SaveScreen::save_game_data(uint16_t dest)
{
	static constexpr uint8_t CHECK_VALUES[4] = {CHECKVAL1_1, CHECKVAL1_2, CHECKVAL1_3, CHECKVAL1_4};
	dest = write_check_values(dest, CHECK_VALUES);
	dest = copy(&save_.counter(), dest, PROGRESS_WRAM_SIZE);
	copy_treasures(dest);
}

void SaveScreen::save_level_data(uint16_t dest)
{
	static constexpr uint8_t CHECK_VALUES[4] = {CHECKVAL2_1, CHECKVAL2_2, CHECKVAL2_3, CHECKVAL2_4};
	dest = write_check_values(dest, CHECK_VALUES);
	dest = copy(&save_.counter(), dest, PROGRESS_AND_LEVEL_WRAM_SIZE);
	dest = copy_treasures(dest);
	home::copy(gb_, &object_.objects(), dest, LEVEL_OBJECTS_WRAM_SIZE);
}

// a checksum, at dest and in wChecksum
uint16_t SaveScreen::checksum(uint16_t sum, uint16_t dest)
{
	write_sum(dest, sum);
	save_.checksum() = sum;
	return sum;
}

void SaveScreen::write_sum(uint16_t dest, uint16_t sum)
{
	mem_.word_be(dest) = sum;
}

// the checksum's two echoes, each after its step marker
void SaveScreen::write_echoes(uint8_t step, uint16_t echo1, uint16_t echo2, uint16_t sum)
{
	mark(step);
	write_sum(echo1, sum);
	mark(static_cast<uint8_t>(step + 1));
	write_sum(echo2, sum);
}

void SaveScreen::switch_sram(uint8_t bank)
{
	home::use_sram(gb_, bank);
}

// the "save complete" box, LCD on
void SaveScreen::show_complete_box()
{
	VBLANK_SAVING.install(gb_);
	load_pals();
	draw_box(rom::SAVE_COMPLETE_BOX_ATTRMAP, rom::SAVE_COMPLETE_BOX_TILEMAP);
}

// ---- bank7d.asm: the save screen's graphics ----

void SaveScreen::load_pals() // LoadSaveScreenPals
{
	routines_.load_bg_pals(pals::LOAD.at(gb_));
	routines_.load_ob_pals(pals::LOAD.at(gb_));
}

void SaveScreen::load_gfx() // LoadSaveScreenGfx
{
	display_.use_vram(0);
	routines_.decompress(rom::SAVE_BOX_GFX.at(gb_), v0Tiles0);
	game_.temp_bank() = rom::WARIO_SLEEP_GFX.bank;
	routines_.far_copy(rom::WARIO_SLEEP_GFX.addr, v0Tiles0, 0x800); // FarCopyHLToDE_BC
}

// DrawSaveInProgressBox, DrawSaveCompleteBox
void SaveScreen::draw_box(uint16_t attrmap, uint16_t tilemap)
{
	display_.use_vram(BANK_v1Tiles0); // BANK("VRAM1")
	// both boxes' maps are in one bank
	routines_.decompress(RomPtr(gb_, rom::SAVE_IN_PROGRESS_BOX_ATTRMAP.bank, attrmap), v0BGMap0);
	display_.use_vram(0);
	routines_.decompress(RomPtr(gb_, rom::SAVE_IN_PROGRESS_BOX_ATTRMAP.bank, tilemap), v0BGMap0);
}

// The game's progress, in SRAM and its backup, each with its checksum.
void SaveScreen::save()
{
	routines_.disable_lcd();
	SaveData(gb_).increment_save_counter();
	uint8_t sram_bank = game_.sram_bank();
	switch_sram(0);
	mark(0x10);
	save_game_data(sCheckVals);
	mark(0x11);
	uint16_t sum = checksum(SaveData(gb_).game_data_checksum(), sGameDataChecksum);
	write_echoes(0x12, sGameDataChecksumEcho1, sGameDataChecksumEcho2, sum);
	mark(0x20);
	save_game_data(sBackupCheckVals);
	mark(0x21);
	sum = static_cast<uint16_t>(save_.checksum());
	write_sum(sBackupGameDataChecksum, sum);
	write_echoes(0x22, sBackupGameDataChecksumEcho1, sBackupGameDataChecksumEcho2, sum);
	mark(0);
	switch_sram(sram_bank);

	show_complete_box();
	game_.timer_word().lo() = 0;
	game_.timer_word().hi() = static_cast<uint8_t>(512 >> 8);
	display_.show(LCDC_DEFAULT);
	++game_.sub_state();
}

// The level in progress, in SRAM and three backups, each with its
// checksum.
void SaveScreen::save_level()
{
	routines_.disable_lcd();
	routines_.copy(&screen_.backup_bg_pals() + 12 * PAL_SIZE, &room_.level_ob_pals(), 4 * PAL_SIZE); // palettes 12 to 15
	SaveData(gb_).increment_save_counter();
	uint8_t sram_bank = game_.sram_bank();
	switch_sram(0);

	mark(0x30);
	save_level_data(s0a000);
	mark(0x31);
	uint16_t sum = checksum(SaveData(gb_).wram_data_checksum(), sWRAMChecksum);
	write_echoes(0x32, sWRAMChecksumEcho1, sWRAMChecksumEcho2, sum);
	mark(0x41);
	sum = checksum(SaveData(gb_).backup_sram_checksum1(), s0a79d);
	write_echoes(0x42, s0a7ed, s0afad, sum);

	static constexpr struct { uint8_t step; uint16_t data, sum, echo1, echo2; } BACKUPS[3] = {
		{0x50, s0a800, sBackup1WRAMChecksum, sBackup1WRAMChecksumEcho1, sBackup1WRAMChecksumEcho2},
		{0x60, s0a400, sBackup2WRAMChecksum, sBackup2WRAMChecksumEcho1, sBackup2WRAMChecksumEcho2},
		{0x80, s0ac00, sBackup3WRAMChecksum, sBackup3WRAMChecksumEcho1, sBackup3WRAMChecksumEcho2},
	};
	for (const auto &b : BACKUPS) {
		if (b.step == 0x80)
			SaveData(gb_).back_up_sram();
		mark(b.step);
		save_level_data(b.data);
		mark(static_cast<uint8_t>(b.step + 1));
		sum = checksum(SaveData(gb_).wram_data_checksum(), b.sum);
		write_echoes(static_cast<uint8_t>(b.step + 2), b.echo1, b.echo2, sum);
	}
	mark(0);
	game_.reset_disabled() = 0;
	switch_sram(sram_bank);

	show_complete_box();
	display_.show(LCDC_DEFAULT);
	game_.timer_word().lo() = 0;
	game_.timer_word().hi() = 2;
	++game_.sub_state();
}

} // namespace wl3::pause
