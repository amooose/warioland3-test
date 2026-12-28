// The map sides' scene objects between scenes (bank2d.asm,
// UpdateMapSideOWAnimations): each side's objects by state, peeking out,
// switching day and night, the leaves falling.
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

class SideAnimations : public MapPart {
public:
	explicit SideAnimations(GB *gb) : MapPart(gb, BANK_UpdateMapSideOWAnimations) {}

	void update(); // UpdateMapSideOWAnimations
	void fall_leaves(); // Func_b542e

private:
	struct Peek {
		uint16_t flag, timer; // out (and how long it's waited)
		uint8_t level_a, level_b; // the map's levels it shows at
		uint16_t state; // the object's
		uint8_t hide, show;
	};
	bool by_day() const { return !mem_.is_night(); }
	void north(uint8_t state); // Func_b7984
	void west(uint8_t state); // Func_b7a6d
	void south(uint8_t state); // Func_b7c18
	void east(uint8_t state); // Func_b7b61
	void peek(const Peek &peek); // Func_b7a32, Func_b7b26, Func_b7c5c
	void leaf(uint16_t phase, uint16_t obj); // Func_b542e.Func_b5435 / .Func_b54ba
	bool east_busy(); // Func_b7be9
	void moon(); // Func_b7cb3
};

} // namespace wl3::overworld
