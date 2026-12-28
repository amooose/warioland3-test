// The level drawn again after the pause menu or golf (pause_menu_2.asm).
#include "../home/sprites.hpp"
#include "../level/frame.hpp"
#include "../level/tile_queue.hpp"
#include "../routines.hpp"
#include "pause.hpp"

namespace wl3::pause {

void draw_level(GB *gb)
{
	Memory mem(gb);
	Routines routines(gb, BANK_DrawLevelObjectsAfterLevelReturn);
	// the objects are in WRAM bank 1
	auto draw_objects = [&](uint8_t bank, uint16_t addr, void (*draw)(GB *gb)) {
		uint8_t wram_bank = mem[rWBK];
		mem[rWBK] = 0x01;
		routines.in_bank(bank, addr, [&] { draw(gb); });
		mem[rWBK] = wram_bank;
	};
	routines.in_bank(BANK_VBlank_Level, ADDR_VBlank_Level, [&] { level::TileQueue(gb).install_vblank(); });
	routines.in_bank(BANK_SetTileQueueProcessingFunctions, ADDR_SetTileQueueProcessingFunctions, [&] { level::set_tile_queue_processing_functions(gb); });
	draw_objects(BANK_DrawObjects_NoPriority, ADDR_DrawObjects_NoPriority, level::draw_objects_no_priority);
	home::draw_wario(gb);
	draw_objects(BANK_DrawObjects_WithPriority, ADDR_DrawObjects_WithPriority, level::draw_objects_with_priority);
}

} // namespace wl3::pause

// ends on DrawObjects, which leaves b to l as it pleases; ExitPauseMenu and
// ReturnToLevelFromGolf read none after it (live.py)
PORT_EX(DrawLevelObjectsAfterLevelReturn, 0, ALL_REGISTERS) { wl3::pause::draw_level(gb); }
