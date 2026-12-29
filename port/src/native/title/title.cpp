// The title screen; see title.hpp.
#include "../engine/font_counts.hpp"
#include "../home/wario.hpp"
#include "title.hpp"
#include "../home/vblank_routines.hpp"
#include "../engine/states.hpp"
#include "../data/title/title.hpp"

#include <initializer_list>

namespace wl3::title {

namespace {

constexpr uint8_t GFX_RAM = 0x03; // BANK("GFX RAM")

static_assert(wPlaneWarioVar == wPlaneWario + 8);
static_assert(wPlaneWarioAnimationEnded == wPlaneWario + 11);

} // namespace

// ---------------------------------------------------------------------------
// The state table

void Title::run_state()
{
	switch (game_.sub_state()) {
	case 0: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case 1: init_intro(); break;
	case 2: home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); break;
	case 3: intro_phase1(); break;
	case 4: intro_phase2(); break;
	case 5: intro_phase3(); break;
	case 6: end_intro(); break;
	case SST_START_MENU: start_menu(); break;
	case SST_START_MENU + 1: home::fade_bg_to_white(gb_, FADE_SPEED_FAST); break;
	case SST_START_MENU + 2: init_time_attack_description(); break;
	case SST_START_MENU + 3: time_attack_description(); break;
	case 11: case 12: case 13: case 14: case 15: case 16:
		home::debug_reset(gb_);
		break;
	default: impossible(gb_); break;
	}
}

void Title::start_overworld()
{
	game_.state() = ST_OVERWORLD;
	game_.sub_state() = 0;
}

void Title::start_overworld_new_game()
{
	game_.transition_param() = TRANSITION_NEW_GAME;
	start_overworld();
}

void Title::return_from_action_help()
{
	animation_.tiles_frame_duration() = 0;
	animation_.tiles_gfx() = 0;
	animation_.tiles_frame_count() = 0;
	animation_.tiles_frame() = 0;
	action_help_.unused_3d50d() = 0;
	set_bit(progress_.day_night(), 7);
	start_overworld();
}

// ---------------------------------------------------------------------------
// The intro

void Title::init_intro()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	load_title_pals();
	load_title_tiles();
	load_title_tilemap();
	set_vblank();

	display_.scroll_to(0, 0x04);

	if (!save_.restored_save_copies()) {
		init_plane(64, 208, frames::INTRO);
		plane().animate(rom::TITLE_STATE_TABLE_BANK);
		MenuObject obj1 = object(1);
		obj1.init(128, 80, frames::INTRO_2);
		obj1.animate(rom::TITLE_STATE_TABLE_BANK);
		MenuObject obj4 = object(4);
		obj4.init(16, 0, frames::INTRO_3);
		obj4.animate(rom::TITLE_STATE_TABLE_BANK);
		MenuObject obj5 = object(5);
		obj5.init(8, 32, frames::INTRO_4);
		obj5.animate(rom::TITLE_STATE_TABLE_BANK);
		load_intro_sprite(obj4);
		load_intro_sprite(obj5);
		intro_.start_menu_selection() = STARTMENU_NEW_GAME;
	} else {
		// the intro was seen: straight to the menu, the plane crashed
		init_plane(108, 128, frames::INTRO_5);
		set_menu_priority();

		bool time_attack = has_bit(progress_.game_mode_flags(), MODE_TIME_ATTACK_F);
		MenuObject obj1 = object(1);
		obj1.init(0x82, 0x50, time_attack ? frames::INTRO_TIME_ATTACK : frames::INTRO_NOT_TIME_ATTACK);
		obj1.animate(rom::TITLE_STATE_TABLE_BANK);
		MenuObject obj2 = object(2);
		obj2.init(0x86, time_attack ? 0x40 : 0x44, frames::INTRO_6);
		obj2.animate(rom::TITLE_STATE_TABLE_BANK);
		intro_.start_menu_selection() = STARTMENU_CONTINUE;
	}

	MenuObject obj3 = object(3);
	obj3.init(36, 104, frames::INTRO_7);
	obj3.animate(rom::TITLE_STATE_TABLE_BANK);

	display_.show(LCDC_DEFAULT);
	game_.timer() = 0;
	game_.global_counter() = 0;
	++game_.sub_state();
}

