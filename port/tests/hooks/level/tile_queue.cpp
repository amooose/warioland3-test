// The tests' entry points into level/tile_queue.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/tile_queue.cpp"
#include "hook.hpp"

using wl3::level::TileQueue;

// The block in hl: the game's are in the map, in SRAM. The rows down from one
// in the ROM would go on into its switchable part, and in RAM into the queue
// itself.
static uint16_t block(GB *gb)
{
	if (gb->cpu.h < 0x40 || gb->cpu.h >= 0xc0)
		gb->test.unrealistic = true;
	return REG_HL(gb);
}

// No caller reads a register these leave, but for Func_bb85's b
PORT_EX(Func_8ed9, 0, ALL_REGISTERS) { TileQueue(gb).queue_scrolled_edges(); }
PORT_EX(Func_a0e2, 0, ALL_REGISTERS) { TileQueue(gb).queue_column(); }
PORT_EX(Func_a2aa, 0, ALL_REGISTERS) { TileQueue(gb).queue_column_of(TileQueue::TILES, block(gb), true); }
PORT_EX(Func_a79e, 0, ALL_REGISTERS) { TileQueue(gb).queue_column_of(TileQueue::ATTRIBUTES, block(gb), true); }
PORT_EX(Func_aca6, 0, ALL_REGISTERS) { TileQueue(gb).queue_column_of(TileQueue::TILES, block(gb), false); }
PORT_EX(Func_b182, 0, ALL_REGISTERS) { TileQueue(gb).queue_column_of(TileQueue::ATTRIBUTES, block(gb), false); }
PORT_EX(QueueBlockTilesAlongRow_OddColumn, 0, ALL_REGISTERS) { TileQueue(gb).queue_tall_column_of(TileQueue::TILES, block(gb), true); }
PORT_EX(QueueBlockAttributesAlongRow_OddColumn, 0, ALL_REGISTERS) { TileQueue(gb).queue_tall_column_of(TileQueue::ATTRIBUTES, block(gb), true); }
PORT_EX(QueueBlockTilesAlongRow_EvenColumn, 0, ALL_REGISTERS) { TileQueue(gb).queue_tall_column_of(TileQueue::TILES, block(gb), false); }
PORT_EX(QueueBlockAttributesAlongRow_EvenColumn, 0, ALL_REGISTERS) { TileQueue(gb).queue_tall_column_of(TileQueue::ATTRIBUTES, block(gb), false); }
PORT_EX(Func_bb85, 0, ALL_REGISTERS & ~R_B) { gb->cpu.b = wl3::level::queue_changed_block(gb, gb->cpu.b); }
PORT_EX(DrawRoom_FromStart, 0, ALL_REGISTERS) { TileQueue(gb).draw_room(); }
PORT_EX(VBlank_Level, 0, ALL_REGISTERS) { TileQueue(gb).install_vblank(); }
PORT_EX(SetTileQueueProcessingFunctions, 0, ALL_REGISTERS) { TileQueue(gb).build_vblank_code(); }
