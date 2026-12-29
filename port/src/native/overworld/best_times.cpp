// The time attack's best time list (bank56.asm): every level's best time,
// on a screen that scrolls by itself or with up and down. See
// overworld.hpp.
#include "best_times.hpp"

#include <algorithm>

#include "overworld.hpp"
#include "../home/vblank_routines.hpp"
#include "../data/overworld/best_times.hpp"

namespace wl3::overworld {

namespace {

constexpr uint8_t BOTTOM_SCY = 0x70;
constexpr uint8_t PAUSE_FRAMES = 0xb4;

// the digit tiles (two rows each: top, then bottom one tile on) and the colon
constexpr uint8_t DIGIT_TILES = 0xa0;
constexpr uint8_t COLON_TILE = 0xb6;
constexpr uint8_t TIME_WIDTH = 5;

// _InitBestTimeList.VBlank_158a14's .func, copied to wVBlankFunc

constexpr uint16_t SCREEN_WRAM_SIZE = 0x800; // from wCollectionRow

} // namespace

// _InitBestTimeList
void BestTimes::init()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	play_music2(gb_, MUSIC_TREASURE_COLLECTION);
	display_.set_scroll_x(0);
	screen_.scx() = 0;
	// from the bottom, coming back from a level's (rra: the carry is clear)
	uint8_t scy = (game_.obj1_sub_state() >> 1) ? BOTTOM_SCY : 0;
	display_.set_scroll_y(scy);
	screen_.scy() = scy;
	VBLANK_BEST_TIMES.install(gb_);
	home::fill(gb_, &collection_.row(), 0, SCREEN_WRAM_SIZE);
	routines_.load_bg_pals(pals::INIT.at(gb_));

	decompress(rom::BEST_TIME_LIST_GFX.bank, rom::BEST_TIME_LIST_GFX.addr, v0Tiles1 + 0x20 * TILE_SIZE);
	display_.use_vram(1);
	decompress(rom::BEST_TIME_LIST_ATTRMAP.bank, rom::BEST_TIME_LIST_ATTRMAP.addr, v1BGMap0);
	display_.use_vram(0);
	decompress(rom::BEST_TIME_LIST_TILEMAP.bank, rom::BEST_TIME_LIST_TILEMAP.addr, v0BGMap0);

	print_times();
	display_.show(LCDC_BG_ON | LCDC_OBJ_ON | LCDC_ON);
	++game_.sub_state();
}

// PrintBestTimes: each level's, as mm:ss
void BestTimes::print_times()
{
	uint8_t &level = text_.printed_level();
	level = 0; // LEVEL_OUT_OF_THE_WOODS
	do {
		print_time(level);
		++level;
	} while (level <= NUM_LEVELS - 1);
}

// PrintBestTimes.PrintLevelTime: its five tiles to best_time_tiles, then twice to
// the BG map (the digits' top and bottom halves)
void BestTimes::print_time(uint8_t level)
{
	const Big16 &time = progress_.best_time(level & 0x7f);
	uint8_t minutes = time.hi(), seconds = time.lo();
	auto digit = [](uint8_t d) { return static_cast<uint8_t>(d * 2 + DIGIT_TILES); };
	uint8_t *tiles = &text_.best_time_tiles();
	const uint8_t characters[TIME_WIDTH] = {
		digit(minutes >> 4), digit(minutes & 0x0f), COLON_TILE, digit(seconds >> 4), digit(seconds & 0x0f)};
	std::copy_n(characters, TIME_WIDTH, tiles);

	uint16_t dest = mem_.word(static_cast<uint16_t>(TIME_POSITIONS + static_cast<uint8_t>(level * 2)));
	for (uint8_t row = 0; row < 2; row++) {
		for (int i = 0; i < TIME_WIDTH; i++) {
			mem_[dest] = static_cast<uint8_t>(tiles[i] + row);
			dest = static_cast<uint16_t>((dest & 0xff00) | static_cast<uint8_t>(dest + 1)); // inc e
		}
		dest = static_cast<uint16_t>(dest + TILEMAP_WIDTH - TIME_WIDTH);
	}
}

// _BestTimeList: scrolled with up and down, or after a while by itself
// (down, a pause, up, a pause) until a button
void BestTimes::update()
{
	if (collection_.row()) {
		auto_scroll();
		return;
	}
	uint8_t &scy = screen_.scy();
	uint8_t &joypad = input_.down();
	if (has_bit(joypad, B_PAD_UP)) {
		if (!scy)
			return;
		--scy;
		collection_.col() = 0;
		return;
	}
	if (has_bit(joypad, B_PAD_DOWN)) {
		if (scy == BOTTOM_SCY)
			return;
		++scy;
		collection_.col() = 0;
		return;
	}
	// 256 frames without input start the auto scroll
	uint8_t &idle = collection_.col();
	++idle;
	if (!idle) {
		++collection_.row();
		map_pals_.colour_fade_diff() = 0;
	}
	if (input_.pressed() & (PAD_B | PAD_START))
		game_.sub_state() = 0x08;
}

void BestTimes::auto_scroll()
{
	if (input_.pressed() & (PAD_A | PAD_B | PAD_START | PAD_UP | PAD_DOWN)) {
		collection_.row() = 0; // .Func_158ac2
		return;
	}
	uint8_t &scy = screen_.scy();
	uint8_t &counter = collection_.link_state_counter();
	switch (map_pals_.colour_fade_diff()) {
	case 0: // down
		if (scy < BOTTOM_SCY) {
			++scy;
			return;
		}
		break;
	case 1: // a pause
	case 3:
		++counter;
		if (counter < PAUSE_FRAMES)
			return;
		if (map_pals_.colour_fade_diff() == 3) {
			counter = 0;
			map_pals_.colour_fade_diff() = 0;
			return;
		}
		break;
	case 2: // up
		if (scy) {
			--scy;
			return;
		}
		break;
	default: // debug_nop
		impossible(gb_);
		return;
	}
	// .asm_158a96: the next phase
	counter = 0;
	++map_pals_.colour_fade_diff();
}

} // namespace wl3::overworld
