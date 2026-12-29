// The small screens, as C++: the notice on a Game Boy that can't run the
// game (src/engine/gb_incompatible), the language selection of a new game
// (src/engine/language_selection) and the "Perfect" screen after collecting
// everything (src/engine/perfect), and the credits (src/engine/credits).
#pragma once

#include "../menu_object.hpp"
#include "../routines.hpp"
#include "../data/named.hpp"

namespace wl3::screens {

// What the screens share: the machine, and their objects.
class Screen {
public:
	// a screen whose code is all in code_bank: its ROM data from there
	Screen(GB *gb, uint8_t code_bank) : gb_(gb), mem_(gb, code_bank), routines_(gb, code_bank) {}

protected:
	MenuObject object(int n) const { return menu_object(gb_, n); }

	GB *gb_;
	Memory mem_;
	state::ActionHelp action_help_{gb_};
	state::Game game_{gb_};
	state::Input input_{gb_};
	state::Progress progress_{gb_};
	state::Screen screen_{gb_};
	state::Sound sound_{gb_};
	Display display_{gb_};
	Routines routines_;
};

class GBIncompatible : public Screen {
public:
	explicit GBIncompatible(GB *gb) : Screen(gb, rom::LANGUAGE_SELECTION_STATE_TABLE_BANK) {}

	void run_state(); // GBIncompatibleStateTable

private:
	void init(); // GBIncompatible
};

class LanguageSelection : public Screen {
public:
	explicit LanguageSelection(GB *gb) : Screen(gb, rom::LANGUAGE_SELECTION_STATE_TABLE_BANK) {}

	void run_state(); // LanguageSelectionStateTable.jump

private:
	void init(); // InitLanguageSelection
	void update(); // LanguageSelection
	void choose(uint8_t language, uint8_t cursor_y);
	void draw_cursor();
};

class Perfect : public Screen {
public:
	explicit Perfect(GB *gb) : Screen(gb, rom::PERFECT_STATE_TABLE_BANK) {}

	void run_state(); // _PerfectStateTable

private:
	void init(); // InitPerfectScreen
	void update(); // UpdatePerfectScreen
	void next_colours(); // the palettes cycling as the screen fades in
	void set_colours(uint16_t pals); // Func_dc101 and others
	void draw_sprite(); // Func_dc158
};

class Credits : public Screen {
public:
	explicit Credits(GB *gb) : Screen(gb, rom::CREDITS_STATE_TABLE_BANK) {}

	void run_state(); // _CreditsStateTable

private:
	MenuObject music_box() const { return screen_object(gb_); }
	MenuObject winding_key() const { return object(1); }

	void init(); // InitCredits
	void load_gfx(); // LoadCreditsGfx
	void set_music_box(uint8_t y, uint8_t x, uint16_t frameset, uint16_t oam, uint8_t bank);
	void animate_music_box();
	void draw_music_box(); // LoadCreditsMusicBoxSprite
	void show(); // ShowCredits
	void write_next_line();
	void music_box_plays(); // Func_160190
	void close_up(); // Func_16026c
	void music_box_stops(); // Func_1602ee
	void wind_key(bool slowly); // Func_160318 (slowly), Func_160365
	void last_state(); // Func_160365
	state::Credits credits_{gb_};
};

} // namespace wl3::screens
