// The tests' entry points into overworld/map_functions.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/map_functions.cpp"
#include "hook.hpp"

using wl3::overworld::MapFunctions;

// Each run by _DoOWFunction's jumptable (only farcalled, by the scenes'
// play_action: C++); nothing reads registers after.
PORT_EX(NOWFunc_CutTree, 0, ALL_REGISTERS) { MapFunctions(gb).cut_tree(); }
PORT_EX(NOWFunc_OpenGate, 0, ALL_REGISTERS) { MapFunctions(gb).open_gate(); }
PORT_EX(NOWFunc_Garlic, 0, ALL_REGISTERS) { MapFunctions(gb).finish(); }
PORT_EX(NOWFunc_MagicSeed, 0, ALL_REGISTERS) { MapFunctions(gb).north_magic_seed(); }
PORT_EX(NOWFunc_SummonSnake, 0, ALL_REGISTERS) { MapFunctions(gb).north_summon_snake(); }
PORT_EX(NOWFunc_FallLeaves, 0, ALL_REGISTERS) { MapFunctions(gb).fall_leaves(); }
PORT_EX(NOWFunc_PlayMusicBox, 0, ALL_REGISTERS) { MapFunctions(gb).play_music_box(); }
PORT_EX(NOWFunc_Crayon, 0, ALL_REGISTERS) { MapFunctions(gb).crayon(); }
PORT_EX(WOWFunc_Rain, 0, ALL_REGISTERS) { MapFunctions(gb).rain(); }
PORT_EX(WOWFunc_ClearTornado, 0, ALL_REGISTERS) { MapFunctions(gb).clear_tornado(); }
PORT_EX(WOWFunc_ElevatorWorking, 0, ALL_REGISTERS) { MapFunctions(gb).elevator_working(); }
PORT_EX(WOWFunc_MagicSeed, 0, ALL_REGISTERS) { MapFunctions(gb).west_magic_seed(); }
PORT_EX(WOWFunc_SummonSnake, 0, ALL_REGISTERS) { MapFunctions(gb).west_summon_snake(); }
PORT_EX(SOWFunc_MagicSeed, 0, ALL_REGISTERS) { MapFunctions(gb).south_magic_seed(); }
PORT_EX(SOWFunc_YellowMusicBox, 0, ALL_REGISTERS) { MapFunctions(gb).yellow_music_box(); }
PORT_EX(SOWFunc_SummonSnake, 0, ALL_REGISTERS) { MapFunctions(gb).south_summon_snake(); }
PORT_EX(WOWFunc_VulcanoEruption, 0, ALL_REGISTERS) { MapFunctions(gb).west_volcano(); }
PORT_EX(WOWFunc_RedMusicBox, 0, ALL_REGISTERS) { MapFunctions(gb).red_music_box(); }
PORT_EX(WOWFunc_Earthquake, 0, ALL_REGISTERS) { MapFunctions(gb).west_earthquake(); }
PORT_EX(SOWFunc_CanyonThunder, 0, ALL_REGISTERS) { MapFunctions(gb).canyon_thunder(); }
PORT_EX(SOWFunc_RaiseTower, 0, ALL_REGISTERS) { MapFunctions(gb).raise_tower(); }
PORT_EX(SOWFunc_Fan, 0, ALL_REGISTERS) { MapFunctions(gb).fan(); }
PORT_EX(SOWFunc_Earthquake, 0, ALL_REGISTERS) { MapFunctions(gb).south_earthquake(); }
PORT_EX(SOWFunc_GreenMusicBox, 0, ALL_REGISTERS) { MapFunctions(gb).green_music_box(); }
PORT_EX(EOWFunc_Explosives, 0, ALL_REGISTERS) { MapFunctions(gb).explosives(); }
PORT_EX(SOWFunc_FullMoon, 0, ALL_REGISTERS) { MapFunctions(gb).full_moon(); }
PORT_EX(SOWFunc_SendSeeds, 0, ALL_REGISTERS) { MapFunctions(gb).send_seeds(); }
PORT_EX(EOWFunc_FreezeSea, 0, ALL_REGISTERS) { MapFunctions(gb).freeze_sea(); }
PORT_EX(EOWFunc_Earthquake, 0, ALL_REGISTERS) { MapFunctions(gb).east_earthquake(); }
PORT_EX(EOWFunc_BurnVines, 0, ALL_REGISTERS) { MapFunctions(gb).burn_vines(); }
PORT_EX(EOWFunc_ShowWarpedVoid, 0, ALL_REGISTERS) { MapFunctions(gb).show_warped_void(); }
PORT_EX(EOWFunc_RaisePipe, 0, ALL_REGISTERS) { MapFunctions(gb).raise_pipe(); }
PORT_EX(EOWFunc_Daytime, 0, ALL_REGISTERS) { MapFunctions(gb).daytime(); }
PORT_EX(EOWFunc_FormCastle, 0, ALL_REGISTERS) { MapFunctions(gb).form_castle(); }
PORT_EX(EOWFunc_VulcanoEruption, 0, ALL_REGISTERS) { MapFunctions(gb).east_volcano(); }
PORT_EX(NOWFunc_BottomBar, 0, ALL_REGISTERS) { MapFunctions(gb).north_bottom_bar(); }
PORT_EX(NOWFunc_DayNightSpell, 0, ALL_REGISTERS) { MapFunctions(gb).day_night_spell(); }
PORT_EX(NOWFunc_Prologue, 0, ALL_REGISTERS) { MapFunctions(gb).prologue(); }

// Only the map functions above run these; hooked for the fuzzer.
PORT_EX(Func_b71fc, 0, ALL_REGISTERS) { MapFunctions(gb).shake(); }
PORT_EX(Func_b6055, 0, ALL_REGISTERS) { MapFunctions(gb).rumble(); }
PORT_EX(_DoOWFunction, 0, ALL_REGISTERS) { MapFunctions(gb).run(); }

// Only run by the scenes above.
PORT_COVERED(NorthOWFunctions);
PORT_COVERED(WestOWFunctions);
PORT_COVERED(SouthOWFunctions);
PORT_COVERED(EastOWFunctions);
PORT_COVERED(AdvanceOWFunc);
PORT_COVERED(WaitOWFunc);
PORT_COVERED(Func_b5849);
PORT_COVERED(EndOWFunc);
PORT_COVERED(WaitOWObjState);
PORT_COVERED(WaitOWObjDisappear);
PORT_COVERED(GetSceneFallingYOffset);
PORT_COVERED(LoadOWSceneLevelName);
PORT_COVERED(WaitOWSceneLevelNameFadeIn);
PORT_COVERED(WaitOWScene16Frames);
PORT_COVERED(Func_b5868);
PORT_COVERED(Func_b587d);
PORT_COVERED(Func_b588d);
PORT_COVERED(Func_b69a6);
