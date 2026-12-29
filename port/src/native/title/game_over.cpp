// The game over screen; see title.hpp.
#include "title.hpp"
#include "../home/vblank_routines.hpp"
#include "../engine/states.hpp"
#include "../data/title/game_over.hpp"

namespace wl3::title {

namespace {

static_assert(wGameOverWarioVar == wGameOverWario + 8);
static_assert(wGameOverWarioAnimationEnded == wGameOverWario + 11);

} // namespace

void GameOver::run_state()
{
	switch (game_.sub_state()) {
	case 0: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case 1: init(); break;
	case 2: home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); break;
	case 3: update(); break;
	case 4: wake_up(); break;
	case 5: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case 6: home::reset(gb_); break; // GameOverReset
	case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
		home::debug_reset(gb_);
		break;
	default: impossible(gb_); break;
	}
}

void GameOver::init()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	load_pals();
	load_gfx();
	load_tilemap();
	home::VBLANK_SCREEN.install(gb_);

	display_.scroll_to(0, 0x60);

	MenuObject w = wario();
	w.init(0x80, 0x50, frames::INIT.addr);
	w.var() = 0;
	sound_.sfx_timer() = 0;
	w.animate(frames::INIT.bank);
	home::load_game_over_sprite(gb_, wario().oam());

	MenuObject text = object(1);
	text.init(0x18, 0x18, frames::INIT_2);
	text.animate(rom::GAME_OVER_STATE_TABLE_BANK);
	text.load_sprite(sprites::INIT.at(gb_));

	display_.show(LCDC_DEFAULT);
	game_.timer() = 64;
	++game_.sub_state();
}

void GameOver::update()
{
	MenuObject w = wario();
	uint8_t &timer = game_.timer();
	uint8_t &scy = screen_.scy();
	switch (w.var()) {
	case 1: // the screen scrolls up to the text
		scy -= 3;
		if (scy)
			break;
		play_sfx(gb_, SFX_061);
		play_music(gb_, MUSIC_GOLF_GAME_OVER);
		timer = 6;
		++w.var();
		break;
	case 2: // and bounces
		if (game_.global_counter() & 0x03)
			return;
		--timer;
		if (timer & 0x01) {
			scy += 2;
			break;
		}
		scy -= 2;
		if (timer)
			break;
		play_music(gb_, MUSIC_GAME_OVER);
		++w.var();
		break;
	case 3: // until A wakes Wario
		if (!has_bit(input_.pressed(), B_PAD_A))
			break;
		play_sfx(gb_, SFX_SELECTION);
		w.set_frameset(frames::UPDATE.addr);
		++game_.sub_state();
		break;
	default:
		if (--timer)
			break;
		play_sfx(gb_, SFX_134);
		++w.var();
		break;
	}
	update_sprites(frames::UPDATE.bank, true);
}

void GameOver::wake_up()
{
	if (update_sprites(frames::INIT.bank, false))
		++game_.sub_state();
}

bool GameOver::update_sprites(uint8_t bank, bool snore)
{
	MenuObject w = wario();
	bool ended = w.animate(bank);
	w.animation_ended() = ended;
	if (snore && ended)
		play_sfx(gb_, SFX_SNORE);
	home::load_game_over_sprite(gb_, wario().oam());
	MenuObject text = object(1);
	text.animate(rom::GAME_OVER_STATE_TABLE_BANK);
	text.load_sprite(sprites::INIT.at(gb_));
	routines_.clear_unused_virtual_oam();
	return ended;
}

void GameOver::load_pals()
{
	routines_.load_bg_pals(pals::LOAD.at(gb_));
	routines_.load_ob_pals(pals::LOAD_2.at(gb_));
	routines_.copy_short(pals::LOAD_3.at(gb_), screen_.ob_pals(), 1 * 8, pals::LOAD_3.bank);
}

void GameOver::load_gfx()
{
	display_.use_vram(0);
	routines_.decompress(rom::GAME_OVER_GFX.at(gb_), v0Tiles0);
	routines_.copy_bc(rom::WARIO_SLEEP_GFX.at(gb_), v0Tiles0, 0x80 * TILE_SIZE, rom::WARIO_SLEEP_GFX.bank);
}

void GameOver::load_tilemap()
{
	display_.use_vram(VRAM1);
	routines_.decompress(rom::GAME_OVER_ATTRMAP.at(gb_), v0BGMap0);
	display_.use_vram(0);
	routines_.decompress(rom::GAME_OVER_TILEMAP.at(gb_), v0BGMap0);
}

// The hidden figure behind the final battle.
void GameOver::load_hidden_figure_gfx()
{
	routines_.load_bg_pals(pals::LOAD_HIDDEN_FIGURE.at(gb_));
	routines_.copy_short(pals::LOAD_HIDDEN_FIGURE_2.at(gb_), screen_.ob_pals(3), 5 * 8);

	display_.use_vram(VRAM1);
	routines_.copy_bc(rom::HIDDEN_FIGURE2_GFX.at(gb_), v1Tiles0, 0x180 * TILE_SIZE);
	display_.use_vram(0);
	routines_.copy_bc(rom::HIDDEN_FIGURE1_GFX.at(gb_), v0Tiles0, 0x180 * TILE_SIZE);

	display_.use_vram(VRAM1);
	routines_.decompress(rom::HIDDEN_FIGURE2_MAP.at(gb_), v1BGMap0);
	routines_.decompress(rom::HIDDEN_FIGURE4_MAP.at(gb_), v1BGMap1);
	display_.use_vram(0);
	routines_.decompress(rom::HIDDEN_FIGURE1_MAP.at(gb_), v0BGMap0);
	routines_.decompress(rom::HIDDEN_FIGURE3_MAP.at(gb_), v0BGMap1);
}

void run_game_over(GB *gb)
{
	GameOver(gb).run_state();
}

} // namespace wl3::title