void Title::init_plane(uint8_t y, uint8_t x, uint16_t frameset)
{
	plane().init(y, x, frameset);
	plane().var() = 0;
	sound_.sfx_timer() = 0;
}

// Sets the priority flag on the menu options' rows, to hide them behind the
// scenery, and the darker tone behind them.
void Title::set_menu_priority()
{
	display_.use_vram(VRAM1);
	for (int row : {12, 13, 16, 17}) {
		uint16_t addr = static_cast<uint16_t>(v0BGMap0 + row * TILEMAP_WIDTH + 4);
		for (int i = 0; i < 11; i++)
			mem_[static_cast<uint16_t>(addr + i)] |= 0x80;
	}
	display_.use_vram(0);
	uint16_t box = static_cast<uint16_t>(v0BGMap0 + 14 * TILEMAP_WIDTH + 4);
	routines_.copy(rom::TITLE_SCREEN_BOX_TILEMAP.at(gb_), box, 12);
	routines_.copy(rom::TITLE_SCREEN_BOX_TILEMAP.at(gb_) + 12, static_cast<uint16_t>(box + TILEMAP_WIDTH), 12);
}

void Title::intro_phase1()
{
	if (save_.restored_save_copies()) {
		start_title_screen();
		return;
	}
	play_plane_sfx_close();
	move_clouds();

	MenuObject p = plane();
	uint8_t &timer = game_.timer();
	switch (p.var()) {
	case 1: // flies in, slowing down
		if (p.x() >= 72) {
			p.x() -= 2;
		} else if (p.x() >= 56) {
			--p.x();
		} else if (p.x() == 48) {
			timer = 48;
			++p.var();
		} else if (!(game_.global_counter() & 0x03)) {
			--p.x();
		}
		break;
	case 2:
		if (--timer)
			break;
		timer = 3;
		p.set_frameset(frames::INTRO_PHASE1);
		++p.var();
		break;
	case 3: // dips
		if (game_.global_counter() & 0x07)
			break;
		if (++p.y() == 70)
			++p.var();
		break;
	case 4: // and comes back up, three times
		if (game_.global_counter() & 0x07)
			break;
		if (--p.y() != 64)
			break;
		if (--timer) {
			--p.var();
			break;
		}
		p.set_frameset(frames::INTRO);
		++p.var();
		break;
	case 5: // flies off to the right
		if (p.x() != 192) {
			if (p.x() < 56 && (game_.global_counter() & 0x03))
				break;
			++p.x();
			break;
		}
		p.y() = 16;
		p.x() = 192;
		p.frame() = 0;
		p.attributes() = 0;
		p.set_frameset(frames::INTRO_PHASE1_2);
		p.var() = 0;
		sound_.sfx_timer() = 0;
		timer = 28;
		++game_.sub_state();
		break;
	default: // the intro music, after 3 seconds
		if (++timer < 180)
			break;
		timer = 0;
		play_music(gb_, MUSIC_INTRO);
		++p.var();
		break;
	}

	scroll_layers();
	p.animate(rom::TITLE_STATE_TABLE_BANK);
	draw_intro(p, object(4), object(5));
}

void Title::intro_phase2()
{
	move_clouds();
	play_plane_sfx_far();

	MenuObject p = plane();
	uint8_t &timer = game_.timer();
	switch (p.var()) {
	case 1:
		if (--timer)
			break;
		p.set_frameset(frames::INTRO_PHASE2);
		sound_.sfx_timer() = 0;
		timer = 224;
		++p.var();
		break;
	case 2: // sputters, then explodes
		if (p.frameset_offset() == 0x18 && p.duration() == 0)
			play_sfx(gb_, SFX_023);
		if (--timer)
			break;
		play_sfx(gb_, SFX_PLANE_EXPLOSION);
		p.set_frameset(frames::INTRO_PHASE2_2);
		p.var() = 0;
		sound_.sfx_timer() = 0;
		timer = 48;
		++game_.sub_state();
		break;
	default: // waits, then moves to the centre
		if (timer) {
			--timer;
			break;
		}
		if (p.x() == 64) {
			timer = 48;
			++p.var();
			break;
		}
		if (game_.global_counter() & (p.x() < 72 ? 0x03 : 0x01))
			break;
		--p.x();
		break;
	}

	scroll_layers();
	p.animate(rom::TITLE_STATE_TABLE_BANK);
	draw_intro(object(4), p, object(5));
}

