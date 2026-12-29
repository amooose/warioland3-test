// The credits (src/engine/credits): the names scroll up past a music box,
// whose key is wound at the end; see screens.hpp.
#include "screens.hpp"
#include "../home/vblank_routines.hpp"
#include "../engine/states.hpp"
#include "../data/screens/credits.hpp"

namespace wl3::screens {

namespace {

constexpr uint8_t NEWLINE = 0x7f; // in the credits charmap

} // namespace

void Credits::run_state()
{
	switch (game_.sub_state()) {
	case 0: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case 1: init(); break;
	case 2: home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); break;
	case 3: show(); break;
	case 4: music_box_plays(); break;
	case 5: close_up(); break;
	case 6: music_box_stops(); break;
	case 7: wind_key(true); break;
	case 8: last_state(); break;
	case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
		home::debug_reset(gb_);
		break;
	default: impossible(gb_); break;
	}
}

void Credits::init()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	routines_.load_bg_pals(pals::INIT.at(gb_));
	routines_.load_ob_pals(pals::INIT_2.at(gb_));
	load_gfx();
	display_.use_vram(VRAM1);
	routines_.decompress(rom::CREDITS_ATTRMAP.at(gb_), v1BGMap1);
	display_.use_vram(0);
	routines_.decompress(rom::CREDITS_TILEMAP.at(gb_), v0BGMap1);
	VBLANK_CREDITS.install(gb_);

	display_.scroll_to(0x04, 0);
	credits_.page() = 0;
	display_.set_window_y(0);
	game_.clear_tiles_queued() = 0;
	display_.set_window_x(0 + WX_OFS);

	credits_.next_row() = v0BGMap0 + 0x2e7;
	credits_.next_text() = rom::CREDITS_TEXT;
	credits_.next_pals() = rom::CREDITS_PALS_MAP;

	set_music_box(0x5b, 0x18, frames::INIT, sprites::INIT.addr, sprites::INIT.bank);
	credits_.music_box_var() = 0;
	MenuObject box = music_box();
	box.animate(rom::CREDITS_STATE_TABLE_BANK);
	box.load_sprite(sprites::INIT.at(gb_), false);
	MenuObject key = winding_key();
	key.init(0x5b, 0x18, frames::INIT_2);
	key.animate(rom::CREDITS_STATE_TABLE_BANK);
	key.load_sprite(sprites::INIT.at(gb_), false);
	routines_.clear_unused_virtual_oam();

	stop_music(gb_);
	game_.timer() = 120; // before the music starts
	display_.show(LCDC_DEFAULT);
	++game_.sub_state();
}

void Credits::load_gfx()
{
	display_.use_vram(VRAM1);
	home::decompress(gb_, rom::PROLOGUE_GFX.at(gb_), v0Tiles0);
	routines_.copy_bc(rom::MUSIC_BOX_GFX.at(gb_), v1Tiles1, 0x30 * TILE_SIZE, rom::MUSIC_BOX_GFX.bank);
	display_.use_vram(0);
	routines_.decompress(rom::CREDITS_FONT_GFX.at(gb_), v0Tiles0);
	routines_.decompress(rom::CREDITS_MUSIC_BOX_GFX.at(gb_), v0Tiles0);
}

// the music box at (y, x), its frameset and OAM data
void Credits::set_music_box(uint8_t y, uint8_t x, uint16_t frameset, uint16_t oam, uint8_t bank)
{
	music_box().init(y, x, frameset);
	credits_.music_box_oam_ptr() = oam;
	credits_.music_box_oam_bank() = bank;
}

void Credits::animate_music_box()
{
	uint8_t bank = credits_.music_box_oam_bank();
	game_.temp_bank() = bank;
	music_box().animate(bank);
}

void Credits::draw_music_box()
{
	home::load_credits_music_box_sprite(gb_, music_box().oam());
}

// The names scroll up a pixel a frame (every other frame but on the first
// and last pages), a new line written every 8 pixels.
void Credits::show()
{
	uint8_t &timer = game_.timer();
	if (timer) {
		if (!--timer)
			play_music(gb_, MUSIC_CREDITS);
		music_box().load_sprite(sprites::INIT.at(gb_), false);
		winding_key().load_sprite(sprites::INIT.at(gb_), false);
		routines_.clear_unused_virtual_oam();
		return;
	}

	MenuObject box = music_box();
	box.animate(rom::CREDITS_STATE_TABLE_BANK);
	box.load_sprite(sprites::INIT.at(gb_), false);
	MenuObject key = winding_key();
	key.animate(rom::CREDITS_STATE_TABLE_BANK);
	key.load_sprite(sprites::INIT.at(gb_), false);
	routines_.clear_unused_virtual_oam();

	uint8_t page = credits_.page();
	if (page == NUM_CREDITS_PAGES) {
		credits_.music_box_var() = 0;
		++game_.sub_state();
		return;
	}
	if (page && page != NUM_CREDITS_PAGES - 1 && (game_.global_counter() & 0x01))
		return;

	// wSCY and wCreditsPage are one 16-bit scroll
	Little16 &scroll = screen_.scroll_word();
	scroll = static_cast<uint16_t>(scroll + 1);
	page = credits_.page();
	if (page < 1 || page >= NUM_CREDITS_PAGES || (screen_.scy() & 0x07))
		return;
	write_next_line();
}

