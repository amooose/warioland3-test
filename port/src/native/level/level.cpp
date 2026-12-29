// The level's states (common.asm, state_table.asm, init.asm,
// key_delay.asm)
#include "level_part.hpp"
#include "start_room.hpp"
#include "update_level.hpp"
#include "../home/door_transition.hpp"
#include "../home/fades.hpp"
#include "../home/wario.hpp"
#include "../overworld/level_treasures.hpp"
#include "../title/title.hpp"
#include "../engine/states.hpp"
#include "../data/named.hpp"
#include "../../coop/coop.hpp"

namespace wl3::level {

namespace {

class LevelState : public LevelPart {
public:
	explicit LevelState(GB *gb) : LevelPart(gb, BANK_TickLevelTime) {}

	void run();
	void wait_with_key(); // the game stops for a moment as he takes a key

private:
	// wSubState (SST_LEVEL_MULTI_BLOCK is one more)
	enum : uint8_t { FADE_OUT, START, FADE_IN, PLAY, GO_THROUGH_DOOR, FADE_OUT_ROOM, START_ROOM, UNUSED = 8, NUM_STATES = 16 };
	enum : uint8_t { KEY_FRAMES = 100 };

	void start();
	void load_graphics();
	void start_hidden_figure_window();
};

void LevelState::run()
{
	const uint8_t state = game_.sub_state();
	switch (state) {
	case FADE_OUT:
	case FADE_OUT_ROOM:
		home::fade_bg_to_white(gb_, FADE_SPEED_SLOW);
		break;
	case START:
		start();
		break;
	case FADE_IN:
		home::darken_bg_to_pal(gb_, FADE_SPEED_SLOW);
		break;
	case PLAY:
		LevelFrame(gb_).update();
		break;
	case GO_THROUGH_DOOR:
		home::update_door_transition(gb_);
		break;
	case START_ROOM:
		RoomStart(gb_).from_transition();
		break;
	case SST_LEVEL_MULTI_BLOCK:
		LevelFrame(gb_).change_blocks();
		break;
	default:
		if (state < NUM_STATES)
			home::debug_reset(gb_);
		else
			impossible(gb_);
		break;
	}
}

void LevelState::start()
{
	routines_.disable_lcd();
	home::fill_bg_map0(gb_, 0x7f);
	routines_.clear_virtual_oam();
	home::clear_particles(gb_);
	zero(screen_.scy(), screen_.scx());
	display_.set_scroll(0, 0);
	if (!resuming())
		progress_.level() = coop::agree_on_level(gb_, progress_.level());
	load_graphics();
	RoomStart(gb_).from_level_start();
	home::update_level_music(gb_);
	animation_.animated_tiles_enabled() = TRUE;
	save_.restored_save_copies() = 0;

	// The level isn't saved part way any more
	in_sram(BANK_s0a000, [&] {
		for (int i = 0; i < 4; i++) {
			mem_[s0a000 + i] = 0;
			mem_[s0a800 + i] = 0;
		}
	});

	++game_.sub_state();
	if (progress_.level() == THE_TEMPLE)
		start_hidden_figure_window();
	else
		display_.show(LCDC_DEFAULT);
}

void LevelState::load_graphics()
{
	home::copy(gb_, rom::LEVELS_COMMON_GFX.at(gb_), v0Tiles1, rom::LEVELS_COMMON_GFX_END - rom::LEVELS_COMMON_GFX.addr);
	overworld::LevelTreasures(gb_).load_for_level();
}

void LevelState::start_hidden_figure_window()
{
	title::GameOver(gb_).load_hidden_figure_gfx();
	battle_.wy() = 0x88;
	display_.place_window(WX_OFS, 0x88);
	display_.show(LCDC_ON | LCDC_WIN_9C00 | LCDC_WIN_ON | LCDC_OBJ_16 | LCDC_OBJ_ON | LCDC_BG_ON);
}

void LevelState::wait_with_key()
{
	++game_.timer();
	if (game_.timer() < KEY_FRAMES)
		return;
	game_.timer() = 0;
	game_.state() = ST_LEVEL;
}

} // namespace

void run_level(GB *gb)
{
	LevelState(gb).run();
}

void run_collect_key(GB *gb)
{
	LevelState(gb).wait_with_key();
}

} // namespace wl3::level