void Title::intro_phase3()
{
	move_clouds();

	MenuObject p = plane();
	bool landed = false;
	switch (p.var()) {
	case 1:
		if (!phase3_fall(16))
			break;
		p.set_frameset(frames::INTRO_PHASE3);
		++p.var();
		break;
	case 2:
		if (!phase3_fall(48))
			break;
		p.set_frameset(frames::INTRO_PHASE3_2);
		++p.var();
		break;
	case 3:
		if (!phase3_fall(112))
			break;
		play_sfx(gb_, SFX_061);
		p.set_frameset(frames::INTRO_PHASE3_3);
		++p.var();
		break;
	case 4: // crashed: the layers line up, and the title screen comes
		if (intro_.bgx_offset_near() != 224)
			p.x() += 2;
		landed = true;
		if (!p.animation_ended())
			break;
		p.set_frameset(frames::INTRO_5);
		p.var() = 0;
		game_.timer() = 0;
		routines_.load_bg_pals(pals::INTRO_PHASE3.at(gb_));
		routines_.load_ob_pals(pals::INTRO_PHASE3_2.at(gb_));
		play_music(gb_, MUSIC_TITLE_SCREEN);
		++game_.sub_state();
		break;
	default: // after the explosion, the nosedive
		if (!p.animation_ended())
			break;
		play_sfx(gb_, SFX_119);
		p.set_frameset(frames::INTRO_PHASE3_4);
		++p.var();
		break;
	}

	if (landed)
		finish_scroll();
	else
		scroll_layers();
	p.animation_ended() = p.animate(rom::TITLE_STATE_TABLE_BANK);
	draw_intro(object(4), p, object(5));
}

bool Title::phase3_fall(uint8_t y)
{
	MenuObject p = plane();
	if (!(game_.global_counter() & 0x03))
		++p.x();
	++p.y();
	return p.y() >= y;
}

void Title::end_intro()
{
	plane().animate(rom::TITLE_STATE_TABLE_BANK);
	load_intro_sprite(plane());
	routines_.clear_unused_virtual_oam();

	if (save_.restored_save_copies()) {
		start_title_screen();
		return;
	}
	uint8_t &timer = game_.timer();
	if (timer < 120) {
		++timer;
		return;
	}
	if (!(game_.global_counter() & 0x03))
		home::slow_fade_in_screen(gb_);
	if (game_.sub_state() == SST_START_MENU)
		start_title_screen();
}

void Title::start_title_screen()
{
	play_music(gb_, MUSIC_TITLE_SCREEN);
	game_.timer_word() = ACTION_HELP_TIMER;
	game_.sub_state() = SST_START_MENU;
}

void Title::draw_intro(MenuObject first, MenuObject second, MenuObject third)
{
	load_intro_sprite(first);
	load_intro_sprite(second);
	load_intro_sprite(third);
	routines_.clear_unused_virtual_oam();
	pan_intro_background_layers(gb_);
}

// ---------------------------------------------------------------------------
// Graphics

void Title::load_title_pals()
{
	if (!save_.restored_save_copies()) {
		routines_.load_bg_pals(pals::LOAD_TITLE.at(gb_));
		routines_.load_ob_pals(pals::LOAD_TITLE_2.at(gb_));
	} else {
		routines_.load_bg_pals(pals::INTRO_PHASE3.at(gb_));
		routines_.load_ob_pals(pals::INTRO_PHASE3_2.at(gb_));
	}
}

