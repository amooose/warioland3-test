// The golf holes; see golf.hpp.
#include "golf.hpp"
#include "../home/vblank_routines.hpp"
#include "../data/golf/hole.hpp"

#include <initializer_list>

// golf's ROM data, all in its bank ($72) (RAM through the memory map)
#define GOLF(addr) ::wl3::RomPtr(gb_, BANK_Func_1c86f8, static_cast<uint16_t>(addr))

namespace wl3::golf {

namespace {

constexpr uint8_t GROUND_LO = static_cast<uint8_t>(PARAGOOM_GROUND_LEVEL);
constexpr uint8_t GROUND_HI = static_cast<uint8_t>(PARAGOOM_GROUND_LEVEL >> 8);

// Compare16Bit: 0 if a < b, 1 if equal, 2 if a > b
uint8_t compare16(uint16_t a, uint16_t b)
{
	return a < b ? 0 : a == b ? 1 : 2;
}

// a % b, as the asm's subtraction loop computes it (b = 0 never ends)
uint8_t remainder(uint8_t a, uint8_t b)
{
	return static_cast<uint8_t>(a % b);
}

} // namespace

// ---------------------------------------------------------------------------
// Setting up a hole

void GolfHole::init()
{
	routines_.disable_lcd();
	routines_.clear_virtual_oam();
	animation_.animated_tiles_enabled() = 0;

	clear_golf_ram_from(&golf_.hole_ram_start());

	uint16_t pals = GOLF(static_cast<uint16_t>(COURSE_PALS + static_cast<uint8_t>(golf_.menu_option() * 2))).word();
	routines_.load_bg_pals(GOLF(pals));
	routines_.load_ob_pals(pals::INIT.at(gb_));

	display_.use_vram(VRAM1);
	routines_.far_decompress(rom::GOLF_GFX.bank, rom::GOLF_FLAG_GFX, v1Tiles0);
	display_.use_vram(0);
	routines_.far_decompress(rom::GOLF_GFX.bank, rom::GOLF_GFX.addr, v0Tiles1);
	game_.temp_bank() = rom::WARIO_IDLE_GFX.bank;
	routines_.far_copy(rom::WARIO_IDLE_GFX.addr, v0Tiles0, 0x80 * TILE_SIZE);

	reset_scroll();
	display_.place_window(159 + WX_OFS, 0);
	golf_.wx() = 159 + WX_OFS;

	set_up_hole();
	set_hole_vblank();
	play_music2(gb_, MUSIC_GOLF);
	display_.show(LCDC_DEFAULT); // (set_hole_vblank already chose it)
	++game_.sub_state();
}

void GolfHole::set_up_hole()
{
	pick_and_load_hole();
	show_flag_and_par();
	set_up_objects();
}

// The hole is wPredeterminedGolfHole (on a course), else a random one of
// the first 8, 16 or all 24, by the number of treasures collected.
void GolfHole::pick_and_load_hole()
{
	game_.temp_bank() = rom::GOLF_GFX.bank;
	uint8_t hole;
	if (uint8_t predetermined = golf_.predetermined_hole()) {
		hole = static_cast<uint8_t>(predetermined - 1);
	} else {
		golf_.hole_tier() = GOLF_HOLE_TIER_3;
		uint8_t treasures = progress_.num_collected_treasures().lo(); // BCD
		if (!progress_.num_collected_treasures().hi() && treasures < GOLF_TREASURES_TIER_3)
			golf_.hole_tier() = treasures < GOLF_TREASURES_TIER_2 ? GOLF_HOLE_TIER_1 : GOLF_HOLE_TIER_2;
		uint8_t tier = golf_.hole_tier();
		uint8_t div = random_byte(gb_);
		if (!tier) {
			impossible(gb_); // the asm's loop never ends
			return;
		}
		hole = remainder(div, tier);
	}

	// a hole: 4 pointers to its tilemaps and attribute maps (in the order
	// they're used, from the last), then one to its data
	uint16_t entry = static_cast<uint16_t>(rom::GOLF_HOLES + hole * 10);
	auto pointer = [&](int i) -> uint16_t { return GOLF(static_cast<uint16_t>(entry + i * 2)).word(); };
	display_.use_vram(VRAM1);
	routines_.far_decompress(rom::GOLF_GFX.bank, pointer(4), 7 * TILEMAP_WIDTH + v0BGMap0);
	routines_.far_decompress(rom::GOLF_GFX.bank, rom::GOLF_BACKGROUND1_ATTRMAP, v1BGMap0);
	routines_.far_decompress(rom::GOLF_GFX.bank, pointer(3), 7 * TILEMAP_WIDTH + v1BGMap1);
	routines_.far_decompress(rom::GOLF_GFX.bank, rom::GOLF_BACKGROUND2_ATTRMAP, v1BGMap1);
	display_.use_vram(0);
	routines_.far_decompress(rom::GOLF_GFX.bank, pointer(2), 7 * TILEMAP_WIDTH + v0BGMap0);
	routines_.far_decompress(rom::GOLF_GFX.bank, rom::GOLF_BACKGROUND1_TILEMAP, v0BGMap0);
	routines_.far_decompress(rom::GOLF_GFX.bank, pointer(1), 7 * TILEMAP_WIDTH + v0BGMap1);
	routines_.far_decompress(rom::GOLF_GFX.bank, rom::GOLF_BACKGROUND2_TILEMAP, v0BGMap1);
	routines_.far_copy(pointer(0), &golf_.hole_data(), static_cast<uint16_t>(&golf_.hole_data_end() - &golf_.hole_data()));
	golf_.hole_hole_x_pos() = golf_.hole_x();
}

// The flag's hole number, the par, the flag (outside the golf building)
// and the stroke number, in VRAM bank 1.
void GolfHole::show_flag_and_par()
{
	display_.use_vram(VRAM1);
	uint8_t number;
	if (golf_.area() != 0x02) {
		golf_.max_strokes() = static_cast<uint8_t>(golf_.par() + MAX_GOLF_COURSE_STROKES);
		number = golf_.course_hole();
	} else {
		// in the Golf Building, the strokes can't exceed the par
		golf_.max_strokes() = golf_.par();
		number = static_cast<uint8_t>(golf_.par() - 1);
	}
	auto tiles = [](uint8_t tile) { return static_cast<uint16_t>(v1Tiles0 + tile * 0x10); };
	routines_.copy(rom::GOLF_FLAG_NUMBERS_GFX.at(gb_) + (static_cast<uint8_t>(number << 4 | number >> 4)),
		tiles(0x01), 0x10);

	uint8_t par = static_cast<uint8_t>(golf_.par() - 1);
	uint8_t par_gfx = static_cast<uint8_t>((par << 4 | par >> 4) - 2 * 0x10);
	for (uint8_t tile : {0x2b, 0x4b, 0x6b, 0x8b})
		routines_.copy(rom::GOLF_PAR_NUMBERS_GFX.at(gb_) + (par_gfx), tiles(tile), 0x10);

	if (golf_.area() != 0x02) {
		uint16_t flag = rom::GOLF_HOLE_FLAG_GFX;
		for (uint16_t dest : {tiles(0x20), tiles(0x40), tiles(0x60), static_cast<uint16_t>(v0Tiles1)}) {
			routines_.copy(GOLF(flag), dest, 6 * 0x10);
			flag = static_cast<uint16_t>(flag + 6 * 0x10);
		}
	}

	print_stroke_number();
	routines_.copy(&golf_.queued_tiles(), tiles(0xf0), 4 * 0x10);
	display_.use_vram(0);
}

void GolfHole::set_up_objects()
{
	set_oam_pointer(sprites::SET_UP_OBJECTS);
	golf_.shot_power_gauge_cursor() = BASE_SHOT_POWER;
	static const uint8_t positions[] = {
		0x58, 0x00, 0x40, 0x00, // Wario's y and x
		static_cast<uint8_t>(PARAGOOM_TEE_BOX_LEVEL), static_cast<uint8_t>(PARAGOOM_TEE_BOX_LEVEL >> 8),
		0x80, 0x00, // the Para-Goom's y and x
	};
	for (unsigned i = 0; i < sizeof(positions); i++)
		(&golf_.wario_y_pos())[i] = positions[i];
	update_ui();
	update_paragoom();
	update_wario();
	routines_.clear_unused_virtual_oam();
}

// The stroke number's two big digits, to golf_queued_tiles (the V-Blank function
// copies them to VRAM).
void GolfHole::print_stroke_number()
{
	uint8_t stroke = golf_.stroke();
	uint8_t tens = static_cast<uint8_t>(stroke / 10), ones = static_cast<uint8_t>(stroke % 10);
	routines_.copy(rom::GOLF_STROKE_NUMBERS_GFX.at(gb_) + (tens * 2 * 16), &golf_.queued_tiles(), 2 * 16);
	routines_.copy(rom::GOLF_STROKE_NUMBERS_GFX.at(gb_) + (ones * 2 * 16), &golf_.queued_tiles() + 2 * 16, 2 * 16);
}

// ---------------------------------------------------------------------------
// Each frame

void GolfHole::handle()
{
	set_oam_pointer(sprites::SET_UP_OBJECTS);
	run_state();
	update_ui();
	update_paragoom();
	update_wario();
	routines_.clear_unused_virtual_oam();
	load_wario_state_gfx();
	set_hole_vblank();
}

void GolfHole::run_state()
{
	switch (golf_.hole_state()) {
	case GOLFHOLESTATE_WAIT_INPUT: state_wait_input(); break;
	case GOLFHOLESTATE_SCROLL: state_scroll(); break;
	case GOLFHOLESTATE_SELECT_SHOT_POWER: state_select_shot_power(); break;
	case GOLFHOLESTATE_SELECT_SHOT_SPIN: state_select_shot_spin(); break;
	case GOLFHOLESTATE_START_SHOT: state_start_shot(); break;
	case GOLFHOLESTATE_SHOT: state_shot(); break;
	case GOLFHOLESTATE_BOUNCE: state_bounce(); break;
	case GOLFHOLESTATE_SPECIAL_TERRAIN: state_special_terrain(); break;
	case GOLFHOLESTATE_WALK: state_walk(); break;
	case GOLFHOLESTATE_BETWEEN_SHOTS: state_between_shots(); break;
	case GOLFHOLESTATE_CLEARED: state_cleared(); break;
	case GOLFHOLESTATE_GAME_OVER: state_game_over(); break;
	case GOLFHOLESTATE_PAUSE: state_pause(); break;
	case GOLFHOLESTATE_RESULT: state_result(); break;
	default: impossible(gb_); break;
	}
}

// Func_1c8957: an unreferenced state table for a hole on its own
void GolfHole::run_unreferenced_state()
{
	switch (game_.sub_state()) {
	case 0: home::fade_bg_to_white(gb_, FADE_SPEED_SLOW); break;
	case 1: init(); break;
	case 2: home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW); break;
	case 3: handle(); break;
	case 4: break; // Func_1c8fb7: nothing
	default: impossible(gb_); break;
	}
}

