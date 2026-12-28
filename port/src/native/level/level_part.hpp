// What the parts of the level engine share: the memory banks they map in
// while they work, and the steps of a frame more than one of them takes.
#pragma once

#include <initializer_list>

#include "../native.hpp"
#include "../ram.hpp"
#include "../routines.hpp"
#include "frame.hpp"

namespace wl3::level {

// The level's block map: a page of SRAM a row (over two banks), a byte a
// block. Bit 7 is an object that hasn't spawned.
constexpr uint8_t MAP_TOP = sLevelBlockObjectMap >> 8;
constexpr uint8_t MAP_END = 0xc0; // past the last page of a bank
constexpr uint8_t BLOCK_HAS_OBJECT = 0x80;

class LevelPart {
protected:
	LevelPart(GB *gb, int code_bank) : gb_(gb), mem_(gb, code_bank), routines_(gb, code_bank) {}

	void map_sram(uint8_t bank)
	{
		mem_.sram_bank() = bank;
		mem_[rRAMB + 0x100] = bank;
	}
	// fn with an SRAM or WRAM bank mapped, and the one before after it
	template <class F>
	void in_sram(uint8_t bank, F fn)
	{
		const uint8_t before = mem_.sram_bank();
		map_sram(bank);
		fn();
		map_sram(before);
	}
	template <class F>
	void in_wram(uint8_t bank, F fn)
	{
		const uint8_t before = mem_[rWBK];
		mem_[rWBK] = bank;
		fn();
		mem_[rWBK] = before;
	}
	template <class F>
	void in_objects_wram(F fn) { in_wram(BANK_wObjects, fn); }

	void run_objects()
	{
		routines_.in_bank(BANK_UpdateObjects, ADDR_UpdateObjects, [&] { update_objects(gb_); });
	}
	// Wario, with the objects behind and in front of him
	void draw_sprites()
	{
		in_objects_wram([&] {
			routines_.in_bank(BANK_DrawObjects_NoPriority, ADDR_DrawObjects_NoPriority, [&] { draw_objects_no_priority(gb_); });
		});
		home::draw_wario(gb_);
		in_objects_wram([&] {
			routines_.in_bank(BANK_DrawObjects_WithPriority, ADDR_DrawObjects_WithPriority, [&] { draw_objects_with_priority(gb_); });
		});
	}
	// Has the next V-Blank draw what's in the tile queue
	void send_tile_queue()
	{
		gb_->cpu.ime = false;
		set_tile_queue_processing_functions(gb_);
		gb_->cpu.ime = true;
		gb_->cpu.ime_delay = 0;
	}
	// Resuming a level saved part way: most of it is as it was
	bool resuming() const { return mem_.unk_ceef() & 0x3c; }

	GB *gb_;
	Memory mem_;
	Routines routines_;
};

} // namespace wl3::level
