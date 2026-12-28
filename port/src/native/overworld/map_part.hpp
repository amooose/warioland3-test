// What the parts of the overworld share: the map's memory and routines (its
// variables are in WRAM bank 2), and its scene objects.
#pragma once

#include "../menu_object.hpp"
#include "../home/ow.hpp"
#include "../routines.hpp"

#include <initializer_list>

namespace wl3::overworld {

class MapPart {
protected:
	// bank: where the part's code is, and its ROM data
	MapPart(GB *gb, uint8_t bank) : gb_(gb), mem_(gb, bank), wram_(gb), routines_(gb, bank) {}

	// A state or an index the game never has: only the fuzz gets there
	void unrealistic()
	{
		if (gb_->test.active)
			gb_->test.unrealistic = true;
	}

	// Starts a scene object's state (its animation from the beginning)
	static void set_state(SceneObject obj, uint8_t state) { obj.start(state); }
	// The scene objects, 1 to 15; 0 is the "current" one's place, used as
	// one more
	SceneObject object(int n) const { return mem_.scene_object(n); }
	SceneObject cur_object() const { return object(0); }
	// ApplyOWMovement(_Mirrored): obj's next step along the ROM's movement
	// data; whether still moving
	bool move(SceneObject obj, uint16_t data, bool mirrored = false)
	{
		return !home::apply_ow_movement(gb_, obj.addr(), data, mirrored, mem_.code_bank()).finished;
	}
	void set_wario_state(uint8_t state); // scene Wario's

	template <class F>
	void without_interrupts(F fn)
	{
		gb_->cpu.ime = false;
		fn();
		gb_->cpu.ime = true;
		gb_->cpu.ime_delay = 0;
	}

	void set_vram1(bool on) { mem_[rVBK] = on ? 1 : 0; }
	void decompress(uint8_t bank, uint16_t src, uint16_t dest, bool vram1 = false)
	{
		if (vram1)
			set_vram1(true);
		wram_.temp_bank() = bank;
		routines_.in_bank(bank, ADDR_Decompress, [&] { home::decompress(gb_, RomPtr(gb_, bank, src), dest); });
		if (vram1)
			set_vram1(false);
	}

	GB *gb_;
	Memory mem_;
	Wram wram_;
	Routines routines_;
};

} // namespace wl3::overworld
