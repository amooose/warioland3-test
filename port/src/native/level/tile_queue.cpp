// Drawing the level's blocks into the BG map (scroll.asm, the second half
// of block_queue.asm, row_block_queue.asm and vblank.asm, and DrawRoom of
// start_room.asm). See tile_queue.hpp.
#include "tile_queue.hpp"
#include "object_map.hpp"
#include "bg_map.hpp"
#include "../home/level_map.hpp"

namespace wl3::level {

namespace {

// Down a row, and right a column, within the BG map
uint16_t tile_below(uint16_t bg) { return static_cast<uint16_t>((bg + TILEMAP_WIDTH) & 0xfbff); }
uint16_t tile_right(uint16_t bg) { return static_cast<uint16_t>((bg & 0xffe0) | ((bg + 1) & 0x1f)); }

// A block's tiles in a layer. The asm works out block * 4 in a way that
// loses the object bit (bit 7).
uint16_t entry_offset(uint8_t block) { return static_cast<uint16_t>((block & 0x7f) * 4); }

} // namespace

const TileQueue::Blocks &TileQueue::blocks(Layer layer)
{
	static constexpr Blocks LAYERS[] = {
		{wBGMapTileVRAM0Queue, wcce7, wRoomBlockTiles, 0},
		{wBGMapTileVRAM1Queue, wc0b3, wRoomBlockAttributes, BANK_wRoomBlockAttributes},
	};
	return LAYERS[layer];
}

// ---- A run of blocks ----

class TileQueue::Run {
public:
	// Down a column of blocks or across a row, a half of each: near and far
	// are its two tiles there
	Run(TileQueue &queue, Layer layer, uint16_t block, bool down, bool second_half)
		: owner_(queue), mem_(queue.mem_), blocks_(blocks(layer)), block_(block), down_(down),
		  near_(second_half ? (down ? 1 : 2) : 0), far_(static_cast<uint8_t>(near_ + (down ? 2 : 1)))
	{
		next().hi() = static_cast<uint8_t>(blocks_.queue >> 8);
		next().lo() = static_cast<uint8_t>(blocks_.queue + mem_.bg_map_tile_queue_size());
	}

	void whole(int count)
	{
		while (count--) {
			put_both();
			next().lo() += 2;
			step();
		}
	}
	void second_half() { second_half_from(blocks_.entries); }
	void second_half_from(uint16_t entries)
	{
		put(0, tile(far_, entries));
		next().lo() += 1;
		step();
	}
	// The last one, which leaves the queue's pointer before it
	void last_whole() { put_both(); }
	void last_half() { put(0, tile(near_, blocks_.entries)); }

private:
	WordBE next() const { return mem_.word_be(blocks_.next); }
	uint16_t entry(uint16_t entries) const { return static_cast<uint16_t>(entries + entry_offset(mem_[block_])); }
	uint8_t tile_of(uint16_t entry, uint8_t n) const { return mem_[static_cast<uint16_t>((entry & 0xff00) | static_cast<uint8_t>(entry + n))]; }
	uint8_t tile(uint8_t n, uint16_t entries) const { return tile_of(entry(entries), n); }
	void put_both()
	{
		const uint16_t block = entry(blocks_.entries);
		put(0, tile_of(block, near_));
		put(1, tile_of(block, far_));
	}
	void put(uint8_t n, uint8_t value) const
	{
		mem_[static_cast<uint16_t>(next().hi() << 8 | static_cast<uint8_t>(next().lo() + n))] = value;
	}
	void step()
	{
		if (!down_) {
			++block_;
			return;
		}
		block_ = static_cast<uint16_t>(block_ + 0x100);
		if (block_ >> 8 == MAP_END) {
			block_ = static_cast<uint16_t>(MAP_TOP << 8 | (block_ & 0xff));
			owner_.map_sram(static_cast<uint8_t>(mem_.sram_bank() + 1));
		}
	}

