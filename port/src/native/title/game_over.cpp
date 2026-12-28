// The game over screen; see title.hpp.
#include "title.hpp"
#include "../home/vblank_routines.hpp"
#include "../engine/states.hpp"

namespace wl3::title {

namespace {

constexpr uint8_t VRAM1 = BANK_v1Tiles0;

static_assert(wGameOverWarioVar == wGameOverWario + 8);
static_assert(wGameOverWarioAnimationEnded == wGameOverWario + 11);

} // namespace

void GameOver::run_state()
{
	switch (wram_.sub_state()) {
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
	default: unrealistic(); break;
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

	ram(rSCX) = 0;
	wram_.scx() = 0;
	ram(rSCY) = 0x60;
	wram_.scy() = 0x60;

	MenuObject w = wario();
	w.init(0x80, 0x50, ADDR_Frameset_aaccb);
	w.var() = 0;
	wram_.sfx_timer() = 0;
	w.animate(BANK_Frameset_aaccb);
	home::load_game_over_sprite(gb_, wario().oam());

	MenuObject text = object(1);
	text.init(0x18, 0x18, ADDR_Frameset_dbbf5);
	text.animate_in(BANK__GameOverStateTable);
	text.load_sprite(ROM(gb_, OAM_dbbd2));

	ram(rLCDC) = LCDC_DEFAULT;
	wram_.timer() = 64;
	++wram_.sub_state();
}

void GameOver::update()
{
	MenuObject w = wario();
	uint8_t &timer = wram_.timer();
	uint8_t &scy = wram_.scy();
	switch (w.var()) {
	case 1: // the screen scrolls up to the text
		scy -= 3;
		if (scy)
			break;
		play_sfx(mem_, SFX_061);
		play_music(mem_, MUSIC_GOLF_GAME_OVER);
		timer = 6;
		++w.var();
		break;
	case 2: // and bounces
		if (wram_.global_counter() & 0x03)
			return;
		--timer;
		if (timer & 0x01) {
			scy += 2;
			break;
		}
		scy -= 2;
		if (timer)
			break;
		play_music(mem_, MUSIC_GAME_OVER);
		++w.var();
		break;
	case 3: // until A wakes Wario
		if (!has_bit(wram_.joypad_pressed(), B_PAD_A))
			break;
		play_sfx(mem_, SFX_SELECTION);
		w.set_frameset(ADDR_Frameset_aace2);
		++wram_.sub_state();
		break;
	default:
		if (--timer)
			break;
		play_sfx(mem_, SFX_134);
		++w.var();
		break;
	}
	update_sprites(BANK_Frameset_aace2, true);
}

void GameOver::wake_up()
{
	if (update_sprites(BANK_Frameset_aaccb, false))
		++wram_.sub_state();
}

bool GameOver::update_sprites(uint8_t bank, bool snore)
{
	MenuObject w = wario();
	bool ended = w.animate(bank);
	w.animation_ended() = ended;
	if (snore && ended)
		play_sfx(mem_, SFX_SNORE);
	home::load_game_over_sprite(gb_, wario().oam());
	MenuObject text = object(1);
	text.animate_in(BANK__GameOverStateTable);
	text.load_sprite(ROM(gb_, OAM_dbbd2));
	routines_.clear_unused_virtual_oam();
	return ended;
}

void GameOver::load_pals()
{
	routines_.load_bg_pals(ROM(gb_, Pals_db509));
	routines_.load_ob_pals(ROM(gb_, Pals_db549));
	routines_.copy_short(ROM(gb_, Pals_86ad5), mem_.ob_pals(), 1 * 8, BANK_Pals_86ad5);
}

void GameOver::load_gfx()
{
	ram(rVBK) = 0;
	routines_.decompress(ROM(gb_, GameOverGfx), v0Tiles0);
	routines_.copy_bc(ROM(gb_, WarioSleepGfx), v0Tiles0, 0x80 * TILE_SIZE, BANK_WarioSleepGfx);
}

void GameOver::load_tilemap()
{
	ram(rVBK) = VRAM1;
	routines_.decompress(ROM(gb_, GameOverAttrmap), v0BGMap0);
	ram(rVBK) = 0;
	routines_.decompress(ROM(gb_, GameOverTilemap), v0BGMap0);
}

// The hidden figure behind the final battle.
void GameOver::load_hidden_figure_gfx()
{
	routines_.load_bg_pals(ROM(gb_, Pals_db000));
	routines_.copy_short(ROM(gb_, Pals_db040), mem_.ob_pals(3), 5 * 8);

	ram(rVBK) = VRAM1;
	routines_.copy_bc(ROM(gb_, HiddenFigure2Gfx), v1Tiles0, 0x180 * TILE_SIZE);
	ram(rVBK) = 0;
	routines_.copy_bc(ROM(gb_, HiddenFigure1Gfx), v0Tiles0, 0x180 * TILE_SIZE);

	ram(rVBK) = VRAM1;
	routines_.decompress(ROM(gb_, HiddenFigure2Map), v1BGMap0);
	routines_.decompress(ROM(gb_, HiddenFigure4Map), v1BGMap1);
	ram(rVBK) = 0;
	routines_.decompress(ROM(gb_, HiddenFigure1Map), v0BGMap0);
	routines_.decompress(ROM(gb_, HiddenFigure3Map), v0BGMap1);
}

void run_game_over(GB *gb)
{
	run_state_table(gb, 0x03, BANK__GameOverStateTable, ADDR__GameOverStateTable, [&] { GameOver(gb).run_state(); });
}

} // namespace wl3::title

using wl3::title::GameOver;

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(GameOverStateTable, 0, ALL_REGISTERS) { wl3::title::run_game_over(gb); }

// Farcalled from InitLevel only: there, hCallFunc's pop af gives back f,
// a is set next, and LevelStateTable clobbers b to l.
PORT_EX(LoadHiddenFigureGfx, 0, ALL_REGISTERS)
{
	GameOver(gb).load_hidden_figure_gfx();
}

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(_GameOverStateTable);
PORT_COVERED(InitGameOverScreen);
PORT_COVERED(UpdateGameOverScreen);
PORT_COVERED(Func_db3e4);
PORT_COVERED(GameOverReset);
PORT_COVERED(LoadGameOverPals);
PORT_COVERED(LoadGameOverGfx);
PORT_COVERED(Func_db4cf);
PORT_COVERED(Func_db4e9);
