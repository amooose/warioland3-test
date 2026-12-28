// The game's states (src/engine/main_state_table.asm).
#include "main_state_table.hpp"
#include "../home/system.hpp"
#include "states.hpp"

namespace wl3::engine {

void run_main_state(GB *gb)
{
	const uint8_t state = Memory(gb).state();
	switch (state & 0x7f) { // (the table's index is doubled in a byte)
	case ST_TITLE: title::run_title(gb); break;
	case ST_OVERWORLD: overworld::run_overworld(gb); break;
	case ST_LEVEL: level::run_level(gb); break;
	case ST_CLEAR: clear::run_clear_screen(gb); break;
	case ST_PAUSE_MENU: pause::run_pause_menu(gb); break;
	case ST_GOLF: golf::run_golf(gb); break;
	case ST_EPILOGUE: overworld::run_epilogue(gb); break;
	case ST_ACTION_HELP: action_help::run_action_help(gb); break;
	case ST_COLLECT_KEY: level::run_collect_key(gb); break;
	case ST_CREDITS: screens::run_credits(gb); break;
	case ST_GOLF_BUILDING: golf::run_golf_building(gb); break;
	case ST_GB_INCOMPATIBLE: screens::run_gb_incompatible(gb); break;
	case ST_GAME_OVER: title::run_game_over(gb); break;
	case ST_PERFECT: screens::run_perfect(gb); break;
	case ST_LANGUAGE_SELECTION: screens::run_language_selection(gb); break;
	default: home::reset(gb); break;
	}
}

} // namespace wl3::engine

// The game loop reads no register after it.
PORT_EX(MainStateTable, 0, ALL_REGISTERS) { wl3::engine::run_main_state(gb); }
PORT_EX(InvalidState, HOOK_MANUAL_RET, 0) { JUMP_TO(ADDR_Init); }
