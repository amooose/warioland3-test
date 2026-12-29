// The golf building, lobby and clear cutscene; see golf.hpp.
#include "../home/vblank_routines.hpp"
#include "../home/return_level.hpp"
#include "golf.hpp"
#include "../engine/states.hpp"
#include "../data/golf/golf.hpp"

#include <initializer_list>

// golf's ROM data, all in its bank ($72) (RAM through the memory map)
#define GOLF(addr) ::wl3::RomPtr(gb_, BANK_Func_1c86f8, static_cast<uint16_t>(addr))

namespace wl3::golf {

namespace {

// tables in the routines' own code (local labels, not in syms.h)
constexpr uint16_t COURSE_DATA = ADDR_Func_1c87db__data;
constexpr uint16_t COURSE_SCROLL_X = ADDR_GetGolfCourseTargetSCX__scroll_x;
constexpr uint16_t FIRST_GOLF_HOLES = ADDR_Func_1c8911__first_golf_holes;
constexpr uint16_t COURSE_WARIO_FRAMESETS = ADDR_Func_1c86f8__framesets;

constexpr uint8_t VRAM1 = BANK_v1Tiles0;

} // namespace

// ---------------------------------------------------------------------------
// The state tables

void Golf::run_golf_state()
{
	switch (game_.sub_state()) {
	case 0: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case 1: init_lobby(); break;
	case 2: home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); break;
	case 3: handle_lobby(); break;
	case SST_GOLF_HOLE: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case SST_GOLF_HOLE + 1: GolfHole(gb_).init(); break;
	case SST_GOLF_HOLE + 2: home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); break;
	case SST_GOLF_HOLE + 3: GolfHole(gb_).handle(); break;
	case SST_GOLF_EXIT: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case SST_GOLF_EXIT + 1: home::return_to_level_from_golf(gb_); break;
	case SST_GOLF_CLEAR: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case SST_GOLF_CLEAR + 1: init_clear_cutscene(); break;
	case SST_GOLF_CLEAR + 2: home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); break;
	case SST_GOLF_CLEAR + 3: update_clear_cutscene(); break;
	default: impossible(gb_); break;
	}
}

void Golf::run_building_state()
{
	switch (game_.sub_state()) {
	case 0: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case 1: init_building(); break;
	case 2: home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); break;
	case 3: handle_building(); break;
	case 4: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case 5: GolfHole(gb_).init(); break;
	case 6: home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); break;
	case 7: GolfHole(gb_).handle(); break;
	case 8: home::return_to_map(gb_); break;
	default: impossible(gb_); break;
	}
}

// A state outside a jump table: the original jumps to whatever follows it.
// ---------------------------------------------------------------------------
// Shared

// wGolfOAMPtr is stored high byte first
void GolfScreen::set_oam_pointer(uint16_t oam)
{
	golf_.oam_ptr() = oam;
}

void GolfScreen::update_object(GolfObject obj, uint8_t y, uint8_t x, uint16_t frameset)
{
	obj.y() = y;
	obj.x() = x;
	routines_.update_golf_object_animation(frameset, obj.animation());
	load_object_sprite(obj);
}

void GolfScreen::load_object_sprite(GolfObject obj)
{
	obj.frame() = obj.current_frame();
	routines_.load_golf_sprite(obj.sprite());
}

void GolfScreen::clear_golf_ram_from(uint8_t *start)
{
	home::fill(gb_, start, 0, static_cast<uint32_t>(&golf_.ram_end() - start));
}

void GolfScreen::reset_scroll()
{
	display_.scroll_to(0, 0);
}

// ---------------------------------------------------------------------------
// The lobby

