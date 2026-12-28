// The map's palettes and tile updates (bank21.asm): the day and night
// transitions (each colour stepped in a ColourFadeStruct), the PalConfig
// fades (FadePalConfig), the level name's, and the scenes' tile blocks.
#pragma once

#include "map_part.hpp"

namespace wl3::overworld {

// One of the freezing sea's three streams of tile columns
// (MapFunctions::freeze_sea), over the UI objects
class IceStream : public Struct<BANK_wOWUIObj1, 8> {
public:
	using Struct::Struct;
	uint8_t &frames() const { return byte(0); } // 0: not running
	Little16 &list() const { return word(1); } // its next column, in ROM
	uint8_t &rows() const { return byte(3); } // the column's, left
	Little16 &dest() const { return word(4); }
	Little16 &source() const { return word(6); }
};
inline IceStream ice_stream(GB *gb, int n) { return {gb, static_cast<uint16_t>(wOWUIObj1 + n * 8)}; }

// colour_fade_struct: a component (red, green or blue) of a colour, on its
// way from base to target
class ColourFade : public Struct<BANK_wFadePals, 8> {
public:
	static constexpr int LENGTH = 8;

	using Struct::Struct;
	uint8_t &base() const { return byte(0); }
	uint8_t &target() const { return byte(1); }
	uint8_t &sign() const { return byte(2); } // 1 up, 2 down
	uint8_t &diff() const { return byte(3); }
	uint8_t &accumulator() const { return byte(4); }
	uint8_t &current() const { return byte(5); }
};

class Palettes : public MapPart {
public:
	explicit Palettes(GB *gb) : MapPart(gb, BANK_DayNightTransition) {}

	void day_night(); // DayNightTransition
	void to_daytime(); // Func_84b97
	void spell_transition(); // Func_84c0d
	void grey_transition(); // OWGreyTransition
	void load_grey(); // LoadGreyOWPals
	bool fade_in_level_name(); // FadeInLevelName; whether still fading
	// the same, farcalled
	bool farcall_fade_in_level_name()
	{
		bool going = false;
		routines_.in_bank(BANK_FadeInLevelName, ADDR_FadeInLevelName, [&] { going = fade_in_level_name(); });
		return going;
	}
	void fade_out_level_name(); // Func_852e5
	void fade(); // Func_84e43: until done
	void fade_to_next_step(); // Func_84fff: then the scene's next step
	void whiten_to_next_step(); // Func_85046: all but BG palette 0, to white
	void whiten_objects_to_next_step(); // Func_850b9
	void whiten_bg_to_next_step(); // Func_850ff
	void fade_to_next_map_step(); // Func_85145: then the map function's next step
	void fade_bg_to_next_map_step(); // Func_8518c
	void prologue_fade(); // _PrologueFade
	void star_indicator_pals(); // LoadOWStarIndicatorPals
	void update_tiles(uint16_t data); // Func_854ee
	void freeze_column(IceStream ice); // Func_85a68, Func_85aa2, Func_85acb

private:
	bool fade_pal_config(uint8_t &steps); // FadePalConfig; whether short of 0x20
	bool fade_bg(); // FadeBGPalConfig
	bool fade_bg_slow(); // Func_851bc
	bool fade_ob_slow(); // Func_851d1
	bool fade_all(bool ob);
	void next_step();
	using FadeField = uint8_t &(ColourFade::*)() const;
	void to_fade_structs(Source src, FadeField field); // CopyPalToColourFadeStructs
	void init_fade_structs(); // InitColourFadeStructs
	void apply_fade_structs(); // ApplyPalFadeColours
	void next_transition(); // DayNightTransition.AdvanceTable
	uint16_t ow_pals(uint8_t which); // GetOWPals
	void load_base_and_target(uint8_t which); // LoadBaseAndTargetOWPals
	void transition_vblank(); // VBlank_OWPalTransition
	void start_transition(); // DayNightTransition.LoadBaseAndTargetPals
	void fade_colours(); // DayNightTransition.FadeColours
	void skip_transition(); // SkipDayNightTransition
	void switch_day_night(); // DayNightTransition.SwitchDayNight
};

} // namespace wl3::overworld
