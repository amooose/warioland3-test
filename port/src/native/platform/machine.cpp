#include "machine.hpp"

#include "../home/memory.hpp"

#include <cstdio>

namespace wl3 {

// the d-pad in the high half, the buttons in the low one
uint8_t Machine::read_buttons() const
{
	auto held = [this](uint8_t which) {
		gb_write(gb_, rJOYP, which);
		return static_cast<uint8_t>(~gb_read(gb_, rJOYP) & 0x0f);
	};
	const uint8_t dpad = held(JOYP_GET_CTRL_PAD);
	const uint8_t buttons = held(JOYP_GET_BUTTONS);
	gb_write(gb_, rJOYP, JOYP_GET_NONE);
	return static_cast<uint8_t>(dpad << 4 | buttons);
}

void Machine::allow_only_vblank() const
{
	forget_waiting();
	allow(IE_VBLANK);
}

void Machine::block_all() const
{
	forget_waiting();
	allow(0);
}

void Machine::drop_line_interrupts() const
{
	forget_waiting();
	allow(static_cast<uint8_t>(allowed() & ~(1 << B_IE_STAT)));
	gb_write(gb_, rSTAT, static_cast<uint8_t>(gb_read(gb_, rSTAT) & ~(1 << B_STAT_LYC)));
}

bool Machine::double_speed() const
{
	if (gb_read(gb_, rSPD) & 0x80)
		return false;
	gb_write(gb_, rSPD, SPD_PREPARE);
	const uint8_t before = allowed();
	allow(0);
	gb_write(gb_, rJOYP, JOYP_GET_NONE);
	// stop: with the switch armed, it changes the CPU speed
	if (gb_->cpu.speed_switch_armed) {
		gb_->cpu.double_speed = !gb_->cpu.double_speed;
		gb_->cpu.speed_switch_armed = false;
	}
	gb_->div_counter = 0;
	while (!(gb_read(gb_, rSPD) & 0x80)) {
	}
	gb_write(gb_, rJOYP, 0);
	forget_waiting();
	allow(before);
	return true;
}

void Machine::wait_next_hblank() const
{
	while (!(gb_read(gb_, rSTAT) & STAT_MODE))
		home::idle(gb_, 32);
	while (gb_read(gb_, rSTAT) & STAT_MODE)
		home::idle(gb_, 32);
}

void Machine::wait_for_vblank_end() const
{
	if (gb_->test.active) // time stands still
		return;
	while (gb_read(gb_, rLY) >= LY_VBLANK)
		home::idle(gb_, 32);
}

bool Machine::can_restart() const
{
	if (!gb_->test.active)
		return true;
	impossible(gb_);
	gb_->test.crashed = true;
	return false;
}

void Machine::copy_sprites(uint8_t page) const
{
	gb_write(gb_, rDMA, page);
	home::idle(gb_, 8 + 40 * 16); // the original waits for it
}

void impossible(GB *gb, std::source_location where)
{
	if (gb->test.active) {
		gb->test.unrealistic = true;
		return;
	}
	static int reports = 0;
	if (reports++ < 10)
		std::fprintf(stderr, "%s:%u: the game shouldn't get here\n", where.file_name(), static_cast<unsigned>(where.line()));
}

} // namespace wl3