void Golf::init_lobby()
{
	routines_.disable_lcd();
	routines_.clear_virtual_oam();
	if (!golf_.area())
		routines_.save_backup_vram();
	golf_.area() = 0x02;
	animation_.animated_tiles_enabled() = 0;
	clear_golf_ram_from(&golf_.predetermined_hole());
	routines_.load_bg_pals(pals::LOBBY.at(gb_));
	routines_.load_ob_pals(pals::LOBBY_2.at(gb_));
	load_lobby_gfx();

	if (!golf_.menu_option()) {
		golf_.wario_state() = GOLF_WARIO_WAITING;
		golf_.wario_y_pos() = SCREEN_HEIGHT_PX;
		golf_.wario_x_pos().lo() = 0x38;
	} else {
		// back from a hole: coming out of the pipe
		golf_.wario_state() = GOLF_WARIO_GOING_IN_PIPE;
		golf_.wario_y_pos() = 0xa0;
		golf_.wario_x_pos().lo() = 0x80;
		golf_.lobby_state() = GOLFLOBBYSTATE_EXIT_PIPE;
	}
	handle_lobby_wario_sprite();

	golf_.menu_option() = 0;
	golf_.num_coins() = progress_.num_coins();
	if (!progress_.num_coins().hi() && progress_.num_coins().lo() < golf_.price())
		object(4).state() = COININFO_NOT_ENOUGH_COINS;

	golf_.vblank_mode() = 0x01;
	GolfHole(gb_).set_lobby_vblank();
	play_music2(gb_, MUSIC_GOLF_LOBBY);
	reset_scroll();
	display_.show(LCDC_DEFAULT);
	++game_.sub_state();
}

// Loads the lobby's gfx, and sets the price of a round from the number of
// treasures collected (shown on the sign).
void Golf::load_lobby_gfx()
{
	display_.use_vram(0);
	routines_.far_decompress(rom::GOLF_LOBBY_GFX.bank, rom::GOLF_LOBBY_GFX.addr, v0Tiles1);
	display_.use_vram(VRAM1);
	routines_.far_decompress(rom::GOLF_LOBBY_GFX.bank, rom::GOLF_LOBBY_ATTRMAP, v1BGMap0);
	display_.use_vram(0);
	routines_.far_decompress(rom::GOLF_LOBBY_GFX.bank, rom::GOLF_LOBBY_TILEMAP, v0BGMap0);

	uint8_t treasures = progress_.num_collected_treasures().lo(); // BCD
	uint8_t price_tiles; // the first of the price's 4 tiles
	if (progress_.num_collected_treasures().hi() || treasures >= GOLF_TREASURES_TIER_3) {
		golf_.price() = GOLF_PRICE_TIER_3;
		price_tiles = 0xfc;
	} else if (treasures >= GOLF_TREASURES_TIER_2) {
		golf_.price() = GOLF_PRICE_TIER_2;
		price_tiles = 0xf8;
	} else {
		golf_.price() = GOLF_PRICE_TIER_1; // already on the sign
		return;
	}
	mem_[v0BGMap0 + 8 * TILEMAP_WIDTH + 11] = price_tiles;
	mem_[v0BGMap0 + 9 * TILEMAP_WIDTH + 11] = static_cast<uint8_t>(price_tiles + 1);
	mem_[v0BGMap0 + 8 * TILEMAP_WIDTH + 12] = static_cast<uint8_t>(price_tiles + 2);
	mem_[v0BGMap0 + 9 * TILEMAP_WIDTH + 12] = static_cast<uint8_t>(price_tiles + 3);
}

void Golf::handle_lobby()
{
	handle_lobby_states();
	update_lobby_animations();
	handle_lobby_wario_sprite();
	routines_.clear_unused_virtual_oam();
	GolfHole(gb_).set_lobby_vblank();
}

void Golf::handle_lobby_states()
{
	switch (golf_.lobby_state()) {
	case GOLFLOBBYSTATE_WAIT_INPUT: lobby_waiting_input(); break;
	case GOLFLOBBYSTATE_WALK_RIGHT: lobby_walking_right(); break;
	case GOLFLOBBYSTATE_WALK_LEFT: lobby_walking_left(); break;
	case GOLFLOBBYSTATE_ENTER_PIPE: lobby_entering_pipe(); break;
	case GOLFLOBBYSTATE_ENTER_DOOR: lobby_entering_door(); break;
	case GOLFLOBBYSTATE_EXIT_PIPE: lobby_exiting_pipe(); break;
	default: impossible(gb_); break;
	}
}

void Golf::set_wario_state(uint8_t state)
{
	golf_.wario_state() = state;
	golf_.vblank_mode() = 0x01;
}

void Golf::lobby_wait_input()
{
	golf_.counter() = 0;
	golf_.wario_duration() = 0;
	golf_.wario_frameset_offset() = 0;
	golf_.lobby_state() = GOLFLOBBYSTATE_WAIT_INPUT;
}

