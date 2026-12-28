// A level's four treasures (bank26.asm): their IDs, palettes and tiles, for
// the map's bottom bar, the levels and the clear screen.
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

class LevelTreasures : public MapPart {
public:
	explicit LevelTreasures(GB *gb) : MapPart(gb, BANK_ClearTreasureData) {}

	void load_for_level(); // tiles to VRAM too
	void load_for_bottom_bar(); // those not collected yet hidden

	// The steps
	void clear();
	void load_ids();
	void load_pals();
	void load_tiles();
	void copy_ids_to_bottom_bar();
	void show_musical_coins();
	void hide_uncollected();
	void look_up_collected();
	void load_flags();
	void farcall_load_flags()
	{
		routines_.in_bank(BANK_GetOWLevelCollectedTreasures, ADDR_GetOWLevelCollectedTreasures, [&] { load_flags(); });
	}
	void load_time_attack_score();

private:
	uint8_t *treasure_ids() const { return &mem_.level_treasure_i_ds(); } // the level's 4
	uint8_t load_tiles_of(uint8_t treasure, uint8_t *&dest);
	bool on_level() { return mem_.ow_level() && mem_.ow_level() != 0x80; }
};

} // namespace wl3::overworld
