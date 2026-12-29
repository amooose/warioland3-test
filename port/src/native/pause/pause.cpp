// The pause menu; see pause.hpp.
#include "../engine/font_counts.hpp"
#include "../home/return_level.hpp"
#include "../home/wario.hpp"
#include "pause.hpp"
#include "../home/vblank_routines.hpp"
#include "../engine/states.hpp"
#include "../data/pause/pause.hpp"

namespace wl3::pause {

void PauseMenu::run_state()
{
	uint8_t state = game_.sub_state();
	switch (state) {
	case 0: home::fade_bg_to_white(gb_, FADE_SPEED_FAST); return;
	case 1: init(); return;
	case 2: home::darken_bg_to_pal(gb_, FADE_SPEED_FAST); return;
	case 3: update(); return;
	case 4: home::fade_bg_to_white(gb_, FADE_SPEED_FAST); return;
	case 5: exit(); return;
	case 6: home::darken_bg_to_pal(gb_, FADE_SPEED_FAST); return;
	case 7: home::return_to_pending_level_state(gb_); return;
	}
	// the three ways to save: from the pause menu (the level in progress),
	// and the game's (SST_PAUSE_18 then a transition, SST_PAUSE_28 then a
	// reset)
	static constexpr uint8_t STARTS[3] = {SST_PAUSE_MENU_SAVE, SST_PAUSE_18, SST_PAUSE_28};
	static constexpr uint8_t SIZES[3] = {16, 16, 19};
	for (int i = 0; i < 3; i++) {
		if (state < STARTS[i] || state >= STARTS[i] + SIZES[i])
			continue;
		SaveScreen save(gb_);
		bool level = i == 0;
		switch (state - STARTS[i]) {
		case 0: case 4: home::fade_bg_to_white(gb_, FADE_SPEED_FAST); return;
		case 1: save.init(!level); return;
		case 2: case 6: home::darken_bg_to_pal(gb_, FADE_SPEED_FAST); return;
		case 3: save.fill_bar(); return;
		case 5:
			if (level)
				save.save_level();
			else
				save.save();
			return;
		case 7: save.handle_complete_box(); return;
		case 8:
			if (level)
				home::reset(gb_); // ResetAfterPauseMenuSave
			else
				home::fade_bg_to_white(gb_, FADE_SPEED_FAST);
			return;
		case 9:
			if (i == 1)
				save.transition_after_save();
			else if (i == 2)
				home::reset(gb_); // ResetAfterSave
			else
				home::debug_reset(gb_);
			return;
		default: home::debug_reset(gb_); return;
		}
	}
	impossible(gb_);
}

void PauseMenu::draw(MenuObject obj)
{
	obj.load_sprite(sprites::DRAW.at(gb_), false);
}

// ---------------------------------------------------------------------------
// pause_menu_1.asm

void PauseMenu::init()
{
	routines_.disable_lcd();
	routines_.save_backup_vram();
	animation_.temp_animated_tiles_frame_duration() = animation_.tiles_frame_duration();
	animation_.temp_animated_tiles_group() = animation_.tiles_gfx();
	init_menu();
}

void PauseMenu::return_from_action_help()
{
	routines_.disable_lcd();
	game_.state() = ST_PAUSE_MENU;
	game_.sub_state() = SST_PAUSE_INIT_MENU;
	init_menu();
}

void PauseMenu::init_menu()
{
	sound_.sfx().hi() = 0xff; // stop_sfx
	sound_.sfx().lo() = 0x00;
	play_music(gb_, MUSIC_PAUSE_MENU);
	game_.pause_menu_selection() = PAUSEMENU_RETURN;
	animation_.animated_tiles_enabled() = 0;
	home::fill_bg_map0(gb_, 0xff);
	routines_.clear_virtual_oam();
	routines_.load_bg_pals(pals::MENU.at(gb_));
	routines_.load_ob_pals(pals::MENU_2.at(gb_));
	load_gfx();
	draw_maps();
	print_music_coins();
	engine::print_number_coins(gb_, v0BGMap1 + 15 * TILEMAP_WIDTH + 14);
	home::VBLANK_SCREEN.install(gb_);
	display_.scroll_to(0, 0);

	show(cursor(), 0x38, 0x20, 0, frames::MENU);
	show(object(3), 0x8c, 0x20, 0, frames::MENU_2);
	// the level's keys, and its treasures (found or not)
	static constexpr struct { int key, treasure; int key_obj, treasure_obj; uint8_t x, attributes;
		uint16_t key_frameset, got, not_got; } COLOURS[4] = {
		{GREY_KEY_F, GREY_TREASURE_F, 4, 8, 0x38, 0x03,
			frames::MENU_3, frames::MENU_4, frames::MENU_5},
		{RED_KEY_F, RED_TREASURE_F, 5, 9, 0x48, 0x03,
			frames::MENU_6, frames::MENU_7, frames::MENU_8},
		{GREEN_KEY_F, GREEN_TREASURE_F, 6, 10, 0x58, 0x04,
			frames::MENU_3, frames::MENU_4, frames::MENU_5},
		{BLUE_KEY_F, BLUE_TREASURE_F, 7, 11, 0x68, 0x04,
			frames::MENU_6, frames::MENU_7, frames::MENU_8},
	};
	for (const auto &c : COLOURS)
		if (has_bit(progress_.key_and_treasure_flags(), c.key))
			show(object(c.key_obj), 0x54, c.x, c.attributes, c.key_frameset);
	for (const auto &c : COLOURS)
		show(object(c.treasure_obj), 0x64, c.x, c.attributes,
			has_bit(progress_.key_and_treasure_flags(), c.treasure) ? c.got : c.not_got);

	display_.show(LCDC_ON | LCDC_BG_9C00 | LCDC_OBJ_16 | LCDC_OBJ_ON | LCDC_BG_ON);
	++game_.sub_state();
}

void PauseMenu::show(MenuObject obj, uint8_t y, uint8_t x, uint8_t attributes, uint16_t frameset)
{
	obj.init(y, x, frameset);
	obj.attributes() = attributes;
	obj.animate(rom::UPDATE_PAUSE_MENU_BANK);
	draw(obj);
}

void PauseMenu::update()
{
	handle_input();
	MenuObject box = object(3);
	box.animate(rom::UPDATE_PAUSE_MENU_BANK);
	draw(box);
	static constexpr struct { int flag; int obj; } KEYS[4] = {
		{GREY_KEY_F, 4}, {RED_KEY_F, 5}, {GREEN_KEY_F, 6}, {BLUE_KEY_F, 7},
	};
	for (const auto &k : KEYS)
		if (has_bit(progress_.key_and_treasure_flags(), k.flag))
			draw(object(k.obj));
	draw(object(8));
	draw(object(9));
	draw(object(10));
	draw(object(11));
	cursor().animate(rom::UPDATE_PAUSE_MENU_BANK);
	draw(cursor());
	routines_.clear_unused_virtual_oam();

	// once the chosen option's animation is over
	uint8_t &selection = game_.pause_menu_selection();
	if (!has_bit(selection, PAUSEMENUF_B_PAD_SELECT) || !action_help_.obj_anim_was_reset())
		return;
	switch (selection & 0x0f) {
	case PAUSEMENU_TO_MAP:
		home::return_to_map_from_level(gb_);
		break;
	case PAUSEMENU_SAVE:
		game_.reset_disabled() = TRUE;
		game_.sub_state() = SST_PAUSE_MENU_SAVE;
		break;
	case PAUSEMENU_ACTION_HELP:
		home::open_action_help(gb_);
		break;
	default: // back to the level
		++game_.sub_state();
		break;
	}
}

void PauseMenu::exit()
{
	routines_.disable_lcd();
	routines_.clear_virtual_oam();
	draw_level(gb_);
	routines_.load_backup_vram();
	room_.unused_is_paused() = 0;
	animation_.tiles_frame_duration() = animation_.temp_animated_tiles_frame_duration();
	animation_.tiles_gfx() = animation_.temp_animated_tiles_group();
	animation_.tiles_frame_count() = 0;
	animation_.tiles_frame() = 0;
	animation_.animated_tiles_enabled() = TRUE;
	home::update_level_music(gb_);
	display_.show(LCDC_DEFAULT);
	++game_.sub_state();
}

// ---------------------------------------------------------------------------
// pause_menu_2.asm

void PauseMenu::print_music_coins()
{
	uint8_t tile = static_cast<uint8_t>(progress_.num_musical_coins() * 2 + 0xa0);
	mem_[v0BGMap1 + 15 * TILEMAP_WIDTH + 7] = tile;
	mem_[v0BGMap1 + 16 * TILEMAP_WIDTH + 7] = static_cast<uint8_t>(tile + 1);
}

uint16_t PauseMenu::transformation_frameset(uint16_t owl, uint16_t rail, uint16_t vampire, uint16_t other) const
{
	switch (wario_.transformation()) {
	case TRANSFORMATION_OWL_WARIO: return owl;
	case TRANSFORMATION_RAIL: return rail;
	case TRANSFORMATION_VAMPIRE_WARIO: return vampire;
	default: return other;
	}
}

void PauseMenu::highlight(uint8_t selection, uint8_t y, uint8_t x, uint16_t frameset)
{
	game_.pause_menu_selection() = selection;
	cursor().init(y, x, frameset);
}

void PauseMenu::highlight_save()
{
	highlight(PAUSEMENU_SAVE, 0x40, 0x40, frames::HIGHLIGHT_SAVE);
	play_sfx(gb_, SFX_0E2);
}

void PauseMenu::highlight_action_help()
{
	highlight(PAUSEMENU_ACTION_HELP, 0x38, 0x60, transformation_frameset(frames::HIGHLIGHT_ACTION_HELP,
		frames::HIGHLIGHT_ACTION_HELP_2, frames::HIGHLIGHT_ACTION_HELP_3, frames::HIGHLIGHT_ACTION_HELP_4));
	play_sfx(gb_, SFX_0E2);
}

void PauseMenu::highlight_to_map()
{
	highlight(PAUSEMENU_TO_MAP, 0x40, 0x80, frames::HIGHLIGHT_TO_MAP);
	play_sfx(gb_, SFX_0E2);
}

void PauseMenu::highlight_return()
{
	highlight(PAUSEMENU_RETURN, 0x38, 0x20, frames::MENU);
	play_sfx(gb_, SFX_0E2);
}

void PauseMenu::choose(uint16_t frameset, uint16_t sfx)
{
	cursor().set_frameset(frameset);
	set_bit(game_.pause_menu_selection(), PAUSEMENUF_B_PAD_SELECT);
	play_sfx(gb_, sfx);
}

// Left and right move between the options (save is skipped in time
// attack); A picks one, B goes back to the level.
void PauseMenu::handle_input()
{
	uint8_t &selection = game_.pause_menu_selection();
	if (has_bit(selection, PAUSEMENUF_B_PAD_SELECT))
		return;
	uint8_t &pressed = input_.pressed();
	if (has_bit(pressed, B_PAD_B)) {
		highlight(PAUSEMENU_RETURN, 0x38, 0x20, frames::HANDLE_INPUT);
		set_bit(game_.pause_menu_selection(), PAUSEMENUF_B_PAD_SELECT);
		play_sfx(gb_, SFX_0E7);
		return;
	}
	switch (selection) {
	case PAUSEMENU_SAVE:
		if (has_bit(pressed, B_PAD_LEFT))
			highlight_return();
		else if (has_bit(pressed, B_PAD_RIGHT))
			highlight_action_help();
		else if (has_bit(pressed, B_PAD_A))
			choose(frames::HANDLE_INPUT_PAUSEMENU_SAVE, SFX_SELECTION);
		return;
	case PAUSEMENU_ACTION_HELP:
		if (has_bit(pressed, B_PAD_LEFT)) {
			if (time_attack())
				highlight_return();
			else
				highlight_save();
		} else if (has_bit(pressed, B_PAD_RIGHT)) {
			highlight_to_map();
		} else if (has_bit(pressed, B_PAD_A)) {
			choose(transformation_frameset(frames::HANDLE_INPUT_PAUSEMENU_ACTION_HELP, frames::HANDLE_INPUT_PAUSEMENU_ACTION_HELP_2,
				frames::HANDLE_INPUT_PAUSEMENU_ACTION_HELP_3, frames::HANDLE_INPUT_PAUSEMENU_ACTION_HELP_4), SFX_SELECTION);
		}
		return;
	case PAUSEMENU_TO_MAP:
		if (has_bit(pressed, B_PAD_LEFT))
			highlight_action_help();
		else if (has_bit(pressed, B_PAD_A))
			choose(frames::HANDLE_INPUT_PAUSEMENU_TO_MAP, SFX_SELECTION);
		return;
	default: // return
		if (has_bit(pressed, B_PAD_RIGHT)) {
			if (time_attack())
				highlight_action_help();
			else
				highlight_save();
		} else if (has_bit(pressed, B_PAD_A)) {
			highlight(PAUSEMENU_RETURN, 0x38, 0x20, frames::HANDLE_INPUT);
			set_bit(game_.pause_menu_selection(), PAUSEMENUF_B_PAD_SELECT);
			play_sfx(gb_, SFX_0E7);
		}
		return;
	}
}

// ---------------------------------------------------------------------------
// bank7d.asm

void PauseMenu::load_gfx()
{
	routines_.decompress(rom::PAUSE_MENU_GFX.at(gb_), v0Tiles0);
	uint16_t gfx = transformation_frameset(rom::ACTION_HELP_OWL_GFX.addr, rom::ACTION_HELP_RAIL_GFX,
		rom::ACTION_HELP_VAMPIRE_GFX, 0);
	if (gfx)
		routines_.copy_bc(RomPtr(gb_, rom::ACTION_HELP_OWL_GFX.bank, gfx), v0Tiles0, 0x20 * TILE_SIZE); // the three in one bank
}

// the menu, or in time attack, with the best and current times
void PauseMenu::draw_maps()
{
	bool ta = time_attack();
	uint16_t dest = ta ? v0BGMap1 : v1BGMap1;
	display_.use_vram(VRAM1);
	routines_.decompress(ta ? rom::TIME_ATTACK_PAUSE_MENU_ATTRMAP.at(gb_) : rom::PAUSE_MENU_ATTRMAP.at(gb_), dest);
	display_.use_vram(0);
	routines_.decompress(ta ? rom::TIME_ATTACK_PAUSE_MENU_TILEMAP.at(gb_) : rom::PAUSE_MENU_TILEMAP.at(gb_), dest);
	if (!ta)
		return;
	const Big16 &best = progress_.best_time(progress_.level() >> 3);
	progress_.shown_best_time() = best;
	draw_time(v1BGMap1 + 2 * TILEMAP_WIDTH + 4, best);
	draw_time(v1BGMap1 + 2 * TILEMAP_WIDTH + 11, progress_.level_time_word());
}

// four BCD digits, each two tiles high, a gap after the second
void PauseMenu::draw_time(uint16_t coord, const Big16 &time)
{
	static constexpr uint8_t COLUMNS[4] = {0, 1, 3, 4};
	for (int i = 0; i < 4; i++) {
		uint8_t byte = i / 2 ? time.lo() : time.hi();
		uint8_t digit = (i % 2 ? byte : byte >> 4) & 0x0f;
		uint8_t tile = static_cast<uint8_t>(digit * 2 + 0xa0);
		uint16_t addr = static_cast<uint16_t>((coord & 0xff00) | static_cast<uint8_t>(coord + COLUMNS[i]));
		mem_[addr] = tile;
		mem_[static_cast<uint16_t>(addr + TILEMAP_WIDTH)] = static_cast<uint8_t>(tile + 1);
	}
}

void return_from_action_help(GB *gb)
{
	PauseMenu(gb).return_from_action_help();
}

void run_pause_menu(GB *gb)
{
	PauseMenu(gb).run_state();
}

} // namespace wl3::pause
