// The tests' entry points into overworld/palettes.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/palettes.cpp"
#include "hook.hpp"

using wl3::overworld::Palettes;

// Farcalled by the map's C++ (and _PrologueFade, Func_84e43 by bank2b's C,
// which reads no registers after); FadeInLevelName leaves c (1 while
// fading).
PORT_EX(DayNightTransition, 0, ALL_REGISTERS) { Palettes(gb).day_night(); }
PORT_EX(Func_84b97, 0, ALL_REGISTERS) { Palettes(gb).to_daytime(); }
PORT_EX(Func_84c0d, 0, ALL_REGISTERS) { Palettes(gb).spell_transition(); }
PORT_EX(OWGreyTransition, 0, ALL_REGISTERS) { Palettes(gb).grey_transition(); }
PORT_EX(LoadGreyOWPals, 0, ALL_REGISTERS) { Palettes(gb).load_grey(); }
PORT_EX(FadeInLevelName, 0, R_A | R_F | R_B | R_D | R_E | R_H | R_L) { gb->cpu.c = Palettes(gb).fade_in_level_name(); }
PORT_EX(Func_852e5, 0, ALL_REGISTERS) { Palettes(gb).fade_out_level_name(); }
PORT_EX(Func_84e43, 0, ALL_REGISTERS) { Palettes(gb).fade(); }
PORT_EX(Func_84fff, 0, ALL_REGISTERS) { Palettes(gb).fade_to_next_step(); }
PORT_EX(Func_85046, 0, ALL_REGISTERS) { Palettes(gb).whiten_to_next_step(); }
PORT_EX(Func_850b9, 0, ALL_REGISTERS) { Palettes(gb).whiten_objects_to_next_step(); }
PORT_EX(Func_850ff, 0, ALL_REGISTERS) { Palettes(gb).whiten_bg_to_next_step(); }
PORT_EX(Func_85145, 0, ALL_REGISTERS) { Palettes(gb).fade_to_next_map_step(); }
PORT_EX(Func_8518c, 0, ALL_REGISTERS) { Palettes(gb).fade_bg_to_next_map_step(); }
PORT_EX(_PrologueFade, 0, ALL_REGISTERS) { Palettes(gb).prologue_fade(); }
PORT_EX(ApplyPalConfig_Bank21, 0, ALL_REGISTERS) { wl3::home::apply_pal_config(gb, wl3::PalConfig(gb, REG_HL(gb))); }
PORT_EX(ApplyPalConfig1, 0, ALL_REGISTERS) { wl3::home::apply_pal_config(gb, wl3::Memory(gb).bg_pal_config()); }
PORT_EX(ApplyPalConfig2, 0, ALL_REGISTERS) { wl3::home::apply_pal_config(gb, wl3::Memory(gb).ob_pal_config()); }
PORT_EX(LoadOWStarIndicatorPals, 0, ALL_REGISTERS) { Palettes(gb).star_indicator_pals(); }
PORT_EX(Func_854ee, 0, ALL_REGISTERS) { Palettes(gb).update_tiles(REG_HL(gb)); }
PORT_EX(Func_85a68, 0, ALL_REGISTERS) { Palettes(gb).freeze_column(wl3::overworld::ice_stream(gb, 0)); }
PORT_EX(Func_85aa2, 0, ALL_REGISTERS) { Palettes(gb).freeze_column(wl3::overworld::ice_stream(gb, 1)); }
PORT_EX(Func_85acb, 0, ALL_REGISTERS) { Palettes(gb).freeze_column(wl3::overworld::ice_stream(gb, 2)); }

// Only the routines above run these.
PORT_COVERED(LoadBaseAndTargetOWPals);
PORT_COVERED(GetOWPals);
PORT_COVERED(InitColourFadeStructs);
PORT_COVERED(CopyPalToColourFadeStructs);
PORT_COVERED(ApplyPalFadeColours);
PORT_COVERED(SkipDayNightTransition);
PORT_COVERED(VBlank_OWPalTransition);
PORT_COVERED(ClearTempPals_Bank21);
PORT_COVERED(Func_851bc);
PORT_COVERED(Func_851d1);
PORT_COVERED(FadeBGPalConfig);
PORT_COVERED(FadePalConfig);
PORT_COVERED(Func_85a91);
PORT_COVERED(GetMapSidePalGroup1);
PORT_COVERED(GetMapSidePalGroup2);
PORT_COVERED(Func_84fd5); // unreferenced