// ---------------------------------------------------------------------------
// The states

// Select pauses, A starts a shot, left and right look along the hole.
void GolfHole::state_wait_input()
{
	uint16_t scroll = golf_.x_scroll();
	uint8_t pressed = input_.pressed();
	if (pressed & PAD_SELECT) {
		play_sfx(gb_, SFX_0E4);
		object(3).duration() = 0;
		object(3).frameset_offset() = 0;
		golf_.hole_state() = GOLFHOLESTATE_PAUSE;
		return;
	}
	if (pressed & PAD_A) {
		play_sfx(gb_, SFX_0E9);
		overlay_text().clear();
		golf_.result() = 0;
		golf_.hole_state() = GOLFHOLESTATE_SELECT_SHOT_POWER;
		golf_.stroke_terrain() = golf_.terrain();
		golf_.terrain_before_shot() = golf_.terrain_landed_on();
		// where the Para-Goom was, for a ball out of play
		golf_.last_para_goom_y_pos() = golf_.para_goom_y_pos();
		golf_.last_para_goom_x_pos() = golf_.para_goom_x_pos();
		return;
	}
	uint8_t dir;
	if (pressed & PAD_RIGHT) {
		if ((scroll >> 8) && static_cast<uint8_t>(scroll) >= static_cast<uint8_t>(MAX_GOLF_X_SCROLL))
			return;
		dir = 0;
	} else if (pressed & PAD_LEFT) {
		if (!scroll)
			return;
		dir = 1;
	} else {
		return;
	}
	golf_.hole_scrolling_dir() = dir;
	golf_.temp_x_scroll() = golf_.x_scroll();
	golf_.hole_state() = GOLFHOLESTATE_SCROLL;
}

// Looking along the hole, with a ghost Para-Goom where the shot would land
// at the default power.
void GolfHole::state_scroll()
{
	scroll_by_input();

	uint16_t x = static_cast<uint16_t>(golf_.para_goom_x_pos() >> 2);
	uint8_t terrain = golf_.terrain();
	uint8_t distance = terrain == GOLF_TERRAIN_ROUGH ? 0x80 : terrain == GOLF_TERRAIN_BUNKER ? 0x50 : 0xa0;
	x = static_cast<uint16_t>(golf_.hole_direction() ? x - distance : x + distance);
	if (!in_view(x))
		return;
	GolfObject ghost = paragoom_ghost();
	ghost.x() = static_cast<uint8_t>(static_cast<uint8_t>(x) + OAM_X_OFS - screen_.scx());
	ghost.y() = 0x72;
	routines_.update_golf_object_animation(frames::STATE_SCROLL, ghost.animation());
	load_object_sprite(ghost);
}