void Title::load_title_tiles()
{
	display_.use_vram(VRAM1);
	routines_.decompress(rom::PLANE_GFX.at(gb_), v1Tiles0);
	display_.use_vram(0);
	routines_.decompress(rom::TITLE_SCREEN_GFX.at(gb_), v0Tiles0);
}

void Title::load_title_tilemap()
{
	display_.use_vram(VRAM1);
	routines_.decompress(rom::TITLE_SCREEN_ATTRMAP.at(gb_), v1BGMap0);
	display_.use_vram(0);
	routines_.decompress(rom::TITLE_SCREEN_TILEMAP.at(gb_), v0BGMap0);
}

void Title::load_time_attack_tiles()
{
	display_.use_vram(VRAM1);
	engine::load_font_tiles(gb_);
	display_.use_vram(0);
	routines_.copy_bc(rom::PROLOGUE_BACKGROUND_GFX.at(gb_), v0Tiles2, 0x80 * TILE_SIZE, rom::PROLOGUE_BACKGROUND_GFX.bank);
}

void Title::load_time_attack_text()
{
	bool english = progress_.language();
	display_.use_vram(VRAM1);
	routines_.decompress(english ? rom::TIME_ATTACK2_EN_TEXT_MAP : rom::TIME_ATTACK2_JP_TEXT_MAP, v1BGMap0);
	display_.use_vram(0);
	routines_.decompress(english ? rom::TIME_ATTACK1_EN_TEXT_MAP : rom::TIME_ATTACK1_JP_TEXT_MAP, v0BGMap0);
}

void Title::set_vblank()
{
	VBLANK_TITLE.install(gb_);
}

void Title::load_intro_sprite(MenuObject obj)
{
	obj.load_sprite(sprites::LOAD_INTRO_SPRITE.at(gb_));
}

void Title::load_start_menu_sprite(MenuObject obj)
{
	obj.load_sprite(sprites::LOAD_START_MENU_SPRITE.at(gb_));
}

// ---------------------------------------------------------------------------
// The background layers, the clouds and the plane's sound

// The far layer every 4 frames, the centre one by 1, the near one by 2.
void Title::scroll_layers()
{
	if (!(game_.global_counter() & 0x03))
		--intro_.bgx_offset_far();
	--intro_.bgx_offset_centre();
	intro_.bgx_offset_near() -= 2;
}

// Scrolls the layers on until they line up with the centre.
void Title::finish_scroll()
{
	if (!(game_.global_counter() & 0x03))
		align_layer(intro_.bgx_offset_far());
	align_layer(intro_.bgx_offset_centre());
	if (intro_.bgx_offset_near() != 224)
		intro_.bgx_offset_near() -= 2;
}

// by 1 until it's aligned to 32 pixels, then to wSCX
void Title::align_layer(uint8_t &layer)
{
	if (layer & 0x1f)
		--layer;
	else
		layer = screen_.scx();
}

void Title::move_clouds()
{
	if (game_.global_counter() & 0x01)
		move_cloud(object(5).x());
	move_cloud(object(4).x());
}

// Moves a cloud right, until it's off screen once the plane has gone.
void Title::move_cloud(Byte x)
{
	if (x >= 176) {
		uint8_t state = game_.sub_state();
		if (state >= 5)
			return;
		if (state >= 4 && plane().var())
			return;
	}
	++x;
}

void Title::play_plane_sfx_close()
{
	uint8_t x = plane().x();
	if (x >= SCREEN_WIDTH_PX)
		play_plane_sfx(SFX_PLANE3);
	else
		play_plane_sfx(x < 112 ? SFX_PLANE1 : SFX_PLANE2);
}

void Title::play_plane_sfx_far()
{
	play_plane_sfx(plane().x() < SCREEN_WIDTH_PX ? SFX_PLANE2 : SFX_PLANE3);
}

// play_sfx_rept 12, sfx
void Title::play_plane_sfx(uint16_t sfx)
{
	uint8_t &timer = sound_.sfx_timer();
	bool due = timer == 0;
	--timer;
	if (!due)
		return;
	timer = 12;
	play_sfx(gb_, sfx);
}

