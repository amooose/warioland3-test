// The machine under the game: its buttons, interrupts, time and saved
// memory. With video/display.hpp (the screen) and audio/chip.hpp (the sound
// chip), the only code that knows its registers.
#pragma once

#include "../native.hpp"

namespace wl3 {

class Machine {
public:
	explicit Machine(GB *gb) : gb_(gb) {}

	// The buttons held, as PAD_...
	uint8_t read_buttons() const;

	// ---- Interrupts ----
	void allow_only_vblank() const; // of the interrupts
	void block_all() const; // and forgets those waiting
	void drop_line_interrupts() const;
	void block_line_interrupts() const { gb_write(gb_, rSTAT, 0); }
	// Whether each is allowed (IE_...), to block V-Blank's for a while
	uint8_t allowed() const { return gb_read(gb_, rIE); }
	void allow(uint8_t interrupts) const { gb_write(gb_, rIE, interrupts); }
	void forget_waiting() const { gb_write(gb_, rIF, 0); }

	// ---- The CPU's speed ----
	// To the double; false if it ran at it already
	bool double_speed() const;

	// ---- The screen's drawing ----
	void wait_next_hblank() const;
	void wait_for_vblank_end() const;
	void copy_sprites(uint8_t page) const; // to the screen, from this page of memory

	// ---- The saved memory (the battery's) ----
	void enable_saved_memory() const { gb_write(gb_, rRAMG, RAMG_SRAM_ENABLE); }
	void use_saved_bank(uint8_t bank) const { gb_write(gb_, rRAMB + 0x100, bank); }

	void infrared_off() const { gb_write(gb_, rRP, 0); }
	void clear_rom_bank_high() const { gb_write(gb_, rROMB1 + 0x100, 0); }

	// Whether the game can start over; a test of the routine that would ends there
	bool can_restart() const;

private:
	GB *gb_;
};

} // namespace wl3
