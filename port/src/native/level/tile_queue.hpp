// Drawing the level's blocks into the BG map.
//
// The BG map holds a little more than the screen. The rows and columns of
// blocks that scroll into view, and the blocks that change, are queued as
// tiles: their places in the BG map (wBGMapAddressQueue), their numbers
// (wBGMapTileVRAM0Queue) and their attributes (wBGMapTileVRAM1Queue). The
// next V-Blank copies them. A block is 2 tiles wide and high.
#pragma once

#include "level_part.hpp"
#include "../data/level/tile_queue.hpp"

namespace wl3::level {

class TileQueue : public LevelPart {
public:
	explicit TileQueue(GB *gb) : LevelPart(gb, code::TILE_QUEUE) {}

	void queue_scrolled_edges(); // and spawns the objects there
	// The next block that changed; false while a DMA is pending
	bool queue_changed_block();
	void draw_room(); // all of the BG map at once, with the screen off
	void install_vblank(); // the level's V-Blank function
	void build_vblank_code(); // for as many tiles as are queued

	void queue_column(); // of tiles, at wBlockPos
	// The two halves of the queue
	enum Layer { TILES, ATTRIBUTES };
	void queue_column_of(Layer layer, uint16_t block, bool right_half);
	void queue_row_of(Layer layer, uint16_t block, bool bottom_half);
	void queue_tall_column_of(Layer layer, uint16_t block, bool right_half);

private:
	// How many tiles are queued for an edge
	enum { COLUMN_TILES = 23, ROW_TILES = 25 };

	struct Blocks {
		uint8_t *queue; // where the layer's queued
		Big16 &next; // points at its next place
		const uint8_t *entries; // 4 bytes a block, a row of its tiles after the other
	};
	Blocks blocks(Layer layer) const;

	// Queues tiles of the block at a time, on from a block in the map
	class Run;

	uint16_t block_at_pos(); // wBlockPos's, its SRAM bank mapped
	uint16_t tile_aligned(uint16_t scroll) const { return static_cast<uint16_t>(scroll & 0xfff8); }
	uint16_t left_of_view() const;
	uint16_t top_of_view() const;
	template <class F>
	void queue_addresses(uint16_t bg, int count, F next);
	void queue_row();
	void add_tiles(int count) { vblank_.bg_map_tile_queue_size() += count; }
	void copy_queued_column(const uint8_t *queue);
	void copy_whole_block(Layer layer, uint8_t block);
	uint8_t *write_copies(uint8_t *at, uint8_t count);
	void write_jump(uint8_t *at, uint16_t to);
};

} // namespace wl3::level
