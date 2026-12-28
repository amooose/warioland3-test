// The treasure collection (bank26.asm), the overworld's states 13 and 15.
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

class TreasureCollection : public MapPart {
public:
	explicit TreasureCollection(GB *gb);

	void init_far(); // InitTreasureCollection
	void update_far(); // TreasureCollection

private:
	void init(); // _InitTreasureCollection
	void update(); // _TreasureCollection
	void clear(uint16_t addr, uint16_t size);
	bool routines_treasure_collected(uint8_t treasure);
	void load_page_gfx(); // LoadCollectionPageTreasureGfx
	void apply_page_pals(); // ApplyPageTreasuresPals
	void set_row_and_column(uint8_t &to_row, uint8_t &to_column, uint8_t cell); // GetCollectionCellRowAndColumn
	void move_cursor(); // GetCollectionCellCoords
	void handle_input(); // HandleTreasureCollectionInput
	void change_page();
	void process_link_state(); // ProcessCollectionLinkState
	void advance_link_state();
	void place_link_markers(); // ProcessCollectionLinkState.Func_9a806
	void animate(); // AnimateTreasureCollection
};

} // namespace wl3::overworld