	TileQueue &owner_;
	Memory mem_;
	const Blocks &blocks_;
	uint16_t block_;
	bool down_;
	uint8_t near_, far_;
};

// 12 blocks, from the middle of the first or to the middle of the last
void TileQueue::queue_column_of(Layer layer, uint16_t block, bool right_half)
{
	const bool from_middle = mem_.block_y().lo() & 0x08;
	auto queue = [&] {
		Run run(*this, layer, block, true, right_half);
		if (from_middle) {
			run.second_half();
			run.whole(10);
			run.last_whole();
		} else {
			run.whole(11);
			run.last_half();
		}
	};
	if (layer == ATTRIBUTES)
		in_wram(blocks(layer).wram, queue);
	else
		queue();
}

// 13 blocks
void TileQueue::queue_row_of(Layer layer, uint16_t block, bool bottom_half)
{
	const bool from_middle = mem_.block_x().lo() & 0x08;
	auto queue = [&] {
		Run run(*this, layer, block, false, bottom_half);
		if (!from_middle) {
			run.whole(12);
			run.last_half();
			return;
		}
		run.second_half();
		if (bottom_half) {
			run.whole(11);
			run.last_whole();
		} else {
			run.whole(12);
		}
	};
	if (layer == ATTRIBUTES)
		in_wram(blocks(layer).wram, queue);
	else
		queue();
}

// 16 blocks, as tall as the BG map. A bug in the original (see
// docs/ASM_BUGS.md): for the attributes of a right half, it reads the
// first half block from the queue rather than from the blocks, and
// otherwise queues half a block too many.
void TileQueue::queue_tall_column_of(Layer layer, uint16_t block, bool right_half)
{
	const bool from_middle = mem_.block_y().lo() & 0x08;
	const bool buggy = layer == ATTRIBUTES && right_half;
	auto queue = [&] {
		Run run(*this, layer, block, true, right_half);
		if (from_middle)
			run.second_half_from(buggy ? wBGMapTileVRAM1Queue : blocks(layer).entries);
		run.whole(TILEMAP_HEIGHT / 2);
		if (buggy && !from_middle)
			run.last_half();
	};
	if (layer == ATTRIBUTES)
		in_wram(blocks(layer).wram, queue);
	else
		queue();
}

// ---- What scrolled into view ----

// next gives the place after one (the queue wraps within its page)
template <class F>
void TileQueue::queue_addresses(uint16_t bg, int count, F next)
{
	uint8_t at = static_cast<uint8_t>(wBGMapAddressQueue + mem_.bg_map_address_queue_size());
	for (int i = 0; i < count; i++, bg = next(bg)) {
		mem_[static_cast<uint16_t>((wBGMapAddressQueue & 0xff00) | at++)] = static_cast<uint8_t>(bg >> 8);
		mem_[static_cast<uint16_t>((wBGMapAddressQueue & 0xff00) | at++)] = static_cast<uint8_t>(bg);
	}
	mem_.bg_map_address_queue_size() += 2 * count;
}

uint16_t TileQueue::block_at_pos()
{
	const uint16_t block = home::block_ptr(gb_, wBlockPos).ptr;
	map_sram(mem_.block_ptr_bank());
	return block;
}

void TileQueue::queue_column()
{
	queue_addresses(block_bg_ptr(gb_), COLUMN_TILES, tile_below);
	const uint16_t block = block_at_pos();
	const bool right_half = mem_.block_x().lo() & 0x08;
	queue_column_of(TILES, block, right_half);
	map_sram(mem_.block_ptr_bank());
	queue_column_of(ATTRIBUTES, block, right_half);
	add_tiles(COLUMN_TILES);
}

void TileQueue::queue_row()
{
	queue_addresses(block_bg_ptr(gb_), ROW_TILES, tile_right);
	const uint16_t block = block_at_pos();
	const bool bottom_half = mem_.block_y().lo() & 0x08;
	queue_row_of(TILES, block, bottom_half);
	map_sram(mem_.block_ptr_bank());
	queue_row_of(ATTRIBUTES, block, bottom_half);
	add_tiles(ROW_TILES);
}

// 2 tiles outside the screen, within the level
uint16_t TileQueue::left_of_view() const
{
	const uint16_t x = static_cast<uint16_t>(tile_aligned(mem_.camera_scx()) - 0x10);
	return x & 0x8000 ? 0 : x;
}

uint16_t TileQueue::top_of_view() const
{
	const uint16_t y = static_cast<uint16_t>(tile_aligned(mem_.camera_scy()) - 0x10);
	return y & 0x8000 ? 0 : y;
}

void TileQueue::queue_scrolled_edges()
{
	const uint16_t bottom_of_level = 0x300, right_of_level = 0xa00;
	uint8_t edges = mem_.level_edge_update_flags();
	if (!edges)
		return;

	if (edges & (LEVEL_EDGE_UPDATE_RIGHT | LEVEL_EDGE_UPDATE_LEFT)) {
		const bool right = edges & LEVEL_EDGE_UPDATE_RIGHT;
		const uint16_t top = top_of_view();
		mem_.block_y() = static_cast<uint8_t>((top + 0xb8) >> 8) >= bottom_of_level >> 8 ? bottom_of_level - 0xc0 : top;
		if (right) {
			const uint16_t x = static_cast<uint16_t>(tile_aligned(mem_.camera_scx()) + SCREEN_WIDTH_PX + 0x10);
			mem_.block_x() = x >= right_of_level ? right_of_level - 8 : x;
		} else {
			mem_.block_x() = left_of_view();
		}
		queue_column();
		mem_.level_edge_update_flags() &= ~(right ? LEVEL_EDGE_UPDATE_RIGHT : LEVEL_EDGE_UPDATE_LEFT);
		routines_.in_bank(BANK_SpawnRowEdgeObjects, ADDR_SpawnRowEdgeObjects, [&] { ObjectMap(gb_).spawn_column(); });
		edges = mem_.level_edge_update_flags();
	}

	if (!(edges & (LEVEL_EDGE_UPDATE_UP | LEVEL_EDGE_UPDATE_DOWN)))
		return;
	const bool up = edges & LEVEL_EDGE_UPDATE_UP;
	if (up) {
		mem_.block_y() = top_of_view();
	} else {
		const uint16_t y = static_cast<uint16_t>(tile_aligned(mem_.camera_scy()) + SCREEN_HEIGHT_PX + 0x10);
		mem_.block_y() = y >= bottom_of_level ? bottom_of_level - 8 : y;
	}
	mem_.block_x() = left_of_view();
	queue_row();
	mem_.level_edge_update_flags() &= ~(up ? LEVEL_EDGE_UPDATE_UP : LEVEL_EDGE_UPDATE_DOWN);
	routines_.in_bank(BANK_SpawnColEdgeObjects, ADDR_SpawnColEdgeObjects, [&] { ObjectMap(gb_).spawn_row(); });
}

// ---- A changed block ----

void TileQueue::copy_whole_block(Layer layer, uint8_t block)
{
	const uint16_t entry = static_cast<uint16_t>(blocks(layer).entries + entry_offset(block));
	uint8_t at = static_cast<uint8_t>(blocks(layer).queue + mem_.bg_map_tile_queue_size());
	for (int i = 0; i < 4; i++)
		mem_[static_cast<uint16_t>((blocks(layer).queue & 0xff00) | at++)] = mem_[static_cast<uint16_t>(entry + i)];
}

// wc18e: a ring of 8 blocks, row then column, the rows counted on through
// both SRAM banks; wc19f: the next one
bool TileQueue::queue_changed_block()
{
	if (mem_.is_dma_transfer_pending())
		return false;
	uint8_t &next = mem_.unk_c19f();
	const uint16_t changed = static_cast<uint16_t>(wc18e + next);
	uint8_t row = mem_[changed];
	if (!row)
		return true;
	uint8_t bank = BANK_sLevelBlockObjectMap;
	for (; bank < BANK_sLevelBlockObjectMap + 2 && row >= MAP_END; bank++)
		row = static_cast<uint8_t>(row - (MAP_END - MAP_TOP));
	const uint16_t at = static_cast<uint16_t>(row << 8 | mem_[static_cast<uint16_t>(changed + 1)]);
	mem_.block_ptr_bank() = bank;
	map_sram(bank);

	const uint16_t bg = home::block_bg_map_address(gb_, at);
	int tile = 0;
	queue_addresses(bg, 4, [&](uint16_t last) { return ++tile == 2 ? tile_below(bg) : tile_right(last); });
	const uint8_t block = mem_[at];
	in_wram(BANK_wRoomBlockAttributes, [&] {
		copy_whole_block(TILES, block);
		copy_whole_block(ATTRIBUTES, block);
		add_tiles(4);
		mem_[changed] = 0;
		mem_[static_cast<uint16_t>(changed + 1)] = 0;
		next = static_cast<uint8_t>((next + 2) & 0x0f);
	});
	return true;
}

// ---- A room's start ----

// To the BG map's column at wBGPtr
void TileQueue::copy_queued_column(uint16_t queue)
{
	uint16_t bg = mem_.bg_pointer();
	for (int i = 0; i < TILEMAP_HEIGHT; i++) {
		mem_[bg] = mem_[queue++];
		bg = static_cast<uint16_t>(bg + TILEMAP_WIDTH);
		if (bg >> 8 == v0BGMap1 >> 8)
			bg = static_cast<uint16_t>((v0BGMap0 & 0xff00) | (bg & 0xff));
	}
}

void TileQueue::draw_room()
{
	const uint16_t top = mem_.block_y(), left = mem_.block_x();
	mem_.word_be(wBackupBlockPos) = top;
	mem_.word_be(wBackupBlockPos + 2) = left;
	uint8_t &columns = mem_.draw_room_width_loop_var();
	for (columns = TILEMAP_WIDTH; columns; --columns) {
		queue_addresses(block_bg_ptr(gb_), TILEMAP_HEIGHT, tile_below);
		const uint16_t block = block_at_pos();
		const bool right_half = mem_.block_x().lo() & 0x08;
		routines_.in_bank(BANK_QueueBlockTilesAlongRow_OddColumn,
			right_half ? ADDR_QueueBlockTilesAlongRow_OddColumn : ADDR_QueueBlockTilesAlongRow_EvenColumn,
			[&] { queue_tall_column_of(TILES, block, right_half); });
		map_sram(mem_.block_ptr_bank());
		routines_.in_bank(BANK_QueueBlockTilesAlongRow_OddColumn,
			right_half ? ADDR_QueueBlockAttributesAlongRow_OddColumn : ADDR_QueueBlockAttributesAlongRow_EvenColumn,
			[&] { queue_tall_column_of(ATTRIBUTES, block, right_half); });

		copy_queued_column(wBGMapTileVRAM0Queue);
		mem_[rVBK] = 1;
		copy_queued_column(wBGMapTileVRAM1Queue);
		mem_[rVBK] = 0;
		mem_.bg_map_address_queue_size() = 0;
		mem_.bg_map_tile_queue_size() = 0;
		mem_.block_x() = static_cast<uint16_t>(mem_.block_x() + 8);
	}
	mem_.block_y() = top;
	mem_.block_x() = left;
}

// ---- The V-Blank's copy ----

void TileQueue::install_vblank()
{
	home::copy(gb_, ROM(gb_, VBlank_Level) + 0x0c, wVBlankFunc, 3); // jp LevelVBlankFunc
}

// The game writes the copy as code, a copy for each tile:
//   ld a, [hli] / ld d, a / ld a, [hli] / ld e, a / ld a, [bc] / ld [de], a / inc c
uint16_t TileQueue::write_copies(uint16_t at, uint8_t count)
{
	static constexpr uint8_t CODE[] = {0x2a, 0x57, 0x2a, 0x5f, 0x0a, 0x12, 0x0c};
	do {
		for (uint8_t byte : CODE)
			mem_[at++] = byte;
	} while (--count);
	return at;
}

void TileQueue::write_jump(uint16_t at, uint16_t to)
{
	mem_[at] = 0xc3;
	mem_[static_cast<uint16_t>(at + 1)] = static_cast<uint8_t>(to);
	mem_[static_cast<uint16_t>(at + 2)] = static_cast<uint8_t>(to >> 8);
}

void TileQueue::build_vblank_code()
{
	uint16_t at = wVBlankFunc + 0x10;
	if (const uint8_t size = mem_.bg_map_tile_queue_size()) {
		write_jump(write_copies(at, size), ADDR_ProcessLevelTileQueue_VRAM1);
		at = write_copies(wVBlankFuncExtended, mem_.bg_map_tile_queue_size());
	}
	write_jump(at, ADDR_ClearLevelTileQueue);
}

void queue_scrolled_edge(GB *gb) { TileQueue(gb).queue_scrolled_edges(); }
void set_tile_queue_processing_functions(GB *gb) { TileQueue(gb).build_vblank_code(); }

// ProcessMultiBlock's loop calls this, and the b it leaves goes on through
// ProcessBlock to the multi-block functions that jump straight to the
// replace (Func_18f32 and the like), which write it to the level map as
// the new block: 1 (SRAM1) when there was nothing to queue, 0 after
// queueing one, the caller's while a DMA's pending.
void queue_changed_block(GB *gb)
{
	const Memory mem(gb);
	const bool nothing = !mem[static_cast<uint16_t>(wc18e + mem.unk_c19f())];
	if (TileQueue(gb).queue_changed_block())
		gb->cpu.b = nothing ? BANK_sLevelBlockObjectMap : 0;
}

} // namespace wl3::level

