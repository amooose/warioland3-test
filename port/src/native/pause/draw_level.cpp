// The level drawn again after the pause menu or golf (pause_menu_2.asm).
#include "../home/sprites.hpp"
#include "../level/frame.hpp"
#include "../level/tile_queue.hpp"
#include "../routines.hpp"
#include "pause.hpp"
#include "../data/named.hpp"

namespace wl3::pause {

void draw_level(GB *gb)
{
	Routines routines(gb, rom::DRAW_LEVEL_OBJECTS_AFTER_LEVEL_RETURN_BANK);
	// the objects are in WRAM bank 1
	auto draw_objects = [&](uint8_t bank, uint16_t addr, void (*draw)(GB *gb)) {
		draw(gb);
	};
	level::TileQueue(gb).install_vblank();
	level::set_tile_queue_processing_functions(gb);
	draw_objects(rom::DRAW_OBJECTS_NO_PRIORITY.bank, rom::DRAW_OBJECTS_NO_PRIORITY.addr, level::draw_objects_no_priority);
	home::draw_wario(gb);
	draw_objects(rom::DRAW_OBJECTS_WITH_PRIORITY.bank, rom::DRAW_OBJECTS_WITH_PRIORITY.addr, level::draw_objects_with_priority);
}

} // namespace wl3::pause