// A or B goes back; the d-pad scrolls further (while held), else it scrolls
// back to where it started.
void GolfHole::scroll_by_input()
{
	if (input_.pressed() & (PAD_A | PAD_B)) {
		golf_.x_scroll() = golf_.temp_x_scroll();
		golf_.hole_state() = GOLFHOLESTATE_WAIT_INPUT;
		update_display_mode();
		return;
	}
	uint16_t scroll = golf_.x_scroll();
	bool left = golf_.hole_scrolling_dir();
	uint8_t down = input_.down();
	if (!left && (down & PAD_RIGHT)) {
		if ((scroll >> 8) && static_cast<uint8_t>(scroll) >= static_cast<uint8_t>(MAX_GOLF_X_SCROLL))
			return; // can't scroll further right
		golf_.x_scroll() = static_cast<uint16_t>(scroll + 1);
		update_display_mode();
		return;
	}
	if (left && (down & PAD_LEFT)) {
		if (!scroll)
			return; // can't scroll further left
		golf_.x_scroll() = static_cast<uint16_t>(scroll - 1);
		update_display_mode();
		return;
	}
	// scroll back
	scroll = static_cast<uint16_t>(left ? scroll + 1 : scroll - 1);
	golf_.x_scroll() = scroll;
	if (scroll == golf_.temp_x_scroll())
		golf_.hole_state() = GOLFHOLESTATE_WAIT_INPUT;
	update_display_mode();
}

// The power gauge rises (faster in its upper half) and falls back; A picks
// the power. Letting it fall to 0 is a miss.
void GolfHole::state_select_shot_power()
{
	uint8_t &cursor = golf_.shot_power_gauge_cursor();
	if (!golf_.is_power_gauge_falling()) {
		uint8_t power = static_cast<uint8_t>(cursor + (cursor >= 16 ? 2 : 1));
		cursor = power;
		if (power >= MAX_SHOT_POWER) {
			play_sfx(gb_, SFX_0EA);
			golf_.is_power_gauge_falling() = TRUE;
		}
	} else {
		uint8_t power = cursor;
		cursor = static_cast<uint8_t>(power - 2);
		if (power < 2) {
			golf_.counter() = 0;
			cursor = 0;
			golf_.hole_state() = GOLFHOLESTATE_START_SHOT;
			return;
		}
	}
	if (!(input_.pressed() & PAD_A))
		return;

	wario().duration() = 0;
	wario().frameset_offset() = 0;
	object(5).state() = 1;
	golf_.hole_state() = GOLFHOLESTATE_SELECT_SHOT_SPIN;
	uint8_t power = cursor;
	golf_.selected_shot_power_gauge() = power;
	static const uint8_t limits[] = {16, 24, 32, 40, 48, 56, 64, 70, 74};
	static const uint8_t levels[] = {
		SHOT_POWER_0, SHOT_POWER_1, SHOT_POWER_2, SHOT_POWER_3, SHOT_POWER_4,
		SHOT_POWER_5, SHOT_POWER_6, SHOT_POWER_7, SHOT_POWER_8, SHOT_POWER_9,
	};
	unsigned level = 0;
	while (level < sizeof(limits) && power >= limits[level])
		level++;
	golf_.shot_power_level() = levels[level];

	uint16_t vels = static_cast<uint16_t>(SHOT_POWER_VELS + static_cast<uint8_t>(golf_.shot_power_level() << 1));
	golf_.shot_y_vel().lo() = GOLF(vels)[0];
	golf_.shot_y_vel().hi() = 0;
	golf_.shot_x_vel() = GOLF(static_cast<uint16_t>(vels + 1))[0];

	// a shot from the rough or a bunker goes less high
	uint8_t terrain = golf_.terrain();
	uint8_t y_vel = golf_.shot_y_vel().lo();
	if (terrain == GOLF_TERRAIN_ROUGH) {
		golf_.shot_y_vel().lo() = static_cast<uint8_t>(static_cast<uint8_t>(y_vel * 3 + 3) >> 2);
		golf_.shot_terrain_modifier() = SHOT_MODIFIER_ROUGH;
	} else if (terrain == GOLF_TERRAIN_BUNKER) {
		golf_.shot_y_vel().lo() = static_cast<uint8_t>((static_cast<uint8_t>(y_vel + 1) >> 1) - 1);
		golf_.shot_terrain_modifier() = SHOT_MODIFIER_BUNKER;
	} else {
		golf_.shot_terrain_modifier() = SHOT_MODIFIER_NONE;
	}
}

// The gauge again, for the spin: A picks it by how far it went.
void GolfHole::state_select_shot_spin()
{
	uint8_t &gauge = golf_.selected_shot_power_gauge();
	bool check_a = true;
	if (!golf_.is_power_gauge_falling()) {
		uint8_t value = static_cast<uint8_t>(gauge + (gauge >= 16 ? 2 : 1));
		gauge = value;
		if (value >= MAX_SHOT_POWER) {
			play_sfx(gb_, SFX_0EA);
			golf_.is_power_gauge_falling() = TRUE;
		}
	} else {
		uint8_t value = gauge;
		gauge = static_cast<uint8_t>(value - 2);
		if (value < 2) {
			gauge = 0;
			check_a = false;
		}
	}
	if (check_a && !(input_.pressed() & PAD_A))
		return;

	golf_.counter() = 0;
	golf_.hole_state() = GOLFHOLESTATE_START_SHOT;
	uint8_t value = gauge;
	uint8_t spin = SHOT_MISS;
	if (value >= 2 && value < 5)
		spin = SHOT_BACKSPIN;
	else if (value >= 5 && value < 11)
		spin = SHOT_NORMAL;
	else if (value >= 11 && value < 14)
		spin = SHOT_TOPSPIN;
	golf_.shot_spin() = spin;
}

// Wario's swing: wGolfCounter steps it (the animation advances it too).
void GolfHole::state_start_shot()
{
	uint8_t counter = golf_.counter();
	switch (counter) {
	case 0:
		golf_.counter() = 1;
		++golf_.stroke();
		golf_.vblank_mode() = 0x03;
		print_stroke_number();
		return;
	case 1:
		golf_.counter() = 2;
		play_sfx(gb_, SFX_0ED);
		wario().duration() = 0;
		wario().frameset_offset() = 0;
		golf_.wario_state() = GOLF_WARIO_CHARGING;
		golf_.vblank_mode() = 0x02;
		return;
	case 3:
		golf_.counter() = 4;
		wario().duration() = 0;
		wario().frameset_offset() = 0;
		if (golf_.shot_power_gauge_cursor() && golf_.shot_spin()) {
			play_sfx(gb_, SFX_017);
			golf_.wario_state() = GOLF_WARIO_ATTACKING_1;
		} else {
			play_sfx(gb_, SFX_0E8);
			golf_.wario_state() = GOLF_WARIO_MISSING;
			golf_.vblank_mode() = 0x02;
		}
		return;
	}
	if (counter < 5)
		return;

	golf_.counter() = 0;
	wario().duration() = 0;
	wario().frameset_offset() = 0;
	if (golf_.wario_state() == GOLF_WARIO_MISSING) {
		golf_.vblank_mode() = 0x02;
		golf_.wario_state() = GOLF_WARIO_IDLING;
		golf_.hole_state() = GOLFHOLESTATE_BETWEEN_SHOTS;
		return;
	}
	golf_.shot_direction() = golf_.hole_direction();
	golf_.para_goom_frameset_offset() = 0;
	golf_.para_goom_state() = GOLF_PARAGOOM_1;
	golf_.wario_state() = GOLF_WARIO_ATTACKING_2;
	golf_.next_hole_state() = GOLFHOLESTATE_BOUNCE;
	golf_.hole_state() = GOLFHOLESTATE_SHOT;
}