// Down at the pipe pays for a round, up at the door leaves, left and right
// walk between them.
void Golf::lobby_waiting_input()
{
	uint8_t pressed = input_.pressed();
	uint8_t x = golf_.wario_x_coord();
	if (pressed & PAD_DOWN) {
		if (x != 0x78)
			return;
		GolfObject coin_info = object(4);
		if (coin_info.state()) {
			// not enough coins
			play_sfx(gb_, SFX_0E5);
			coin_info.state() = COININFO_SHOW_MESSAGE;
			coin_info.duration() = 0;
			coin_info.frameset_offset() = 0;
			return;
		}
		play_sfx(gb_, SFX_PIPE_ENTER);
		bool borrow;
		progress_.num_coins().lo() = bcd_sub(progress_.num_coins().lo(), golf_.price(), borrow);
		progress_.num_coins().hi() = static_cast<uint8_t>(progress_.num_coins().hi() - borrow);
		set_wario_state(GOLF_WARIO_GOING_IN_PIPE);
		golf_.wario_x_pos().lo() = 0x80;
		golf_.counter() = 0;
		golf_.wario_duration() = 0;
		golf_.wario_frameset_offset() = 0;
		golf_.lobby_state() = GOLFLOBBYSTATE_ENTER_PIPE;
	} else if (pressed & PAD_UP) {
		if (x != 0x38)
			return;
		play_sfx(gb_, SFX_0E6);
		golf_.wario_dir() = 0;
		golf_.wario_duration() = 0;
		golf_.wario_frameset_offset() = 0;
		set_wario_state(GOLF_WARIO_TURNING);
		golf_.lobby_state() = GOLFLOBBYSTATE_ENTER_DOOR;
	} else if (pressed & PAD_RIGHT) {
		if (x >= 0x78)
			return;
		golf_.wario_dir() = 0;
		golf_.wario_duration() = 0;
		golf_.wario_frameset_offset() = 0;
		golf_.wario_state() = GOLF_WARIO_TURNING;
		golf_.wario_y_vel() = 4;
		golf_.vblank_mode() = 0x01;
		golf_.lobby_state() = GOLFLOBBYSTATE_WALK_RIGHT;
	} else if (pressed & PAD_LEFT) {
		if (x < 0x78)
			return;
		golf_.wario_duration() = 0;
		golf_.wario_frameset_offset() = 0;
		set_wario_state(GOLF_WARIO_TURNING);
		golf_.wario_dir() = 0x01;
		golf_.lobby_state() = GOLFLOBBYSTATE_WALK_LEFT;
	}
}

// Wario turns around before walking (wGolfCounter counts the turn).
bool Golf::lobby_turning(bool clear_dir)
{
	uint8_t counter = golf_.counter();
	if (!counter)
		return false;
	if (counter >= 2)
		return true;
	// done turning, start walking
	golf_.counter() = static_cast<uint8_t>(counter + 1);
	if (clear_dir)
		golf_.wario_dir() = 0;
	golf_.wario_duration() = 0;
	golf_.wario_frameset_offset() = 0;
	set_wario_state(GOLF_WARIO_WALKING);
	return false;
}

// to the pipe, with a jump onto it
void Golf::lobby_walking_right()
{
	if (!lobby_turning(true))
		return;
	if (golf_.wario_x_pos().lo() >= 0x58) {
		uint8_t y_vel = golf_.wario_y_vel();
		uint8_t counter = static_cast<uint8_t>(golf_.counter() + 1);
		golf_.counter() = counter;
		if (!(counter & 1))
			--golf_.wario_y_vel();
		golf_.wario_y_pos() = static_cast<uint8_t>(golf_.wario_y_pos() - y_vel);
		if (y_vel >= static_cast<uint8_t>(-16) && golf_.wario_y_pos() >= 0x80)
			golf_.wario_y_pos() = 0x80; // landed
	}
	if (golf_.wario_x_pos().lo() < 0x78) {
		++golf_.wario_x_pos().lo();
		return;
	}
	// reached the pipe
	golf_.wario_y_pos() = 0x80;
	golf_.wario_x_pos().lo() = 0x78;
	set_wario_state(GOLF_WARIO_WAITING);
	lobby_wait_input();
}

