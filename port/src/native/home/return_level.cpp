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
	Memory mem(gb);
	mem.state() = ST_LEVEL;
	mem.sub_state() = mem.pending_sub_state();
}

// ReturnToMap: the overworld, by its "return to map" transition
void return_to_map(GB *gb)
{
	Memory mem(gb);
	mem.transition_param() = TRANSITION_RETURN_TO_MAP;
	Routines(gb).in_bank(BANK_StartOverworldState, ADDR_StartOverworldState, [&] { title::Title(gb).start_overworld(); });
}

void return_to_map_from_level(GB *gb)
{
	Memory(gb).day_night() |= 0x80;
	return_to_map(gb);
}

// ReturnToLevelFromGolf: the level's animated tiles and VRAM back, Wario
// out of the door
void return_to_level_from_golf(GB *gb)
{
	Memory mem(gb);
	disable_lcd(gb);
	uint8_t wbk = mem[rWBK]; // push_wram $03
	mem[rWBK] = 0x03;
	mem.animated_tiles_frame_duration() = mem.temp_animated_tiles_frame_duration();
	mem.animated_tiles_gfx() = mem.temp_animated_tiles_group();
	mem[rWBK] = wbk;
	mem.animated_tiles_frame_count() = 0;
	mem.animated_tiles_frame() = 0;
	mem.room_animated_tiles_enabled() = TRUE;
	load_backup_vram(gb);
	mem.room_transition_param() = (mem.room_transition_param() & ROOMTRANSITION_FLAGS_MASK) | ROOMTRANSITION_DOOR;
	Routines(gb).in_bank(BANK_DrawLevelObjectsAfterLevelReturn, ADDR_DrawLevelObjectsAfterLevelReturn, [&] { pause::draw_level(gb); });
	mem[rLCDC] = LCDC_DEFAULT;
	return_to_pending_level_state(gb);
}

} // namespace wl3::home

using namespace wl3::home;

// State handlers: they return to the game loop, which reads no register
PORT_EX(ReturnToPendingLevelState, 0, ALL_REGISTERS) { return_to_pending_level_state(gb); }
PORT_EX(ReturnToMap, 0, ALL_REGISTERS) { return_to_map(gb); }
PORT_EX(ReturnToMapFromLevel, 0, ALL_REGISTERS) { return_to_map_from_level(gb); }
PORT_EX(ReturnToLevelFromGolf, 0, ALL_REGISTERS) { return_to_level_from_golf(gb); }