// The Para-Goom flies; when it lands (and bounces), the bounce gets its
// velocities by the shot's power and spin.
void GolfHole::state_shot()
{
	update_paragoom_x();
	update_paragoom_y();
	align_x_scroll();
	update_display_mode();
	if (golf_.hole_state() == GOLFHOLESTATE_SHOT)
		return;

	golf_.next_hole_state() = GOLFHOLESTATE_WALK;
	uint8_t spin = golf_.shot_spin();
	uint16_t table = NORMAL_BOUNCE_VELS;
	if (spin == SHOT_TOPSPIN)
		table = TOPSPIN_BOUNCE_VELS;
	else if (spin != SHOT_NORMAL)
		golf_.shot_direction() ^= 0x1; // backspin bounces back
	uint16_t vels = static_cast<uint16_t>(table + static_cast<uint8_t>(golf_.shot_power_level() << 1));
	golf_.shot_y_vel().lo() = GOLF(vels)[0];
	golf_.shot_y_vel().hi() = 0;
	golf_.shot_x_vel() = GOLF(static_cast<uint16_t>(vels + 1))[0];

	uint8_t modifier = golf_.shot_terrain_modifier();
	uint8_t y_vel = golf_.shot_y_vel().lo();
	if (modifier == SHOT_MODIFIER_ROUGH)
		golf_.shot_y_vel().lo() = static_cast<uint8_t>(static_cast<uint8_t>(y_vel * 3 + 3) >> 2);
	else if (modifier == SHOT_MODIFIER_BUNKER)
		golf_.shot_y_vel().lo() = static_cast<uint8_t>(static_cast<uint8_t>(y_vel + 1) >> 1);
}

void GolfHole::state_bounce()
{
	update_paragoom_x();
	update_paragoom_y();
	align_x_scroll();
	update_display_mode();
}

// After landing somewhere other than the fairway: the hole, the rough, a
// bunker, water, out of bounds.
void GolfHole::state_special_terrain()
{
	GolfObject text = overlay_text();
	text.y() = 0x50;
	text.x() = 0x58;
	object(4).state() = 0x58; // (sic: the x coordinate)
	golf_.next_hole_state() = GOLFHOLESTATE_BETWEEN_SHOTS;

	bool rise = false; // .asm_1c9743: back up from under the ground
	uint8_t terrain = golf_.terrain() & GOLF_TERRAIN_MASK;
	switch (terrain) {
	case GOLF_TERRAIN_HOLE: {
		uint8_t counter = golf_.counter();
		if (counter < 0x30) {
			golf_.counter() = static_cast<uint8_t>(counter + 1);
			if (counter >= 0x18)
				return; // a delay
			// rolling into the hole
			Little16 &x = golf_.para_goom_x_pos();
			uint8_t offset = GOLF(static_cast<uint16_t>(HOLE_X_OFFSETS + counter))[0];
			x = static_cast<uint16_t>(GOLF(static_cast<uint16_t>(HOLE_X_OFFSET_SIGNS + counter))[0] ? x - offset : x + offset);
			golf_.para_goom_y_pos().lo() =
				static_cast<uint8_t>(golf_.para_goom_y_pos().lo() + GOLF(static_cast<uint16_t>(HOLE_Y_OFFSETS + counter))[0]);
			return;
		}
		uint8_t stroke = golf_.stroke(), par = golf_.par();
		uint8_t next = GOLFHOLESTATE_CLEARED;
		if (stroke == par) {
			play_music2(gb_, MUSIC_GOLF_CLEAR);
			golf_.result() = GOLFRESULT_PAR;
		} else if (stroke < par) {
			play_music2(gb_, MUSIC_GOLF_CLEAR);
		} else {
			golf_.result() = GOLFRESULT_OVER_PAR;
			if (golf_.area() != 0x01)
				next = GOLFHOLESTATE_GAME_OVER;
		}
		golf_.next_hole_state() = next;
		break;
	}

	case GOLF_TERRAIN_ROUGH:
	case GOLF_TERRAIN_BUNKER: {
		bool rough = terrain == GOLF_TERRAIN_ROUGH;
		if (animate_overlay_text(rough ? frames::STATE_SPECIAL_TERRAIN_ROUGH : frames::STATE_SPECIAL_TERRAIN_NOT_ROUGH))
			break;
		if (text.frameset_offset() == (rough ? 0x0a : 0x06) && !text.duration())
			play_sfx(gb_, SFX_0F0);
		load_object_sprite(text);
		return;
	}

	case GOLF_TERRAIN_WATER:
	case GOLF_TERRAIN_OB: {
		bool water = terrain == GOLF_TERRAIN_WATER;
		uint8_t state = golf_.para_goom_state();
		if (state == GOLF_PARAGOOM_4) {
			rise = true;
			break;
		}
		if (state == GOLF_PARAGOOM_6) {
			uint8_t y = golf_.para_goom_y_pos().lo();
			if (y < (water ? 0xc0 : 0xa0)) {
				golf_.para_goom_y_pos().lo() = static_cast<uint8_t>(y + 4); // sinking
				return;
			}
			if (water) {
				golf_.para_goom_state() = GOLF_PARAGOOM_2;
				golf_.stroke_terrain() = GOLF_TERRAIN_PLAIN;
				return;
			}
			golf_.para_goom_state() = GOLF_PARAGOOM_3;
		} else if (water) {
			return;
		}
		if (!animate_special_text())
			return;
		golf_.para_goom_state() = GOLF_PARAGOOM_4;
		align_x_scroll();
		update_display_mode();
		update_hole_direction();
		return;
	}

	default:
		if (golf_.para_goom_state() == GOLF_PARAGOOM_4) {
			rise = true;
			break;
		}
		if (!animate_special_text())
			return;
		// back where it was shot from
		golf_.para_goom_y_pos().lo() = 0;
		golf_.para_goom_y_pos().hi() = 0;
		golf_.para_goom_x_pos() = golf_.last_para_goom_x_pos();
		align_x_scroll();
		update_display_mode();
		update_hole_direction();
		golf_.para_goom_frameset_offset() = 0;
		golf_.para_goom_state() = GOLF_PARAGOOM_4;
		set_respawn_y_if_enough_strokes();
		return;
	}

	if (rise) {
		if (!golf_.para_goom_y_pos())
			play_sfx(gb_, SFX_0EE);
		uint16_t last = golf_.last_para_goom_y_pos();
		Little16 &y = golf_.para_goom_y_pos();
		y = static_cast<uint16_t>(y + 2);
		if (compare16(last, y) == 2)
			return;
		golf_.terrain() = golf_.stroke_terrain();
	}
	walk_to_paragoom();
}

// .asm_1c976f: Wario walks over to the Para-Goom
void GolfHole::walk_to_paragoom()
{
	if (golf_.para_goom_state() != GOLF_PARAGOOM_5)
		golf_.para_goom_state() = GOLF_PARAGOOM_0;
	golf_.counter() = 0;
	golf_.para_goom_duration() = 0;
	wario().duration() = 0;
	golf_.para_goom_frameset_offset() = 0;
	wario().frameset_offset() = 0;
	overlay_text().frameset_offset() = 0;
	overlay_text().state() = 0;
	update_hole_direction();
	golf_.hole_state() = GOLFHOLESTATE_WALK;
}