// to the door, dropping off the pipe
void Golf::lobby_walking_left()
{
	if (!lobby_turning(false))
		return;
	if (golf_.wario_y_pos() < SCREEN_HEIGHT_PX && golf_.wario_x_pos().lo() < 0x64)
		golf_.wario_y_pos() = static_cast<uint8_t>(golf_.wario_y_pos() + 2);
	if (golf_.wario_x_pos().lo() != 0x38) {
		--golf_.wario_x_pos().lo();
		return;
	}
	// reached the door
	golf_.wario_y_pos() = SCREEN_HEIGHT_PX;
	golf_.wario_x_pos().lo() = 0x38;
	set_wario_state(GOLF_WARIO_WAITING);
	lobby_wait_input();
}

void Golf::lobby_entering_pipe()
{
	if (!golf_.counter()) {
		++golf_.counter();
		golf_.num_coins() = progress_.num_coins();
	}
	if (golf_.wario_y_pos() < 0xb0) {
		++golf_.wario_y_pos();
		return;
	}
	game_.sub_state() = SST_GOLF_HOLE;
}

void Golf::lobby_entering_door()
{
	uint8_t counter = golf_.counter();
	if (!counter)
		return;
	if (counter == 1) {
		golf_.counter() = 2;
		golf_.wario_duration() = 0;
		golf_.wario_frameset_offset() = 0;
		set_wario_state(GOLF_WARIO_ENTERING_DOOR);
		return;
	}
	if (counter < 28) {
		golf_.counter() = static_cast<uint8_t>(counter + 1);
		return;
	}
	golf_.area() = 0;
	golf_.menu_option() = 0;
	stop_music2(gb_);
	game_.sub_state() = SST_GOLF_EXIT;
}

void Golf::lobby_exiting_pipe()
{
	uint8_t y = golf_.wario_y_pos();
	if (y != 0x80) {
		if (y == 0xa0)
			play_sfx(gb_, SFX_PIPE_ENTER);
		golf_.wario_y_pos() = static_cast<uint8_t>(y - 1);
		return;
	}
	golf_.wario_state() = GOLF_WARIO_WAITING;
	golf_.wario_x_pos().lo() = 0x78;
	golf_.vblank_mode() = 0x01;
	lobby_wait_input();
}

void Golf::update_lobby_animations()
{
	set_oam_pointer(sprites::LOBBY_ANIMATIONS);
	update_object(object(1), 0x28, 0x24, frames::LOBBY_ANIMATIONS);
	update_object(object(3), 0x2d, 0x8c, frames::LOBBY_ANIMATIONS_2);
	update_object(object(5), 0x60, 0x28, frames::LOBBY_ANIMATIONS_3);

	// the "not enough coins" message
	GolfObject coin_info = object(4);
	if (coin_info.state() != COININFO_SHOW_MESSAGE)
		return;
	coin_info.y() = 0x50;
	coin_info.x() = 0x38;
	uint16_t frameset = progress_.language() ? frames::LOBBY_ANIMATIONS_LANGUAGE : frames::LOBBY_ANIMATIONS_NOT_LANGUAGE;
	if (routines_.update_golf_object_animation(frameset, coin_info.animation())) {
		coin_info.state() = COININFO_NOT_ENOUGH_COINS;
		return;
	}
	coin_info.frame() = coin_info.current_frame();
	routines_.load_golf_sprite(coin_info.sprite());
}

void Golf::handle_lobby_wario_sprite()
{
	golf_.wario_y_coord() = golf_.wario_y_pos();
	golf_.wario_x_coord() = golf_.wario_x_pos().lo();
	routines_.update_golf_wario_animation();
	GolfHole(gb_).load_wario_state_gfx();
	// a step sound at the start of each walk cycle
	if (golf_.wario_state() == GOLF_WARIO_WALKING && golf_.wario_frameset_offset() == 0x2 &&
		!golf_.wario_duration())
		play_sfx(gb_, SFX_WALK);
}

// ---------------------------------------------------------------------------
// The clear cutscene

