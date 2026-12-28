// The map's top bar (bank20.asm): UpdateTopBar and its buttons.
// The modules whose code is all in one bank read their ROM data from it
// (mem_ with that bank: Memory(gb, bank)), whatever is mapped.
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

class TopBar : public MapPart {
public:
	explicit TopBar(GB *gb) : MapPart(gb, BANK_UpdateTopBar) {}

	void update(); // UpdateTopBar
	void init_buttons(); // UpdateTopBar.InitTopBarButtons

private:
	// the states, by wOWBarsState
	void start_close_bottom_bar();
	void handle_bottom_bar_close();
	void open();
	void handle_input();
	void close();
	bool wait_for_selection();
	void cutscene();
	void collection();
	void next_map();
	void day_night();
	void delay_day_night_transition();
	void do_day_night_transition();

	bool handle_selection(); // HandleTopBarSelection
	void press_button(uint16_t attrs);
	void advance_obj_state(uint16_t state);
	bool handle_dpad(); // HandleTopBarDPad

	void show_selected_button(); // ShowTopBarSelectedButton
	void load_button_attributes(); // LoadTopBarButtonAttributes
	void write_button_attrs(uint16_t dest, const uint8_t *attrs); // Func_8269f
	void apply_button_attributes(); // ApplyTopBarButtonAttributes
	void draw(); // DrawTopBar
	void draw_obj(uint8_t state, uint16_t duration, uint16_t obj);
	void animate(uint8_t state, uint16_t duration); // Func_82521

	void copy_far_bytes(uint8_t bank, uint16_t src, uint16_t dest, uint8_t count);
	void set_obj_pals_to_load();
};

} // namespace wl3::overworld
