// The map's bottom bar (bank20.asm): HandleBottomBar and DrawBottomBar.
#pragma once

#include "map_part.hpp"
#include "../data/named.hpp"

namespace wl3::overworld {

class BottomBar : public MapPart {
public:
	explicit BottomBar(GB *gb) : MapPart(gb, rom::HANDLE_BOTTOM_BAR_BANK) {}

	void handle(); // HandleBottomBar
	void draw(); // DrawBottomBar

private:
	bool possible(); // HandleBottomBar.CheckBottomBarPossible
	void handle_closed();
	void handle_opened();
	void start_closing(bool clear_open_flag);
	void open(); // HandleBottomBar.OpenBottomBar
	void show_next_treasure(); // HandleBottomBar.SetVisibleTreasures
	void close(); // HandleBottomBar.CloseBottomBar

	void draw_best_time(); // Func_82997
	void draw_button_prompt(); // DrawBottomBarButtonPrompt
	void draw_8_coin(); // DrawBottomBar8Coin
	void load_sprite(uint8_t y, uint8_t x, uint8_t frame, uint8_t attributes); // LoadSpriteInsideWindow
	void load_sprite_got_params(uint8_t bank, uint16_t oam);
	void idle(int cycles);
};

} // namespace wl3::overworld