// Wario walks to the Para-Goom (down from the tee box first), then the next
// state is golf_next_hole_state's.
void GolfHole::state_walk()
{
	uint8_t counter = golf_.counter();
	GolfObject golfer = wario();
	if (counter < 0x19) {
		if (counter < 0x18) {
			golf_.counter() = static_cast<uint8_t>(counter + 1);
			if (counter)
				return;
			golf_.vblank_mode() = 0x03;
			golf_.view_jumped() = 0x03;
			print_stroke_number();
			return;
		}
		if (golf_.terrain_landed_on() && golf_.wario_y_pos() < 0x60) {
			uint8_t ground = static_cast<uint8_t>(golf_.para_goom_y_pos() >> 2);
			if (golf_.wario_y_pos() < ground) {
				// down from the tee box
				uint8_t y = static_cast<uint8_t>(golf_.wario_y_pos() + 2);
				golf_.wario_y_pos() = y;
				if (y >= 0x60)
					golf_.vblank_mode() = 0x01;
				return;
			}
		}
		if (compare16(golf_.wario_x_pos(), golf_.wario_target_x_pos()) == 1) {
			golf_.counter() = 0;
			golf_.hole_state() = GOLFHOLESTATE_BETWEEN_SHOTS;
			return;
		}
		golf_.counter() = static_cast<uint8_t>(counter + 1);
		golfer.duration() = 0;
		golfer.frameset_offset() = 0;
		golf_.wario_state() = GOLF_WARIO_WALKING;
		golf_.vblank_mode() = 0x02;
		return;
	}

	// walking
	Little16 &x = golf_.wario_x_pos();
	uint16_t target = golf_.wario_target_x_pos();
	bool reached;
	uint16_t next;
	if (!golf_.wario_dir()) {
		next = static_cast<uint16_t>(x + 4);
		reached = compare16(next, target) != 0;
	} else {
		next = static_cast<uint16_t>(x - 4);
		reached = compare16(next, target) != 2;
	}
	if (!reached) {
		x = next;
		return;
	}
	x = target;
	golf_.wario_dir() = golf_.hole_direction();
	golf_.counter() = 0;
	golfer.duration() = 0;
	golfer.frameset_offset() = 0;

	uint8_t next_state = golf_.next_hole_state();
	uint8_t wario_state;
	if (next_state == GOLFHOLESTATE_CLEARED) {
		if (golf_.result() < GOLFRESULT_OVER_PAR) {
			wario_state = GOLF_WARIO_CLEARED;
		} else {
			play_music2(gb_, MUSIC_GOLF_GAME_OVER);
			wario_state = GOLF_WARIO_LOST;
		}
	} else {
		wario_state = next_state == GOLFHOLESTATE_GAME_OVER ? GOLF_WARIO_LOST : GOLF_WARIO_IDLING;
	}
	golf_.wario_state() = wario_state;
	golf_.vblank_mode() = 0x02;
	golf_.hole_state() = golf_.next_hole_state();
}

// A pause before the next shot, or game over with too many strokes.
void GolfHole::state_between_shots()
{
	uint8_t counter = static_cast<uint8_t>(golf_.counter() + 1);
	golf_.counter() = counter;
	if (counter == 0x08) {
		if (golf_.stroke() < golf_.max_strokes())
			return;
		play_music2(gb_, MUSIC_GOLF_GAME_OVER);
		golf_.counter() = 0;
		wario().duration() = 0;
		wario().frameset_offset() = 0;
		overlay_text().duration() = 0;
		overlay_text().frameset_offset() = 0;
		object(4).state() = 0x01;
		golf_.wario_state() = GOLF_WARIO_LOST;
		golf_.vblank_mode() = 0x02;
		golf_.hole_state() = GOLFHOLESTATE_GAME_OVER;
		return;
	}
	if (counter < 0x20)
		return;
	golf_.shot_power_gauge_cursor() = BASE_SHOT_POWER;
	golf_.counter() = 0;
	golf_.shot_frames() = 0;
	golf_.is_power_gauge_falling() = 0;
	object(4).state() = 0;
	object(5).state() = 0;
	golf_.hole_state() = GOLFHOLESTATE_WAIT_INPUT;
}

// The hole is done: a single hole ends here, a course moves on to its next
// hole (or the result).
void GolfHole::state_cleared()
{
	GolfObject text = overlay_text();
	if (golf_.area() != 0x01) {
		update_object(text, 0x50, 0x58, frames::STATE_CLEARED);
		uint8_t counter = golf_.counter();
		if (counter < 0x50) {
			golf_.counter() = static_cast<uint8_t>(counter + 1);
			return;
		}
		if (!(input_.pressed() & PAD_A))
			return;
		stop_music2(gb_);
		golf_.area() = 0;
		golf_.menu_option() = 0;
		if (progress_.is_minigame_cleared()) {
			game_.sub_state() = 0x08;
			return;
		}
		progress_.is_minigame_cleared() = TRUE;
		game_.sub_state() = SST_GOLF_CLEAR;
		return;
	}

	// on a course
	show_result_overlay_text();
	show_score();
	uint8_t wait = golf_.wario_state() == 0x06 ? 0x50 : 0x70;
	uint8_t counter = golf_.counter();
	if (counter < wait) {
		golf_.counter() = static_cast<uint8_t>(counter + 1);
		return;
	}
	if (!(input_.pressed() & PAD_A))
		return;
	golf_.course_score() = static_cast<uint8_t>(golf_.course_score() + golf_.stroke());
	uint8_t hole = golf_.course_hole();
	if (hole != NUM_GOLF_COURSE_HOLES) {
		golf_.course_hole() = static_cast<uint8_t>(hole + 1);
		++golf_.predetermined_hole();
		game_.sub_state() = 0x04;
		return;
	}
	// the course is finished
	golf_.counter() = 0;
	wario().duration() = 0;
	wario().frameset_offset() = 0;
	text.duration() = 0;
	text.frameset_offset() = 0;
	paragoom_ghost().duration() = 0;
	paragoom_ghost().frameset_offset() = 0;
	uint8_t score = golf_.course_score();
	golf_.result() = score < GOLF_BASE_SCORE + 1 ? GOLFRESULT_COURSE_UNDER_PAR : GOLFRESULT_COURSE_OVER_PAR;
	if (score < golf_.best_scores(golf_.course())) {
		play_sfx(gb_, SFX_0FA);
		golf_.wario_state() = GOLF_WARIO_CLEARED;
	} else {
		golf_.wario_state() = GOLF_WARIO_LOST;
	}
	golf_.hole_state() = GOLFHOLESTATE_RESULT;
}

void GolfHole::state_game_over()
{
	update_object(overlay_text(), 0x50, 0x58, frames::STATE_GAME_OVER);
	uint8_t counter = golf_.counter();
	if (counter < 0x50) {
		golf_.counter() = static_cast<uint8_t>(counter + 1);
		return;
	}
	if (!(input_.pressed() & PAD_A))
		return;
	if (golf_.area() == 0x02)
		golf_.menu_option() = 0x01;
	game_.sub_state() = 0;
}