void Golf::init_clear_cutscene()
{
	routines_.disable_lcd();
	routines_.clear_virtual_oam();
	clear_golf_ram_from(&golf_.ram_start());
	routines_.load_bg_pals(pals::CLEAR_CUTSCENE.at(gb_));
	routines_.load_ob_pals(pals::CLEAR_CUTSCENE_2.at(gb_));

	display_.use_vram(0);
	routines_.far_decompress(rom::GOLF_MENU_GFX.bank, rom::GOLF_MENU_GFX.addr, v0Tiles0);
	display_.use_vram(VRAM1);
	routines_.far_decompress(rom::GOLF_CLEAR_TILEMAP.bank, rom::GOLF_CLEAR_ATTRMAP, v0BGMap0);
	display_.use_vram(0);
	routines_.far_decompress(rom::GOLF_CLEAR_TILEMAP.bank, rom::GOLF_CLEAR_TILEMAP.addr, v0BGMap0);

	object(1).y() = 0x70;
	update_clear_cutscene_animation();
	VBLANK_GOLF_CLEAR.install(gb_);
	reset_scroll();
	display_.show(LCDC_DEFAULT);
	++game_.sub_state();
}

// The trophy rises, then holds.
void Golf::update_clear_cutscene()
{
	GolfObject trophy = object(1);
	if (trophy.state()) {
		if (golf_.counter() >= 0x40) {
			game_.sub_state() = SST_GOLF_EXIT;
			return;
		}
		++golf_.counter();
	} else if (trophy.y() == 0x50) {
		golf_.counter() = 0;
		trophy.frameset_offset() = 0;
		trophy.state() = 1;
	} else {
		if (!(golf_.counter() & 0x0f))
			play_sfx(gb_, SFX_01F);
		++golf_.counter();
		if (!(golf_.counter() & 0x03))
			--trophy.y();
	}
	update_clear_cutscene_animation();
}

void Golf::update_clear_cutscene_animation()
{
	set_oam_pointer(sprites::CLEAR_CUTSCENE_ANIMATION);
	GolfObject trophy = object(1);
	uint16_t frameset = trophy.state() ? frames::CLEAR_CUTSCENE_ANIMATION_TROPHY : frames::CLEAR_CUTSCENE_ANIMATION_NOT_TROPHY;
	routines_.update_golf_object_animation(frameset, trophy.animation());
	trophy.frame() = trophy.current_frame();
	trophy.x() = 0x58;
	routines_.load_golf_sprite(trophy.sprite());
	routines_.clear_unused_virtual_oam();
}

// ---------------------------------------------------------------------------
// The golf building: choosing a course

void Golf::init_building()
{
	routines_.disable_lcd();
	routines_.clear_virtual_oam();
	animation_.tiles_frame_duration() = 0x08;
	animation_.tiles_gfx() = 0x0f;
	animation_.tiles_frame_count() = 0;
	animation_.tiles_frame() = 0;
	animation_.animated_tiles_enabled() = 1;
	if (!golf_.area())
		routines_.save_backup_vram();
	if (!golf_.menu_option())
		golf_.area() = 0x01;
	clear_golf_ram_from(&golf_.predetermined_hole());
	golf_.has_all_musical_coin_flags() = routines_.check_has_all_musical_coin_flags();

	draw_course_menu();
	routines_.load_bg_pals(&golf_.bg_pals());
	routines_.load_ob_pals(pals::CLEAR_CUTSCENE_2.at(gb_));
	golf_.num_coins() = progress_.num_coins();
	update_building_animations();
	GolfHole(gb_).set_building_vblank();
	routines_.play_new_music(MUSIC_GOLF_LOBBY);

	display_.set_scroll_y(0);
	screen_.scy() = 0;
	uint8_t scx = golf_.menu_target_scx();
	display_.set_scroll_x(scx);
	screen_.scx() = scx;
	display_.show(LCDC_DEFAULT);
	++game_.sub_state();
}

