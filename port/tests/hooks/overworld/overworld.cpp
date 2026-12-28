// The tests' entry points into overworld/overworld.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/overworld.cpp"
#include "hook.hpp"

using wl3::overworld::Overworld;

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(HandleOverworld, 0, ALL_REGISTERS) { wl3::overworld::run_overworld(gb); }

// Cutscenes jump back here when they end; their callers (the state table)
// use no register after it.
PORT_LOCAL_EX(InitOverworld, after_cutscene, 0, ALL_REGISTERS)
{
	Overworld(gb).after_cutscene();
}

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(OverworldStateTable);
PORT_COVERED(SelectLevel);
PORT_COVERED(InitOverworld);
PORT_COVERED(Func_804ec);
PORT_COVERED(InitOWScene);
PORT_COVERED(Func_80540);
PORT_COVERED(InitMapSide);
PORT_COVERED(Func_805d7);
PORT_COVERED(InitNorthMapSide);
PORT_COVERED(InitWestMapSide);
PORT_COVERED(InitSouthMapSide);
PORT_COVERED(InitEastMapSide);
PORT_COVERED(Func_8065e);
PORT_COVERED(InitMapSideForScene_North);
PORT_COVERED(InitMapSideForScene_West);
PORT_COVERED(InitMapSideForScene_South);
PORT_COVERED(InitMapSideForScene_East);
PORT_COVERED(Func_8086f);
PORT_COVERED(LoadBGMapsToWRAM);
PORT_COVERED(LoadOverworldCommonGfx);
PORT_COVERED(LoadOverworld1Gfx);
PORT_COVERED(LoadOverworld2Gfx);
PORT_COVERED(LoadOverworld5Gfx);
PORT_COVERED(LoadOverworld6Gfx);
PORT_COVERED(LoadOverworldArrowsGfx);
PORT_COVERED(LoadOverworldGlowGfx);
PORT_COVERED(LoadMapSidePals);
PORT_COVERED(LoadPalsForOWScene);
PORT_COVERED(Func_80ae7);
PORT_COVERED(Func_80af5);
PORT_COVERED(Func_80b1b);
PORT_COVERED(ClearOWWRAM);
PORT_COVERED(WriteBGMapFromWRAM);
PORT_COVERED(Func_80b54);
PORT_COVERED(LoadCloudAndSeaGfx);
PORT_COVERED(SetStoredTransitionParamAsReturnToMap);
PORT_COVERED(UpdateStoredTransitionParam);
PORT_COVERED(SetCompassSprite);
PORT_COVERED(LoadCompassSprite);
PORT_COVERED(SetOWWarioOAM);
PORT_COVERED(GolfBuilding);
PORT_COVERED(Func_80e55);
PORT_COVERED(InitEpilogue);
PORT_COVERED(Func_80e75);
PORT_COVERED(Func_80e85);
PORT_COVERED(_LoadMapSidePals);
PORT_COVERED(_LoadPalsForOWScene);

// The overworld states the state table runs (by HandleOverworld), and
// what they farcall.
PORT_COVERED(InitBestTimeList);
PORT_COVERED(BestTimeList);
PORT_COVERED(_InitBestTimeList);
PORT_COVERED(_BestTimeList);
PORT_COVERED(InitTempleScene);
PORT_COVERED(UpdateTempleScene);
PORT_COVERED(_InitTempleScene);
PORT_COVERED(_UpdateTempleScene);
PORT_COVERED(Func_80e33);
PORT_COVERED(UpdateCutscene);
PORT_COVERED(Func_80db1);
