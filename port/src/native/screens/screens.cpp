// The small screens; see screens.hpp.
#include "../engine/font_counts.hpp"
#include "../title/title.hpp"
#include "screens.hpp"
#include "../home/vblank_routines.hpp"
#include "../engine/states.hpp"
#include "../data/screens/screens.hpp"

namespace wl3::screens {

namespace {

constexpr uint8_t GFX_RAM = 0x03; // BANK("GFX RAM")

} // namespace

// ---------------------------------------------------------------------------
// The GB incompatible notice

void GBIncompatible::run_state()
{
	switch (game_.sub_state()) {
	case 0: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case 1: init(); break;
	case 2: home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); break;
	case 3: break; // ExitGBIncompatible: it stays
	case 4: case 5: case 6: case 7: home::debug_reset(gb_); break;
	default: impossible(gb_); break;
	}
}

void GBIncompatible::init()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0xff);
	routines_.clear_virtual_oam();
	engine::load_gb_incompatible_screen_gfx(gb_);
	engine::load_gb_incompatible_screen_map(gb_);
	home::VBLANK_SCREEN.install(gb_);

	display_.scroll_to(0, 0);
	display_.show(LCDC_DEFAULT);
	++game_.sub_state();
}

// ---------------------------------------------------------------------------
// The language selection

void LanguageSelection::run_state()
{
	switch (game_.sub_state()) {
	case 0: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case 1: init(); break;
	case 2: home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); break;
	case 3: update(); break;
	case 4: case 5: case 6: case 7: case 8: case 9: home::debug_reset(gb_); break;
	default: impossible(gb_); break;
	}
}

void LanguageSelection::init()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	engine::load_font_pals(gb_);
	engine::load_font_tiles(gb_);
	engine::load_language_selection_text(gb_);
	VBLANK_LANGUAGE_SELECTION.install(gb_);

	display_.scroll_to(0, 0);
	progress_.language() = ENGLISH;

	MenuObject cursor = object(1);
	cursor.init(70, 24, frames::INIT);
	cursor.animate(rom::LANGUAGE_SELECTION_STATE_TABLE_BANK);
	cursor.load_sprite(sprites::INIT.at(gb_));
	routines_.clear_unused_virtual_oam();
	display_.show(LCDC_DEFAULT);
	++game_.sub_state();
}

// A starts a new game; up and down move between the languages.
void LanguageSelection::update()
{
	uint8_t &pressed = input_.pressed();
	if (has_bit(pressed, B_PAD_A)) {
		title::Title(gb_).start_overworld_new_game();
		return;
	}
	if (has_bit(pressed, B_PAD_DOWN)) {
		if (!progress_.language())
			return; // can't go down
		choose(0, 86);
	} else if (has_bit(pressed, B_PAD_UP)) {
		if (progress_.language() == 1)
			return; // can't go up
		choose(1, 70);
	}
	draw_cursor();
}

void LanguageSelection::choose(uint8_t language, uint8_t cursor_y)
{
	object(1).y() = cursor_y;
	progress_.language() = language;
	game_.clear_tiles_queued() = static_cast<uint8_t>(language + 0x80); // the V-Blank function recolours
	play_sfx(gb_, SFX_0E2);
}

void LanguageSelection::draw_cursor()
{
	MenuObject cursor = object(1);
	cursor.animate(rom::LANGUAGE_SELECTION_STATE_TABLE_BANK);
	cursor.load_sprite(sprites::INIT.at(gb_));
	routines_.clear_unused_virtual_oam();
}

// ---------------------------------------------------------------------------
// Perfect

void Perfect::run_state()
{
	switch (game_.sub_state()) {
	case 0: home::fade_bg_to_white(gb_, FADE_SPEED_FAST); break;
	case 1: init(); break;
	case 2: home::darken_bg_to_pal(gb_, FADE_SPEED_FAST); break;
	case 3: update(); break;
	case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
		home::debug_reset(gb_);
		break;
	default: impossible(gb_); break;
	}
}

void Perfect::init()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	routines_.load_bg_pals(pals::INIT.at(gb_));
	routines_.load_ob_pals(pals::INIT_2.at(gb_));
	display_.use_vram(0);
	routines_.decompress(rom::PERFECT_GFX.at(gb_), v0Tiles0);
	display_.use_vram(VRAM1);
	routines_.decompress(rom::PERFECT_ATTRMAP.at(gb_), v0BGMap0);
	display_.use_vram(0);
	routines_.decompress(rom::PERFECT_TILEMAP.at(gb_), v0BGMap0);
	home::VBLANK_SCREEN.install(gb_);

	display_.scroll_to(0, 0);

	MenuObject text = object(1);
	text.init(0x23, 0x2b, frames::INIT_2);
	text.animate(rom::PERFECT_STATE_TABLE_BANK);
	draw_sprite();
	play_music(gb_, MUSIC_PERFECT);

	display_.show(LCDC_DEFAULT);
	game_.timer() = 0;
	game_.game_over_wario_var() = 0;
	++game_.sub_state();
}

void Perfect::update()
{
	object(1).animate(rom::PERFECT_STATE_TABLE_BANK);
	draw_sprite();
	routines_.clear_unused_virtual_oam();

	uint8_t &timer = game_.timer();
	if ((!timer || !--timer) && !(game_.global_counter() & 0x07)) {
		home::slow_fade_in_screen(gb_);
		if (game_.sub_state() != 3) {
			game_.sub_state() = 3;
			next_colours();
		}
	}

	// any button: on to the pause menu, in time attack mode
	if (has_bit(progress_.game_mode_flags(), MODE_TIME_ATTACK_F) || !input_.pressed())
		return;
	screen_.fade_speed() = 0;
	screen_.pal_fade_counter() = 0;
	game_.unused_c186() = 0;
	set_bit(progress_.game_mode_flags(), MODE_TIME_ATTACK_F);
	game_.state() = ST_PAUSE_MENU;
	game_.sub_state() = SST_PAUSE_28;
}

void Perfect::next_colours()
{
	uint8_t &step = game_.game_over_wario_var();
	switch (++step) {
	case 1:
		game_.timer() = 240;
		set_colours(pals::NEXT_COLOURS);
		break;
	case 2: set_colours(pals::NEXT_COLOURS_2); break;
	case 3: set_colours(pals::NEXT_COLOURS_3); break;
	case 4: set_colours(pals::NEXT_COLOURS_2); break;
	case 5: set_colours(pals::NEXT_COLOURS); break;
	default:
		step = 0;
		set_colours(pals::INIT.addr + 5 * PAL_SIZE);
		break;
	}
}

// the last three palettes of wTempPals1
void Perfect::set_colours(uint16_t pals)
{
	routines_.copy_short(pals, screen_.bg_pals(5), 3 * PAL_SIZE);
}

void Perfect::draw_sprite()
{
	object(1).load_sprite(sprites::DRAW_SPRITE.at(gb_), false);
}

void run_gb_incompatible(GB *gb)
{
	GBIncompatible(gb).run_state();
}

void run_language_selection(GB *gb)
{
	LanguageSelection(gb).run_state();
}

void run_perfect(GB *gb)
{
	Perfect(gb).run_state();
}

} // namespace wl3::screens