// A quits, B goes back.
void GolfHole::state_pause()
{
	GolfObject menu = object(3);
	update_object(menu, 0x9c, 0x58, frames::STATE_PAUSE);
	uint8_t pressed = input_.pressed();
	if (pressed & PAD_A) {
		if (golf_.area() != 0x01)
			golf_.menu_option() = 0x01;
		play_sfx(gb_, SFX_SELECTION);
		game_.sub_state() = 0;
	} else if (pressed & PAD_B) {
		play_sfx(gb_, SFX_0E7);
		menu.duration() = 0;
		menu.frameset_offset() = 0;
		golf_.hole_state() = GOLFHOLESTATE_WAIT_INPUT;
	}
}

// The course's total score, and a new best score.
void GolfHole::state_result()
{
	show_result_overlay_text();

	// the score's sign and digits in the overlay text's sprites
	--sprites_state_.virtual_oam_sprite00_y_coord();
	uint8_t score = golf_.course_score();
	uint8_t value;
	if (score > GOLF_BASE_SCORE) {
		value = static_cast<uint8_t>(score - GOLF_BASE_SCORE);
	} else {
		if (score == GOLF_BASE_SCORE) {
			--sprites_state_.virtual_oam_sprite00_y_coord();
			sprites_state_.virtual_oam_sprite00_frame() = 0xfe;
		}
		value = static_cast<uint8_t>(GOLF_BASE_SCORE - score);
	}
	uint8_t tens = static_cast<uint8_t>(value / 10), ones = static_cast<uint8_t>(value % 10);
	if (tens)
		sprites_state_.virtual_oam_sprite01_frame() = static_cast<uint8_t>(tens * 2 + 0x80);
	sprites_state_.virtual_oam_sprite02_frame() = static_cast<uint8_t>(ones * 2 + 0x80);

	update_object(paragoom_ghost(), 0x3c, 0x50, frames::STATE_RESULT); // "TOTAL"

	uint8_t counter = golf_.counter();
	if (counter < 0x20) {
		golf_.counter() = static_cast<uint8_t>(counter + 1);
		return;
	}
	if (!(input_.pressed() & PAD_A))
		return;
	uint8_t &best = golf_.best_scores(golf_.course());
	if (score < best)
		best = score;
	game_.sub_state() = 0;
}

// ---------------------------------------------------------------------------
// The Para-Goom

// Moves it along by the shot's x velocity (which drops every 8 frames), and
// finds the terrain under it: 32 pixels a block.
void GolfHole::update_paragoom_x()
{
	uint8_t frames = static_cast<uint8_t>(golf_.shot_frames() + 1);
	golf_.shot_frames() = frames;
	if (!(frames & 0x07))
		--golf_.shot_x_vel();

	Little16 &x = golf_.para_goom_x_pos();
	bool out_of_bounds = false;
	if (!golf_.shot_direction()) {
		x = static_cast<uint16_t>(x + golf_.shot_x_vel());
	} else {
		x = static_cast<uint16_t>(x - golf_.shot_x_vel());
		if ((x >> 8) == 0xff) {
			// off the left edge
			golf_.para_goom_x_pos().hi() = 0x00;
			golf_.terrain() = GOLF_TERRAIN_END;
			out_of_bounds = true;
		}
	}
	if (!out_of_bounds) {
		uint16_t block = static_cast<uint16_t>(x >> 5);
		golf_.block() = block;
		if (block >= 0x100) // far past the hole's end
			impossible(gb_);
		uint8_t terrain = golf_.terrain_blocks(block & 0xff);
		golf_.terrain() = terrain;
		uint8_t kind = terrain & GOLF_TERRAIN_MASK;
		if (kind == GOLF_TERRAIN_TEE_BOX) {
			if (!golf_.terrain_landed_on()) {
				golf_.ground_level_y_pos() = static_cast<uint8_t>(PARAGOOM_TEE_BOX_LEVEL);
				return;
			}
			if (terrain & GOLF_TERRAIN_FLAGS_MASK)
				golf_.terrain() = GOLF_TERRAIN_TEE_OB;
			golf_.ground_level_y_pos() = GROUND_LO;
			return;
		}
		if (kind != GOLF_TERRAIN_END) {
			golf_.ground_level_y_pos() = GROUND_LO;
			return;
		}
	}

	// out of bounds
	golf_.para_goom_duration() = 0;
	wario().duration() = 0;
	golf_.para_goom_frameset_offset() = 0;
	wario().frameset_offset() = 0;
	golf_.para_goom_state() = GOLF_PARAGOOM_8;
	golf_.wario_state() = GOLF_WARIO_IDLING;
	golf_.vblank_mode() = 0x02;
	golf_.hole_state() = GOLFHOLESTATE_SPECIAL_TERRAIN;
	++golf_.stroke();
}

// Gravity, and the landing: a bounce on the fairway or tee box, else the
// terrain's effect (penalty strokes for water and out of bounds).
void GolfHole::update_paragoom_y()
{
	Little16 &y_vel = golf_.shot_y_vel();
	y_vel = static_cast<uint16_t>(y_vel - 1);
	Little16 &y = golf_.para_goom_y_pos();
	y = static_cast<uint16_t>(y - y_vel); // the y velocity points up
	if ((y >> 8) != GROUND_HI)
		return;
	uint8_t ground = golf_.ground_level_y_pos();
	if (ground >= static_cast<uint8_t>(y))
		return;

	// landed: on the ground
	y = static_cast<uint16_t>(GROUND_HI << 8 | ground);
	uint8_t terrain = golf_.terrain();
	uint8_t kind = terrain & GOLF_TERRAIN_MASK;
	if (kind && kind < GOLF_TERRAIN_OB)
		golf_.terrain_landed_on() = kind;
	golf_.shot_frames() = 0;
	if (kind < SPECIAL_GOLF_TERRAIN) {
		// the tee box or the fairway
		play_sfx(gb_, SFX_BUMP);
		uint8_t next = golf_.next_hole_state();
		golf_.hole_state() = next;
		if (next == GOLFHOLESTATE_BOUNCE)
			return;
		golf_.next_hole_state() = GOLFHOLESTATE_BETWEEN_SHOTS;
		update_hole_direction();
		become_idle();
		return;
	}

	golf_.hole_state() = GOLFHOLESTATE_SPECIAL_TERRAIN;
	become_idle();
	bool penalty = false;
	switch (kind) {
	case GOLF_TERRAIN_HOLE:
		play_sfx(gb_, SFX_0EF);
		break;
	case GOLF_TERRAIN_WATER:
		play_sfx(gb_, SFX_SPLASH);
		penalty = true;
		break;
	case GOLF_TERRAIN_OB:
		play_sfx(gb_, SFX_073);
		golf_.terrain_landed_on() = golf_.terrain_before_shot();
		penalty = true;
		break;
	case GOLF_TERRAIN_TEE_OB:
		++golf_.stroke();
		return;
	case GOLF_TERRAIN_BUNKER:
		play_sfx(gb_, SFX_065);
		golf_.para_goom_state() = GOLF_PARAGOOM_5;
		return;
	default: // rough
		play_sfx(gb_, SFX_0A1);
		return;
	}
	if (penalty) {
		golf_.para_goom_state() = GOLF_PARAGOOM_6;
		++golf_.stroke();
	}

	// at the edge of a block: snaps to it
	uint8_t block_lo;
	if (terrain & (1 << GOLF_TERRAIN_EDGE_RIGHT_F))
		block_lo = golf_.block().lo();
	else if (terrain & (1 << GOLF_TERRAIN_EDGE_LEFT_F))
		block_lo = static_cast<uint8_t>(golf_.block().lo() + 1);
	else
		return;
	uint16_t block = static_cast<uint16_t>(golf_.block().hi() << 8 | block_lo);
	golf_.para_goom_x_pos() = static_cast<uint16_t>(block << 5);
}