// The course menu, with the best score of each course.
void Golf::draw_course_menu()
{
	display_.use_vram(0);
	routines_.far_decompress(rom::GOLF_MENU_GFX.bank, rom::GOLF_MENU_GFX.addr, v0Tiles0);
	display_.use_vram(VRAM1);
	routines_.far_decompress(rom::GOLF_BUILDING_COURSES_ATTRMAP.bank, rom::GOLF_BUILDING_COURSES_ATTRMAP.addr, v1BGMap0);
	golf_.course() = golf_.menu_option();
	load_course();
	set_course_target_scx();
	routines_.copy(&golf_.course_tile_map(), v0BGMap0 + 6 * TILEMAP_WIDTH, 7 * TILEMAP_WIDTH);
	display_.use_vram(0);
	// (in the ROM bank load_course left in wTempBank)
	uint16_t tilemap = golf_.has_all_musical_coin_flags() ? rom::GOLF_BUILDING_COURSES_UNLOCKED_TILEMAP :
		rom::GOLF_BUILDING_COURSES_LOCKED_TILEMAP;
	home::far_decompress(gb_, tilemap, v0BGMap0);

	// Each score is a sign (none for 0) and two big digits, 2 tiles high,
	// in a row starting at (2, 13). Only the low byte of the position
	// changes, as in the original.
	constexpr uint16_t start = v0BGMap0 + 13 * TILEMAP_WIDTH + 2;
	uint8_t pos = static_cast<uint8_t>(start);
	auto put = [&](uint8_t tile) { mem_[static_cast<uint16_t>((start & 0xff00) | pos)] = tile; };
	for (int course = 0; course < NUM_GOLF_COURSES; course++) {
		uint8_t score = golf_.best_scores(course);
		uint8_t tens, ones;
		if (score >= GOLF_BASE_SCORE + 100) { // no score yet
			tens = ones = 10;
			put(0);
			pos = static_cast<uint8_t>(pos + TILEMAP_WIDTH);
			put(0);
		} else {
			uint8_t value;
			uint8_t sign;
			if (score > GOLF_BASE_SCORE) {
				sign = 0xd2; // +
				value = static_cast<uint8_t>(score - GOLF_BASE_SCORE);
			} else if (score == GOLF_BASE_SCORE) {
				sign = 0xbe;
				value = 0;
			} else {
				sign = 0xd4; // -
				value = static_cast<uint8_t>(GOLF_BASE_SCORE - score);
			}
			put(sign);
			pos = static_cast<uint8_t>(pos + TILEMAP_WIDTH);
			put(static_cast<uint8_t>(sign + 1));
			tens = value / 10;
			ones = value % 10;
		}
		for (uint8_t digit : {tens, ones}) {
			uint8_t tile = static_cast<uint8_t>(digit * 2 + 0xa0);
			pos = static_cast<uint8_t>(pos - (TILEMAP_WIDTH - 1));
			put(tile);
			pos = static_cast<uint8_t>(pos + TILEMAP_WIDTH);
			put(static_cast<uint8_t>(tile + 1));
		}
		pos = static_cast<uint8_t>(pos - 0x1a);
	}
}

// The course's tilemap (to wGolfCourseTileMap) and palettes (to golf_bg_pals)
void Golf::load_course()
{
	game_.temp_bank() = rom::GOLF_BUILDING_COURSE1_TILEMAP_BANK; // BANK("Golf Gfx 2")
	uint16_t entry = static_cast<uint16_t>(COURSE_DATA + static_cast<uint8_t>(golf_.course() * 4));
	routines_.far_copy(GOLF(entry).word(), &golf_.course_tile_map(), 7 * TILEMAP_WIDTH);
	routines_.copy(GOLF(GOLF(static_cast<uint16_t>(entry + 2)).word()), &golf_.bg_pals(), 8 * 8);
}

void Golf::set_course_target_scx()
{
	golf_.menu_target_scx() = GOLF(COURSE_SCROLL_X + golf_.course())[0];
}

void Golf::handle_building()
{
	switch (golf_.building_state()) {
	case 0: handle_course_menu(); break;
	case 1: scroll_to_course(); break;
	case 2: stop_scrolling(); break;
	case 3: pay_for_course(); break;
	default: impossible(gb_); break;
	}
	update_building_animations();
	routines_.clear_unused_virtual_oam();
	if (game_.sub_state() == 0x08) {
		// leaving
		golf_.area() = 0;
		golf_.menu_option() = 0;
	}
	GolfHole(gb_).set_building_vblank();
}