void Credits::write_next_line()
{
	uint16_t text = credits_.next_text();
	uint8_t c;
	int n = 0;
	do {
		c = mem_[text++];
		mem_.in_page(&credits_.text_buffer(), n++) = c;
	} while (c != NEWLINE);
	credits_.next_text() = text;

	// each letter's palette
	uint16_t pals = credits_.next_pals();
	for (int i = 0; i < CREDITS_TEXT_LENGTH; i++)
		mem_.in_page(&credits_.text_pals(), i) = mem_[pals++];
	credits_.next_pals() = pals;

	// the next row, wrapping within the BG map
	uint16_t row = static_cast<uint16_t>(credits_.next_row() + TILEMAP_WIDTH);
	credits_.next_row() = static_cast<uint16_t>(row & 0xfbff);
	game_.clear_tiles_queued() = 1 << 7; // the V-Blank function writes it
}

// The music box comes in and plays, its key turning.
void Credits::music_box_plays()
{
	MenuObject box = music_box();
	uint8_t &var = credits_.music_box_var();
	bool odd_frame = game_.global_counter() & 0x01;
	if (!var) {
		uint8_t x = box.x();
		if (x < 0x38 || (x < 0x50 && !odd_frame)) {
			++box.x();
			++winding_key().x();
			goto update_anims;
		}
		if (x < 0x50)
			goto add_sprites;
		var = 1; // stops moving
	}
	if (odd_frame)
		goto add_sprites;
	if (credits_.music_box_animation_ended()) {
		credits_.music_box_animation_ended() = 0;
		uint8_t v = ++var;
		if (v == 4) {
			// the close-up starts
			set_music_box(0x5b, 0x50, frames::MUSIC_BOX_PLAYS, sprites::INIT.addr, sprites::INIT.bank);
			credits_.music_box_var() = 0;
			winding_key().init(0xe0, 0x4e, frames::MUSIC_BOX_PLAYS_2);
			game_.timer() = 16;
			++game_.sub_state();
		} else if (v >= 3) {
			box.set_frameset(frames::MUSIC_BOX_PLAYS_3);
		}
	}

update_anims:
	animate_music_box();
	credits_.music_box_animation_ended() = action_help_.obj_anim_was_reset();
	if (!(credits_.music_box_var() == 0x03 && (game_.global_counter() & 0x03)))
		winding_key().animate(rom::CREDITS_STATE_TABLE_BANK);

add_sprites:
	draw_music_box();
	winding_key().load_sprite(sprites::INIT.at(gb_), false);
	routines_.clear_unused_virtual_oam();
}

void Credits::close_up()
{
	uint8_t &timer = game_.timer();
	if (!--timer) {
		set_music_box(0x50, 0x50, frames::CLOSE_UP, sprites::CLOSE_UP.addr, sprites::CLOSE_UP.bank);
		routines_.load_bg_pals(pals::CLOSE_UP.at(gb_));
		routines_.load_ob_pals(pals::CLOSE_UP_2.at(gb_));
		game_.clear_tiles_queued() = 0x2 | (1 << 7);
		++game_.sub_state();
		animate_music_box();
	} else if (timer == 6) {
		set_music_box(0x5b, 0x50, frames::CLOSE_UP_2, sprites::INIT.addr, sprites::INIT.bank);
		animate_music_box();
	}
	draw_music_box();
	routines_.clear_unused_virtual_oam();
}

void Credits::music_box_stops()
{
	animate_music_box();
	draw_music_box();
	routines_.clear_unused_virtual_oam();
	routines_.load_bg_pals(pals::MUSIC_BOX_STOPS.at(gb_));
	routines_.load_ob_pals(pals::MUSIC_BOX_STOPS_2.at(gb_));
	++game_.sub_state();
}

// The key rises to y $80 (slowly: every other frame).
void Credits::wind_key(bool slowly)
{
	animate_music_box();
	draw_music_box();
	MenuObject key = winding_key();
	if (key.y() != 0x80 && !(slowly && (game_.global_counter() & 0x01)))
		--key.y();
	key.animate(rom::CREDITS_STATE_TABLE_BANK);
	key.load_sprite(sprites::INIT.at(gb_), false);
	routines_.clear_unused_virtual_oam();

	if (!slowly)
		return;
	// Func_160318: the screen fades in
	if (game_.global_counter() & 0x0f)
		return;
	home::slow_fade_in_screen(gb_);
	game_.timer() = 180;
}

// After a perfect game, any button or the timer goes on to the "Perfect"
// screen.
void Credits::last_state()
{
	wind_key(false);
	if (game_.transition_param() != TRANSITION_EPILOGUE_PERFECT)
		return;
	if (input_.pressed() || !--game_.timer())
		home::set_perfect_state(gb_);
}

void run_credits(GB *gb)
{
	Credits(gb).run_state();
}

} // namespace wl3::screens
