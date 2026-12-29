// What the V-Blank interrupt runs each frame: the scroll, the palettes and
// tiles that changed, then the sprites to the screen.
//
// The original copies the function it wants to RAM (wVBlankFunc) and runs it
// there. The code in RAM still says which one is installed, as it does in
// the original's saved states.
#pragma once

#include "../native.hpp"

namespace wl3::home {

void transfer_sprites(GB *gb); // the virtual OAM to the OAM

class VBlankFunction {
protected:
	explicit VBlankFunction(GB *gb) : gb_(gb), mem_(gb) {}

	void scroll()
	{
		display_.set_scroll(state::Screen(gb_).scx(), state::Screen(gb_).scy());
	}
	void transfer_sprites() { home::transfer_sprites(gb_); }

	GB *gb_;
	Memory mem_;
	state::Game game_{gb_};
	state::Screen screen_{gb_};
	state::VBlank vblank_{gb_};
	Display display_{gb_};
};

// One that can be installed: the original's code for it, which install()
// copies, and what it does
class VBlankRoutine {
public:
	VBlankRoutine(const char *label, uint8_t bank, uint16_t address, uint16_t size, void (*run)(GB *gb));

	void install(GB *gb) const;
	void run(GB *gb) const { run_(gb); }

	// The one installed, or null
	static const VBlankRoutine *installed(GB *gb);
	static void for_each(void (*visit)(const VBlankRoutine &routine));

	const char *label() const { return label_; }
	uint8_t bank() const { return bank_; }
	uint16_t address() const { return address_; }
	void (*function() const)(GB *gb) { return run_; }

private:
	bool is_at(const uint8_t *code, GB *gb) const;

	const char *label_;
	uint8_t bank_;
	uint16_t address_;
	uint16_t size_;
	void (*run_)(GB *gb);
};

// The original's code from a label up to its end's
#define VBLANK_ROUTINE(name, end) #name, BANK_##name, ADDR_##name, ADDR_##end - ADDR_##name

// While a fade or a door's transition runs, its own function stands in for
// the screen's
void put_aside_vblank(GB *gb, const VBlankRoutine &stand_in);
void put_back_vblank(GB *gb);

void run_vblank_function(GB *gb); // the one installed
void vblank_interrupt(GB *gb); // runs it if it's enabled

} // namespace wl3::home
