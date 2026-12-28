// The level's V-Blank function (src/home/level_vblank.asm): a pending copy
// to the VRAM, or else the tiles queued for the BG map (level/tile_queue.cpp).
#include "memory.hpp"
#include "sprites.hpp"
#include "vblank_routines.hpp"

#include <algorithm>

namespace wl3::home {

namespace {

class LevelVBlank : public VBlankFunction {
public:
	explicit LevelVBlank(GB *gb) : VBlankFunction(gb) {}

	void run()
	{
		if (mem_.is_dma_transfer_pending()) {
			pending_vram_dma(gb_);
			mem_.is_dma_transfer_pending() = 0;
			shake_and_scroll();
			transfer_sprites();
			clear_queue();
			return;
		}
		mem_[rRAMB + 0x100] = 0; // SRAM0
		shake_and_scroll();
		transfer_sprites();
		draw_queued_tiles();
	}

	// The original writes the copies as code, from a fixed place on, one for
	// each tile (TileQueue::build_vblank_code): it says how many to draw.
	void draw_queued_tiles()
	{
		if (draw(&mem_.vblank_func() + 0x10, &mem_.bg_map_tile_vram0_queue()))
			draw_queued_attributes();
		else
			clear_queue();
	}
	void draw_queued_attributes()
	{
		mem_[rVBK] = 1;
		draw(&mem_.vblank_func_extended(), &mem_.bg_map_tile_vram1_queue());
		clear_queue();
	}
	void clear_queue()
	{
		mem_.bg_map_tile_queue_size() = 0;
		mem_.bg_map_address_queue_size() = 0;
	}

private:
	void shake_and_scroll()
	{
		mem_[rSCY] = static_cast<uint8_t>(mem_.scy() + mem_.scy_shake());
		mem_[rSCX] = mem_.scx();
	}

	static bool is_copy(const uint8_t *code)
	{
		// ld a, [hli] / ld d, a / ld a, [hli] / ld e, a / ld a, [bc] / ld [de], a / inc c
		static constexpr uint8_t COPY[COPY_SIZE] = {0x2a, 0x57, 0x2a, 0x5f, 0x0a, 0x12, 0x0c};
		return std::equal(COPY, COPY + COPY_SIZE, code);
	}
	int count_copies(const uint8_t *code) const
	{
		int count = 0;
		while (count < 0x100 && is_copy(code + count * COPY_SIZE))
			count++;
		return count;
	}

	// The tiles, each to its place in wBGMapAddressQueue; how many
	int draw(const uint8_t *code, uint8_t *tiles)
	{
		const int count = count_copies(code);
		const uint8_t *at = &mem_.bg_map_address_queue();
		for (int i = 0; i < count; i++, at += 2)
			mem_[static_cast<uint16_t>(at[0] << 8 | at[1])] = mem_.in_page(tiles, i);
		return count;
	}

	static constexpr int COPY_SIZE = 7;
};

} // namespace

const VBlankRoutine VBLANK_LEVEL{VBLANK_ROUTINE(VBlank_Level__Func, VBlank_Level__end), [](GB *gb) { LevelVBlank(gb).run(); }};

} // namespace wl3::home

using wl3::home::LevelVBlank;

// The original reaches these within its V-Blank function, whose caller keeps
// the registers
PORT_EX(LevelVBlankFunc, 0, ALL_REGISTERS) { LevelVBlank(gb).run(); }
PORT_EX(ProcessLevelTileQueue_VRAM1, 0, ALL_REGISTERS) { LevelVBlank(gb).draw_queued_attributes(); }
PORT_EX(ClearLevelTileQueue, 0, ALL_REGISTERS) { LevelVBlank(gb).clear_queue(); }