// ---------------------------------------------------------------------------
// The start menu

void Title::start_menu()
{
	plane().animate(rom::TITLE_STATE_TABLE_BANK);
	load_intro_sprite(plane());
	load_start_menu_sprite(object(3));
	handle_selection();
	load_start_menu_sprite(object(1));
	if (save_.restored_save_copies()) {
		MenuObject obj2 = object(2);
		if (!(game_.global_counter() & 0x07))
			obj2.attributes() ^= 0x03;
		load_start_menu_sprite(obj2);
	}
	routines_.clear_unused_virtual_oam();

	uint8_t selection = intro_.start_menu_selection();
	if (selection & STARTMENUF_SELECT) {
		select_menu_option();
		return;
	}
	Little16 &timer = game_.timer_word();
	if (selection != STARTMENU_NEW_GAME && selection != STARTMENU_CONTINUE) {
		timer = ACTION_HELP_TIMER;
		return;
	}
	// left alone long enough, the Action Help demo starts
	timer = static_cast<uint16_t>(timer - 1);
	if (timer)
		return;
	progress_.power_up_level() |= ACTION_HELP_TITLE_SCREEN;
	home::open_action_help(gb_);
}

void Title::select_menu_option()
{
	MenuObject obj1 = object(1);
	MenuObject obj2 = object(2);
	uint16_t frameset;
	uint8_t selection;
	switch (intro_.start_menu_selection() & 0x0f) {
	case STARTMENU_NEW_GAME:
		game_.state() = ST_LANGUAGE_SELECTION;
		game_.sub_state() = 0;
		return;
	case STARTMENU_CONTINUE:
		if (has_bit(progress_.game_mode_flags(), MODE_TIME_ATTACK_F)) {
			routines_.disable_lcd();
			home::apply_bg_pals(gb_, rom::PALS_WHITE);
			home::apply_ob_pals(gb_, rom::PALS_WHITE);
			display_.show(LCDC_DEFAULT);
			++game_.sub_state();
		} else if (!(save_.restored_save_copies() & 0x3c)) {
			start_overworld();
		} else {
			game_.state() = ST_LEVEL;
			game_.sub_state() = 0;
		}
		return;
	case STARTMENU_CLEAR_DATA: // asks to confirm
		game_.clear_tiles_queued() = 0x81;
		obj2.y() = SCREEN_HEIGHT_PX;
		obj1.y() = 120;
		frameset = frames::SELECT_MENU_OPTION;
		selection = STARTMENU_CLEAR_DATA_NO;
		break;
	case STARTMENU_CLEAR_DATA_YES:
		home::clear_save_data(gb_);
		home::reset(gb_);
		return;
	default: // no: back to the menu
		obj2.y() = 134;
		obj1.y() = 130;
		if (has_bit(progress_.game_mode_flags(), MODE_TIME_ATTACK_F)) {
			frameset = frames::INTRO_TIME_ATTACK;
		} else {
			game_.clear_tiles_queued() = 0x80;
			frameset = frames::INTRO_NOT_TIME_ATTACK;
		}
		selection = STARTMENU_CONTINUE;
		break;
	}
	set_selection(selection, frameset);
}

void Title::set_selection(uint8_t selection, uint16_t frameset)
{
	intro_.start_menu_selection() = selection;
	MenuObject obj1 = object(1);
	obj1.set_frameset(frameset);
	obj1.animate(rom::TITLE_STATE_TABLE_BANK);
}

void Title::handle_selection()
{
	uint8_t selection = intro_.start_menu_selection();
	if (selection & STARTMENUF_SCROLLING)
		scroll_selection();
	else if (selection & STARTMENUF_ANIM1) {
		if (object(1).animate(rom::TITLE_STATE_TABLE_BANK))
			set_select_flag();
	} else if (selection & STARTMENUF_ANIM2)
		blink_selection();
	else
		handle_selection_input();
}