using wl3::level::TileQueue;

// No caller reads a register these leave, but for Func_bb85's b
PORT_EX(Func_8ed9, 0, ALL_REGISTERS) { TileQueue(gb).queue_scrolled_edges(); }
PORT_EX(Func_a0e2, 0, ALL_REGISTERS) { TileQueue(gb).queue_column(); }
PORT_EX(Func_a2aa, 0, ALL_REGISTERS) { TileQueue(gb).queue_column_of(TileQueue::TILES, REG_HL(gb), true); }
PORT_EX(Func_a79e, 0, ALL_REGISTERS) { TileQueue(gb).queue_column_of(TileQueue::ATTRIBUTES, REG_HL(gb), true); }
PORT_EX(Func_aca6, 0, ALL_REGISTERS) { TileQueue(gb).queue_column_of(TileQueue::TILES, REG_HL(gb), false); }
PORT_EX(Func_b182, 0, ALL_REGISTERS) { TileQueue(gb).queue_column_of(TileQueue::ATTRIBUTES, REG_HL(gb), false); }
PORT_EX(QueueBlockTilesAlongRow_OddColumn, 0, ALL_REGISTERS) { TileQueue(gb).queue_tall_column_of(TileQueue::TILES, REG_HL(gb), true); }
PORT_EX(QueueBlockAttributesAlongRow_OddColumn, 0, ALL_REGISTERS) { TileQueue(gb).queue_tall_column_of(TileQueue::ATTRIBUTES, REG_HL(gb), true); }
PORT_EX(QueueBlockTilesAlongRow_EvenColumn, 0, ALL_REGISTERS) { TileQueue(gb).queue_tall_column_of(TileQueue::TILES, REG_HL(gb), false); }
PORT_EX(QueueBlockAttributesAlongRow_EvenColumn, 0, ALL_REGISTERS) { TileQueue(gb).queue_tall_column_of(TileQueue::ATTRIBUTES, REG_HL(gb), false); }
PORT_EX(Func_bb85, 0, ALL_REGISTERS & ~R_B) { wl3::level::queue_changed_block(gb); }
PORT_EX(DrawRoom_FromStart, 0, ALL_REGISTERS) { TileQueue(gb).draw_room(); }
PORT_EX(VBlank_Level, 0, ALL_REGISTERS) { TileQueue(gb).install_vblank(); }
PORT_EX(SetTileQueueProcessingFunctions, 0, ALL_REGISTERS) { TileQueue(gb).build_vblank_code(); }