// A picks the course (if Wario can pay), B leaves, left and right scroll
// through the courses (the fourth only with all Musical Coins).
void Golf::handle_course_menu()
{
	uint8_t pressed = input_.pressed();
	if (pressed & PAD_A) {
		if (!progress_.num_coins().hi() && progress_.num_coins().lo() < GOLF_BUILDING_PRICE) {
			play_sfx(gb_, SFX_0E5);
			return;
		}
		bool borrow;
		progress_.num_coins().lo() = bcd_sub(progress_.num_coins().lo(), GOLF_BUILDING_PRICE, borrow);
		progress_.num_coins().hi() = static_cast<uint8_t>(progress_.num_coins().hi() - borrow);
		golf_.building_state() = 0x03;
		return;
	}
	if (pressed & PAD_B) {
		game_.sub_state() = 0x08;
		return;
	}
	uint8_t &option = golf_.menu_option();
	bool all_courses = golf_.has_all_musical_coin_flags();
	if (pressed & PAD_RIGHT) {
		golf_.menu_scrolling_dir() = 0;
		uint8_t course = option;
		if (course == GOLF_COURSE_4 || (course == GOLF_COURSE_3 && !all_courses))
			option = GOLF_COURSE_1;
		else
			option = static_cast<uint8_t>(course + 1);
	} else if (pressed & PAD_LEFT) {
		golf_.menu_scrolling_dir() = 0x1;
		uint8_t course = option;
		if (course)
			option = static_cast<uint8_t>(course - 1);
		else
			option = all_courses ? GOLF_COURSE_4 : GOLF_COURSE_3;
	} else {
		return;
	}

	play_sfx(gb_, SFX_0E2);
	golf_.building_state() = 0x01;
	golf_.vblank_mode() = 0x01;
	golf_.course() = option;
	load_course();
	routines_.far_copy(rom::GOLF_BUILDING_COURSE_SCROLLING_ATTRMAP, &golf_.building_course_attr_map(), 7 * TILEMAP_WIDTH);
	set_course_target_scx();
}

void Golf::scroll_to_course()
{
	uint8_t target = golf_.menu_target_scx();
	bool left = golf_.menu_scrolling_dir();
	uint8_t scx = screen_.scx();
	if (scx == target) {
		golf_.building_state() = 0x02;
		golf_.vblank_mode() = 0x02;
		return;
	}
	screen_.scx() = static_cast<uint8_t>(left ? scx - 4 : scx + 4);
}

void Golf::stop_scrolling()
{
	golf_.building_state() = 0;
	golf_.vblank_mode() = 0x03;
}

// Counts the price off the coins, then starts the course's first hole.
void Golf::pay_for_course()
{
	uint8_t counter = golf_.counter();
	if (counter < 0x32) { // GOLF_BUILDING_PRICE, in decimal
		golf_.counter() = static_cast<uint8_t>(counter + 1);
		if (!(counter & 0x03))
			play_sfx(gb_, SFX_12B);
		bool borrow;
		golf_.num_coins().lo() = bcd_sub(golf_.num_coins().lo(), 1, borrow);
		golf_.num_coins().hi() = static_cast<uint8_t>(golf_.num_coins().hi() - borrow);
		return;
	}
	play_sfx(gb_, SFX_SELECTION);
	golf_.predetermined_hole() = GOLF(FIRST_GOLF_HOLES + golf_.menu_option())[0];
	game_.sub_state() = 0x04;
}

void Golf::update_building_animations()
{
	set_oam_pointer(sprites::CLEAR_CUTSCENE_ANIMATION);
	update_object(object(1), 0x42, 0x58, frames::BUILDING_ANIMATIONS);
	update_object(object(3), 0x2a, 0x58, frames::BUILDING_ANIMATIONS_2);
	update_object(object(4), SCREEN_WIDTH_PX, 0x58, frames::BUILDING_ANIMATIONS_3);
	if (golf_.building_state())
		return;
	update_object(object(5), 0x76, 0x6c, frames::BUILDING_ANIMATIONS_4);

	// Wario, posing for the course in the menu
	GolfObject golfer = wario();
	golfer.duration() = 0;
	golfer.frameset_offset() = 0;
	golfer.y() = 0x76;
	golfer.x() = 0x6c;
	uint16_t frameset =
		GOLF(static_cast<uint16_t>(COURSE_WARIO_FRAMESETS + static_cast<uint8_t>(golf_.menu_option() * 2))).word();
	routines_.update_golf_object_animation(frameset, golfer.animation());
	golfer.frame() = golfer.current_frame();
	routines_.load_golf_sprite(golfer.sprite());

	update_object(paragoom_sprite(), 0x50, 0x55, frames::BUILDING_ANIMATIONS_5);
}

void run_golf(GB *gb)
{
	Golf(gb).run_golf_state();
}

void run_golf_building(GB *gb)
{
	Golf(gb).run_building_state();
}

} // namespace wl3::golf