void Title::handle_selection_input()
{
	uint8_t pressed = input_.pressed();
	uint8_t &selection = intro_.start_menu_selection();
	if (pressed & PAD_A) {
		play_sfx(gb_, SFX_SELECTION);
		switch (selection & 0x0f) {
		case STARTMENU_CLEAR_DATA_NO:
			set_selection(0x23, frames::HANDLE_SELECTION_INPUT);
			break;
		case STARTMENU_CLEAR_DATA_YES:
			set_selection(0x24, frames::HANDLE_SELECTION_INPUT_STARTMENU_CLEAR_DATA_YES);
			break;
		default:
			selection |= STARTMENUF_ANIM2;
			object(1).frameset_offset() = 0;
			break;
		}
	} else if (pressed & PAD_DOWN) {
		if (selection != STARTMENU_CONTINUE)
			return;
		selection = STARTMENU_CLEAR_DATA | STARTMENUF_SCROLLING;
		play_sfx(gb_, SFX_0E2);
	} else if (pressed & PAD_UP) {
		if (selection != STARTMENU_CLEAR_DATA)
			return;
		selection = STARTMENU_CONTINUE | STARTMENUF_SCROLLING;
		play_sfx(gb_, SFX_0E2);
	} else if (pressed & PAD_RIGHT) {
		if (selection != STARTMENU_CLEAR_DATA_YES)
			return;
		play_sfx(gb_, SFX_0E2);
		set_selection(STARTMENU_CLEAR_DATA_NO, frames::SELECT_MENU_OPTION);
	} else if (pressed & PAD_LEFT) {
		if (selection != STARTMENU_CLEAR_DATA_NO)
			return;
		play_sfx(gb_, SFX_0E2);
		set_selection(STARTMENU_CLEAR_DATA_YES, frames::HANDLE_SELECTION_INPUT_STARTMENU_CLEAR_DATA_YES_2);
	}
}

// Moves the cursor between Continue and Clear Data.
void Title::scroll_selection()
{
	uint8_t &y = object(1).y();
	uint8_t obj2_y;
	if (intro_.start_menu_selection() != (STARTMENU_CLEAR_DATA | STARTMENUF_SCROLLING)) {
		if (++y != 130)
			return;
		obj2_y = 134;
	} else {
		if (--y != 116)
			return;
		obj2_y = 118;
	}
	object(2).y() = obj2_y;
	intro_.start_menu_selection() &= ~STARTMENUF_SCROLLING;
}

// The chosen option blinks through palettes, every other frame.
void Title::blink_selection()
{
	if (game_.global_counter() & 0x01)
		return;
	MenuObject obj1 = object(1);
	uint8_t step = obj1.frameset_offset();
	if (step == 0x10) {
		set_select_flag();
		return;
	}
	obj1.frameset_offset() = static_cast<uint8_t>(step + 1);
	static constexpr uint8_t ATTRIBUTES[4] = {0x03, 0x00, 0x01, 0x00};
	obj1.attributes() = ATTRIBUTES[step & 0x03];
}

void Title::set_select_flag()
{
	intro_.start_menu_selection() |= STARTMENUF_SELECT;
	object(1).frameset_offset() = 0;
}

// ---------------------------------------------------------------------------
// The time attack description

void Title::init_time_attack_description()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	routines_.load_bg_pals(pals::TIME_ATTACK_DESCRIPTION.at(gb_));
	home::apply_bg_pals(gb_, screen_.bg_pals());
	load_time_attack_tiles();
	load_time_attack_text();
	home::VBLANK_SCREEN.install(gb_);

	display_.scroll_to(0, 0);
	display_.show(LCDC_DEFAULT);
	game_.timer() = 0;
	++game_.sub_state();
}

void Title::time_attack_description()
{
	adjust_japanese_time_attack_description_window(gb_);
	if (!(input_.pressed() & PAD_A))
		return;
	routines_.disable_lcd();
	home::apply_bg_pals(gb_, rom::PALS_WHITE);
	display_.show(LCDC_DEFAULT);
	start_overworld();
}

void run_title(GB *gb)
{
	Title(gb).run_state();
}

} // namespace wl3::title