void GolfHole::become_idle()
{
	golf_.para_goom_duration() = 0;
	wario().duration() = 0;
	golf_.para_goom_frameset_offset() = 0;
	wario().frameset_offset() = 0;
	golf_.para_goom_state() = GOLF_PARAGOOM_0;
	golf_.wario_state() = GOLF_WARIO_IDLING;
	golf_.vblank_mode() = 0x02;
}

// After a splash or out of bounds, the Para-Goom comes back: at the water's
// respawn block, or where it was shot from.
bool GolfHole::respawn_paragoom()
{
	uint8_t state = golf_.para_goom_state();
	if (state == GOLF_PARAGOOM_2) {
		golf_.last_para_goom_y_pos() = PARAGOOM_GROUND_LEVEL;
		golf_.para_goom_y_pos() = 0;
		uint8_t block = golf_.terrain() & GOLF_TERRAIN_2ND_WATER ? golf_.water_spawn2() : golf_.water_spawn1();
		golf_.para_goom_x_pos() = static_cast<uint16_t>(block * 32);
		align_x_scroll();
		update_display_mode();
		golf_.para_goom_frameset_offset() = 0;
		golf_.para_goom_state() = GOLF_PARAGOOM_4;
		set_respawn_y_if_enough_strokes();
		return true;
	}
	if (state != GOLF_PARAGOOM_3)
		return false;
	golf_.para_goom_y_pos() = 0;
	golf_.para_goom_x_pos() = golf_.last_para_goom_x_pos();
	golf_.para_goom_state() = GOLF_PARAGOOM_8;
	set_respawn_y_if_enough_strokes();
	return true;
}

// With no strokes left, the Para-Goom stays on the ground.
void GolfHole::set_respawn_y_if_enough_strokes()
{
	if (golf_.stroke() < golf_.max_strokes())
		return;
	golf_.para_goom_y_pos() = PARAGOOM_GROUND_LEVEL;
	golf_.para_goom_stopped() = TRUE;
}

// Which way the hole is from the Para-Goom, and where Wario stands to hit
// it (64 to its other side).
void GolfHole::update_hole_direction()
{
	uint16_t x = golf_.para_goom_x_pos();
	bool past_hole = compare16(x, golf_.hole_hole_x_pos()) >= 2;
	golf_.hole_direction() = past_hole ? 1 : 0;
	golf_.wario_target_x_pos() = static_cast<uint16_t>(past_hole ? x + 0x40 : x - 0x40);
}

// ---------------------------------------------------------------------------
// The screen

// The view follows the Para-Goom: 80 pixels from the left, within the hole.
void GolfHole::align_x_scroll()
{
	int x = golf_.para_goom_x_pos() >> 2;
	int scroll = x - 0x50;
	if (scroll < 0)
		scroll = 0;
	if (scroll > 0x160)
		scroll = 0x160;
	golf_.x_scroll() = static_cast<uint16_t>(scroll);
}

// The hole is 2 BG maps wide: the first, both (split with the window), or
// the second.
void GolfHole::update_display_mode()
{
	uint16_t scroll = golf_.x_scroll();
	uint8_t lo = static_cast<uint8_t>(scroll);
	screen_.scx() = lo;
	if (scroll >> 8) {
		golf_.display_mode() = GOLF_DISPLAY_BGMAP1;
	} else if (lo < static_cast<uint8_t>(MAX_GOLF_X_SCROLL)) {
		golf_.display_mode() = GOLF_DISPLAY_BGMAP0;
	} else {
		golf_.wx() = static_cast<uint8_t>(167 - lo + 89 + WX_OFS);
		golf_.display_mode() = GOLF_DISPLAY_SPLIT;
	}
}

// Func_1c8f56: whether x (a quarter of a position) is on screen.
bool GolfHole::in_view(uint16_t x)
{
	uint16_t relative = static_cast<uint16_t>(x - golf_.x_scroll());
	uint8_t hi = static_cast<uint8_t>(relative >> 8), lo = static_cast<uint8_t>(relative);
	if (hi == 0)
		return lo < 0xb0;
	return hi == 0xff && lo >= 0xe0;
}

// The power gauge, the shot's markers and the menu bar
void GolfHole::update_ui()
{
	update_object(object(1), 0x30, 0x0c, frames::UI);
	update_object(object(2), 0x30, 0x08, frames::UI_2);
	if (golf_.hole_state() == GOLFHOLESTATE_PAUSE)
		return;
	update_object(object(3), SCREEN_HEIGHT_PX, 0x58, frames::UI_3);
	if (object(4).state())
		return;
	update_object(object(4), SCREEN_HEIGHT_PX, static_cast<uint8_t>(golf_.shot_power_gauge_cursor() + 0x32),
		frames::UI_4);
	if (!object(5).state())
		return;
	update_object(object(5), SCREEN_HEIGHT_PX, static_cast<uint8_t>(golf_.selected_shot_power_gauge() + 0x32),
		frames::UI_5);
}

void GolfHole::update_paragoom()
{
	if (golf_.para_goom_stopped())
		return;
	if (golf_.para_goom_state() >= GOLF_PARAGOOM_8)
		return;
	uint16_t x = static_cast<uint16_t>(golf_.para_goom_x_pos() >> 2);
	if (!in_view(x))
		return;
	GolfObject paragoom = paragoom_sprite();
	paragoom.x() = static_cast<uint8_t>(static_cast<uint8_t>(x) + OAM_X_OFS - screen_.scx());
	uint8_t state = golf_.para_goom_state();
	if (state >= GOLF_PARAGOOM_8)
		return;
	uint8_t y_offset = state == GOLF_PARAGOOM_5 ? 0x13 : 0x12;
	paragoom.y() = static_cast<uint8_t>(static_cast<uint8_t>(golf_.para_goom_y_pos() >> 2) + y_offset);

	uint16_t frameset = GOLF(static_cast<uint16_t>(PARAGOOM_FRAMESETS + static_cast<uint8_t>(state << 1))).word();
	if (routines_.update_golf_object_animation(frameset, paragoom.animation()) && respawn_paragoom())
		return;
	if (golf_.para_goom_state() == 0x02 && !paragoom.duration()) {
		uint8_t offset = paragoom.frameset_offset();
		if (offset == 0x1e)
			play_sfx(gb_, SFX_0E5);
		else if (offset == 0x14)
			play_sfx(gb_, SFX_00F);
	}
	load_object_sprite(paragoom);
}

