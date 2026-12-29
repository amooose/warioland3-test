// What the parts of the level engine share: the memory banks they map in
// while they work, and the steps of a frame more than one of them takes.
#pragma once

#include <initializer_list>

#include "../native.hpp"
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
	LevelPart(GB *gb, uint8_t code_bank) : gb_(gb), mem_(gb, code_bank), routines_(gb, code_bank) {}

	void map_sram(uint8_t bank)
	{
		home::use_sram(gb_, bank);
	}
	// fn with an SRAM or WRAM bank mapped, and the one before after it
	template <class F>
	void in_sram(uint8_t bank, F fn)
	{
		const uint8_t before = game_.sram_bank();
		map_sram(bank);
		fn();
		map_sram(before);
	}
	// Wario, with the objects behind and in front of him
	void draw_sprites()
	{
		draw_objects_no_priority(gb_);
		home::draw_wario(gb_);
		draw_objects_with_priority(gb_);
	}
	// Has the next V-Blank draw what's in the tile queue
	void send_tile_queue()
	{
		const home::WithoutInterrupts critical(gb_);
		set_tile_queue_processing_functions(gb_);
	}
	// Resuming a level saved part way: most of it is as it was
	bool resuming() const { return save_.restored_save_copies() & 0x3c; }

	GB *gb_;
	Memory mem_;
	state::Animation animation_{gb_};
	state::Blocks blocks_state_{gb_};
	state::Bosses bosses_{gb_};
	state::Camera camera_{gb_};
	state::Game game_{gb_};
	state::HiddenFigure battle_{gb_};
	state::Input input_{gb_};
	state::Object object_{gb_};
	state::Progress progress_{gb_};
	state::Room room_{gb_};
	state::Save save_{gb_};
	state::Screen screen_{gb_};
	state::VBlank vblank_{gb_};
	state::Wario wario_{gb_};
	Display display_{gb_};
	Routines routines_;
};

} // namespace wl3::level
