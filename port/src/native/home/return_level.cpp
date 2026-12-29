// Leaving a menu or the golf game for the level or the map
// (src/home/return_level.asm).
#include "../routines.hpp"
#include "../pause/pause.hpp"
#include "../title/title.hpp"
#include "memory.hpp"
#include "return_level.hpp"
#include "sprites.hpp"

namespace wl3::home {

// ReturnToPendingLevelState: back to the level's pending sub-state
void return_to_pending_level_state(GB *gb)
{
	const state::Game game(gb);
	game.state() = ST_LEVEL;
	game.sub_state() = game.pending_sub_state();
}

// ReturnToMap: the overworld, by its "return to map" transition
void return_to_map(GB *gb)
{
	const state::Game game(gb);
	game.transition_param() = TRANSITION_RETURN_TO_MAP;
	title::Title(gb).start_overworld();
}

void return_to_map_from_level(GB *gb)
{
	state::Progress(gb).day_night() |= 0x80;
	return_to_map(gb);
}

// ReturnToLevelFromGolf: the level's animated tiles and VRAM back, Wario
// out of the door
void return_to_level_from_golf(GB *gb)
{
	const state::Animation animation(gb);
	const state::Room room(gb);
	disable_lcd(gb);
	animation.tiles_frame_duration() = animation.temp_animated_tiles_frame_duration();
	animation.tiles_gfx() = animation.temp_animated_tiles_group();
	animation.tiles_frame_count() = 0;
	animation.tiles_frame() = 0;
	animation.animated_tiles_enabled() = TRUE;
	load_backup_vram(gb);
	room.transition_param() = (room.transition_param() & ROOMTRANSITION_FLAGS_MASK) | ROOMTRANSITION_DOOR;
	pause::draw_level(gb);
	Display(gb).show(LCDC_DEFAULT);
	return_to_pending_level_state(gb);
}

} // namespace wl3::home