void GolfHole::update_wario()
{
	uint16_t x = static_cast<uint16_t>(golf_.wario_x_pos() >> 2);
	if (!in_view(x)) {
		if (!golf_.view_jumped())
			return;
		// off screen after the view jumped: just outside it, on his side
		golf_.view_jumped() = 0;
		uint16_t scroll = static_cast<uint16_t>(golf_.x_scroll() << 2);
		golf_.wario_x_pos() = static_cast<uint16_t>(golf_.wario_dir() ? scroll + 680 : scroll - 40);
		return;
	}
	golf_.view_jumped() = 0;
	golf_.wario_x_coord() = static_cast<uint8_t>(static_cast<uint8_t>(x) + OAM_X_OFS - screen_.scx());
	golf_.wario_y_coord() = static_cast<uint8_t>(golf_.wario_y_pos() + 0x11);
	routines_.update_golf_wario_animation();
	if (golf_.wario_state() == GOLF_WARIO_WALKING && wario().frameset_offset() == 0x2 && !wario().duration())
		play_sfx(gb_, SFX_WALK);
}

void GolfHole::show_result_overlay_text()
{
	GolfObject text = overlay_text();
	text.y() = 0x50;
	text.x() = 0x58;
	uint16_t frameset = GOLF(static_cast<uint16_t>(RESULT_FRAMESETS + static_cast<uint8_t>(golf_.result() * 2))).word();
	routines_.update_golf_object_animation(frameset, text.animation());
	load_object_sprite(text);
}

// The strokes over or under par, in the overlay text's sprites
void GolfHole::show_score()
{
	uint8_t result = golf_.result();
	if (result == GOLFRESULT_PAR)
		return;
	uint8_t value;
	if (result == GOLFRESULT_OVER_PAR) {
		value = static_cast<uint8_t>(golf_.stroke() - golf_.par());
		if (value >= 10) {
			sprites_state_.virtual_oam_sprite01_frame() = 0x82;
			value = static_cast<uint8_t>(value - 10);
		}
	} else {
		value = static_cast<uint8_t>(golf_.par() - golf_.stroke());
	}
	sprites_state_.virtual_oam_sprite02_frame() = static_cast<uint8_t>(value * 2 + 0x80);
}

bool GolfHole::animate_overlay_text(uint16_t frameset)
{
	return routines_.update_golf_object_animation(frameset, overlay_text().animation());
}

// The Frameset_1cb016 text, with its sound; true when it has finished.
bool GolfHole::animate_special_text()
{
	GolfObject text = overlay_text();
	if (animate_overlay_text(frames::ANIMATE_SPECIAL_TEXT))
		return true;
	if (text.frameset_offset() == 0x2 && text.duration() == 1)
		play_sfx(gb_, SFX_0E5);
	load_object_sprite(text);
	return false;
}

void GolfHole::load_wario_state_gfx()
{
	uint8_t state = golf_.wario_state();
	golf_.wario_tiles_bank() = GOLF(static_cast<uint16_t>(WARIO_GFX_BANKS + state))[0];
	uint16_t pointer = static_cast<uint16_t>(WARIO_GFX_POINTERS + static_cast<uint8_t>(state << 1));
	// stored high byte first
	golf_.wario_tiles_ptr().lo() = GOLF(pointer)[0];
	golf_.wario_tiles_ptr().hi() = GOLF(static_cast<uint16_t>(pointer + 1))[0];
}

// ---------------------------------------------------------------------------
// The V-Blank functions

// for the V-Blank functions that DMA an attribute map
void GolfHole::set_attrmap_dma()
{
	golf_.attributes_dest() = v1BGMap0 + 6 * TILEMAP_WIDTH - 0x8000;
	golf_.attributes_dma_length() = 0x0d; // 7 dma_rows
}

// Func_1c9cf9
void GolfHole::set_hole_vblank()
{
	uint8_t mode = golf_.display_mode();
	if (mode == GOLF_DISPLAY_SPLIT)
		golf_.lcd_config() = LCDC_BG_ON | LCDC_OBJ_ON | LCDC_OBJ_16 | LCDC_WIN_ON | LCDC_WIN_9C00 | LCDC_ON;
	else if (mode == GOLF_DISPLAY_BGMAP1)
		golf_.lcd_config() = LCDC_BG_ON | LCDC_OBJ_ON | LCDC_OBJ_16 | LCDC_BG_9C00 | LCDC_ON;
	else
		golf_.lcd_config() = LCDC_DEFAULT;

	switch (golf_.vblank_mode()) {
	case 0: {
		// the waving pin flag, 4 frames of 8
		uint8_t counter = golf_.pin_flag_counter();
		uint8_t frame = counter >= 0x18 ? 0x0c : counter >= 0x10 ? 0x08 : counter >= 0x08 ? 0x04 : 0x00;
		home::copy(gb_, rom::GOLF_PIN_FLAG_GFX.at(gb_) + frame * 16, &golf_.pin_flag_tiles(), 4 * 16);
		golf_.pin_flag_counter() = static_cast<uint8_t>((golf_.pin_flag_counter() + 1) & 0x1f);
		VBLANK_HOLE.install(gb_);
		break;
	}
	case 1: VBLANK_LOBBY.install(gb_); break;
	case 2: VBLANK_HOLE_WARIO.install(gb_); break;
	case 3: VBLANK_HOLE_WINDOW.install(gb_); break;
	default: impossible(gb_); break;
	}
}

// Func_1c9fae
void GolfHole::set_building_vblank()
{
	set_coin_sprites();
	switch (golf_.vblank_mode()) {
	case 0: VBLANK_BUILDING.install(gb_); break;
	case 1:
		set_attrmap_dma();
		VBLANK_BUILDING_COURSE.install(gb_);
		break;
	case 2: VBLANK_BUILDING_PALS.install(gb_); break;
	case 3:
		set_attrmap_dma();
		VBLANK_BUILDING_FLAG.install(gb_);
		break;
	default: impossible(gb_); break;
	}
}

// GolfLobbyVBlank
void GolfHole::set_lobby_vblank()
{
	switch (golf_.vblank_mode()) {
	case 0: VBLANK_LOBBY_COINS.install(gb_); break;
	case 1: VBLANK_LOBBY_WARIO.install(gb_); break;
	default: impossible(gb_); break;
	}
}

// Func_1c9fbd: the coin count's digits (BCD) in the first 3 sprites
void GolfHole::set_coin_sprites()
{
	uint8_t hundreds = golf_.num_coins().hi(), tens_ones = golf_.num_coins().lo();
	sprites_state_.virtual_oam_sprite00_frame() = static_cast<uint8_t>(hundreds * 2 + 0xa0);
	sprites_state_.virtual_oam_sprite01_frame() = static_cast<uint8_t>((tens_ones >> 4) * 2 + 0xa0);
	sprites_state_.virtual_oam_sprite02_frame() = static_cast<uint8_t>((tens_ones & 0x0f) * 2 + 0xa0);
}

} // namespace wl3::golf
