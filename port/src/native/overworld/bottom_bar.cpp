// The map's bottom bar (bank20.asm): held B with the magnifying glass opens
// it on a level, showing which of its four treasures Wario has (they appear
// one by one, at random) and, with all of them, the 8 coin. In time attack
// it shows the level's best time instead. See overworld.hpp.
#include "bottom_bar.hpp"
#include "overworld.hpp"
#include "../data/overworld/bottom_bar.hpp"

namespace wl3::overworld {

namespace {

// the window's y, open and closed
constexpr uint8_t OPEN_WY = 0x78;
constexpr uint8_t CLOSED_WY = SCREEN_HEIGHT_PX;
constexpr uint8_t WINDOW_STEP = 6;

// wBottomBarFlags: the treasures shown (bits 0-3), the bar being open (4),
// all the treasures collected (6) and the 8 coin shown (7)
constexpr int FLAG_OPEN = 4;
constexpr int FLAG_ALL_TREASURES = 6;
constexpr int FLAG_8_COIN = 7;
constexpr uint8_t ALL_SHOWN = 0x0f;

// LoadSpriteInsideWindow's y, by row
constexpr uint8_t HIGH_ROW = 0x20;
constexpr uint8_t LOW_ROW = 0x24;
constexpr uint8_t NO_TREASURE = 0x09;

// the time attack best time's digits: tile and x
constexpr uint8_t DIGIT_TILES = 0x1e;

// The asm's .SetVisibleTreasures loop spins on the time until it picks a
// treasure not yet shown: about this many cycles a pass, as idle() passes.
constexpr int PICK_CYCLES = 80;

} // namespace

// ---------------------------------------------------------------------------
// HandleBottomBar

void BottomBar::handle()
{
	if (map_wario_.map_level() != map_path_.map_side_level_id()) {
		// Wario left the level: close the bar
		scene_objects_.unused_2d096() = 0;
		uint8_t action = map_bars_.bottom_bar_action();
		if (action == BOTBAR_CLOSED)
			return;
		if (action == BOTBAR_CLOSING) {
			close();
			return;
		}
		start_closing(false);
		map_bars_.magnifying_glass_counter() = 0;
		return;
	}
	switch (map_bars_.bottom_bar_action()) {
	case BOTBAR_CLOSING: close(); return;
	case BOTBAR_OPENING: open(); return;
	default: break;
	}
	if (!possible())
		return;
	switch (map_bars_.bottom_bar_action()) {
	case BOTBAR_OPENED: handle_opened(); return;
	case BOTBAR_CLOSED: handle_closed(); return;
	default: return;
	}
}

// HandleBottomBar.CheckBottomBarPossible: only on a level (not the temple or
// a junction), with Wario standing on the map
bool BottomBar::possible()
{
	if (!static_cast<uint8_t>(progress_.ow_level() << 1))
		return false;
	return map_.scene_step() == 0x05;
}

// Holding B for 10 frames, with the magnifying glass, opens the bar.
void BottomBar::handle_closed()
{
	if (!game_.has_magnifying_glass())
		return;
	uint8_t &counter = map_bars_.magnifying_glass_counter();
	if (!has_bit(input_.down(), B_PAD_B)) {
		counter = 0;
		return;
	}
	++counter;
	if (counter < 10)
		return;
	map_bars_.bottom_bar_action() = BOTBAR_OPENING;
	map_bars_.bottom_bar_state() = 0;
}

// Letting go of B closes it.
void BottomBar::handle_opened()
{
	if (has_bit(input_.down(), B_PAD_B))
		return;
	start_closing(true);
}

void BottomBar::start_closing(bool clear_open_flag)
{
	if (clear_open_flag)
		clear_bit(map_bars_.bottom_bar_flags(), FLAG_OPEN);
	map_bars_.bottom_bar_action() = BOTBAR_CLOSING;
	map_bars_.bottom_bar_state() = 0;
}

// HandleBottomBar.OpenBottomBar
void BottomBar::open()
{
	if (!has_bit(input_.down(), B_PAD_B)) {
		start_closing(true);
		return;
	}
	uint8_t &state = map_bars_.bottom_bar_state();
	switch (state) {
	case 0: // .InitBar
		set_bit(map_bars_.bottom_bar_flags(), FLAG_OPEN);
		vblank_.hdma() = 0;
		vblank_.queued_vdma() = 0;
		++state;
		return;
	case 1: { // .OpenWindow
		uint8_t &wy = screen_.wy();
		if (wy > OPEN_WY) {
			wy -= WINDOW_STEP;
			return;
		}
		wy = OPEN_WY;
		map_bars_.magnifying_glass_counter() = 0;
		++state;
		return;
	}
	case 2: // .SetVisibleTreasures
		show_next_treasure();
		return;
	case 3: { // .SetBottomBarAsOpen
		map_bars_.bottom_bar_action() = BOTBAR_OPENED;
		state = 0;
		uint8_t &flags = map_bars_.bottom_bar_flags();
		if (has_bit(flags, FLAG_ALL_TREASURES))
			set_bit(flags, FLAG_8_COIN);
		return;
	}
	default:
		impossible(gb_);
		return;
	}
}

// HandleBottomBar.SetVisibleTreasures: every 3 frames, one more of the
// level's treasures, picked at random among those not shown
void BottomBar::show_next_treasure()
{
	uint8_t &counter = map_bars_.magnifying_glass_counter();
	++counter;
	if (counter < 3)
		return;
	counter = 0;

	uint8_t &flags = map_bars_.bottom_bar_flags();
	uint8_t bit;
	for (;;) {
		// rl c, (DIV & $0f) + 1 times from a set carry: the bit goes round
		// c's 8 bits and the carry (9 positions; in the carry, c is 0)
		int n = (random_byte(gb_) & 0x0f) % 9;
		bit = n < 8 ? static_cast<uint8_t>(1 << n) : 0;
		if (!(bit & 0x0f))
			bit = static_cast<uint8_t>(bit << 4 | bit >> 4); // swap c
		if (!(bit & flags))
			break;
		idle(PICK_CYCLES);
	}
	flags |= bit;
	if ((flags & ALL_SHOWN) == ALL_SHOWN)
		++map_bars_.bottom_bar_state();
}

// HandleBottomBar.CloseBottomBar
void BottomBar::close()
{
	uint8_t &state = map_bars_.bottom_bar_state();
	switch (state) {
	case 0: { // .CloseWindow
		uint8_t &wy = screen_.wy();
		if (wy < CLOSED_WY) {
			wy += WINDOW_STEP;
			return;
		}
		wy = CLOSED_WY;
		++state;
		return;
	}
	case 1: { // .DeinitBar
		uint8_t &flags = map_bars_.bottom_bar_flags();
		flags &= 1 << FLAG_ALL_TREASURES;
		scene_objects_.compass_obj_state() = 0;
		scene_objects_.compass_obj_script_var() = 0;
		map_bars_.bottom_bar_action() = BOTBAR_CLOSED;
		state = 0;
		map_bars_.magnifying_glass_counter() = 0;
		return;
	}
	default:
		impossible(gb_);
		return;
	}
}

// ---------------------------------------------------------------------------
// DrawBottomBar

void BottomBar::draw()
{
	if (has_bit(progress_.game_mode_flags(), MODE_TIME_ATTACK_F)) {
		draw_best_time(); // Func_82997
		return;
	}
	// the four treasures, as the grey, red, green and blue ones, or as a
	// blank when not shown
	const uint8_t pals[4] = {collection_.level_grey_treasure_pal(), collection_.level_red_treasure_pal(),
		collection_.level_green_treasure_pal(), collection_.level_blue_treasure_pal()};
	for (int i = 0; i < 4; i++) {
		bool shown = has_bit(map_bars_.bottom_bar_flags(), i);
		uint8_t x = static_cast<uint8_t>(0x20 + i * 0x1c);
		if (shown)
			load_sprite(LOW_ROW, x, static_cast<uint8_t>(i), pals[i]);
		else
			load_sprite(LOW_ROW, x, NO_TREASURE, 0x00);
	}
	draw_button_prompt();
	draw_8_coin();
}

// Func_82997, Func_829a1: the best time's four digits, then the B prompt
// and the 8 coin as the treasures have them
void BottomBar::draw_best_time()
{
	uint8_t hi = progress_.time_attack_score_hi();
	uint8_t lo = progress_.time_attack_score_lo();
	load_sprite(HIGH_ROW, 0x50, static_cast<uint8_t>((hi >> 4) + DIGIT_TILES), 0x00);
	load_sprite(HIGH_ROW, 0x58, static_cast<uint8_t>((hi & 0x0f) + DIGIT_TILES), 0x00);
	load_sprite(HIGH_ROW, 0x68, static_cast<uint8_t>((lo >> 4) + DIGIT_TILES), 0x00);
	load_sprite(HIGH_ROW, 0x70, static_cast<uint8_t>((lo & 0x0f) + DIGIT_TILES), 0x00);
	draw_button_prompt();
	draw_8_coin();
}

// DrawBottomBarButtonPrompt: the B button, with the magnifying glass; held
// while the bar is open, and crossed out off the levels
void BottomBar::draw_button_prompt()
{
	if (!game_.has_magnifying_glass())
		return;
	uint8_t frame = 0x04;
	if (!static_cast<uint8_t>(progress_.ow_level() << 1))
		frame = 0x06;
	else if (has_bit(map_bars_.bottom_bar_flags(), FLAG_OPEN))
		frame = 0x05;
	sprites_state_.cur_sprite_frame() = frame;
	sprites_state_.cur_sprite_y_coord() = static_cast<uint8_t>(screen_.wy() + 0x10);
	sprites_state_.cur_sprite_x_coord() = static_cast<uint8_t>(screen_.wx() + 0x10);
	sprites_state_.cur_sprite_attributes() = 0x00;
	load_sprite_got_params(sprites::DRAW_BUTTON_PROMPT.bank, sprites::DRAW_BUTTON_PROMPT.addr);
}

// DrawBottomBar8Coin: the spinning 8 coin, once every treasure is shown.
void BottomBar::draw_8_coin()
{
	if (!has_bit(map_bars_.bottom_bar_flags(), FLAG_8_COIN))
		return;
	home::update_ow_animation(gb_, frames::DRAW_8_COIN.bank, scene_objects_.bar_coin(), frames::DRAW_8_COIN.addr);
	load_sprite(LOW_ROW, 0x90, scene_objects_.bar_coin().frame(), 0x00);
}

// LoadSpriteInsideWindow: a sprite at (x, y) in the window
void BottomBar::load_sprite(uint8_t y, uint8_t x, uint8_t frame, uint8_t attributes)
{
	sprites_state_.cur_sprite_y_coord() = static_cast<uint8_t>(screen_.wy() + y);
	sprites_state_.cur_sprite_x_coord() = static_cast<uint8_t>(screen_.wx() + x);
	sprites_state_.cur_sprite_frame() = frame;
	sprites_state_.cur_sprite_attributes() = attributes;
	load_sprite_got_params(sprites::LOAD_SPRITE.bank, sprites::LOAD_SPRITE.addr);
}

void BottomBar::load_sprite_got_params(uint8_t bank, uint16_t oam)
{
	home::load_ow_sprite_got_params(gb_, bank, oam);
}

void BottomBar::idle(int cycles)
{
	if (!gb_->no_tick)
		gb_tick(gb_, cycles);
}

} // namespace wl3::overworld
