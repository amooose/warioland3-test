// The tests' entry points into title/title.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/title/title.cpp"
#include "hook.hpp"

using wl3::title::Title;

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(TitleStateTable, 0, ALL_REGISTERS) { wl3::title::run_title(gb); }

// These end in xor a (a = 0, only Z set); Func_4628 leaves hl at wDayNight.
PORT(StartOverworldState)
{
	Title(gb).start_overworld();
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z;
}

PORT(StartOverworldStateAndNewGameParam)
{
	Title(gb).start_overworld_new_game();
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z;
}

PORT(Func_4628)
{
	Title(gb).return_from_action_help();
	gb->cpu.a = 0;
	gb->cpu.f = FLAG_Z;
	SET_HL(gb, wDayNight);
}

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(StartTitleScreen);
PORT_COVERED(IntroSequencePhase1);
PORT_COVERED(IntroSequencePhase2);
PORT_COVERED(IntroSequencePhase3);
PORT_COVERED(EndIntroSequence);
PORT_COVERED(InitIntroSequence);
PORT_COVERED(ScrollIntroBackgroundLayers);
PORT_COVERED(FinishIntroBackgroundScroll);
PORT_COVERED(Func_4d45);
PORT_COVERED(LoadTitleScreenPals);
PORT_COVERED(LoadTitleScreenTiles);
PORT_COVERED(LoadTitleScreenTileMap);
PORT_COVERED(LoadTimeAttackDescriptionPals);
PORT_COVERED(LoadTimeAttackDescriptionTiles);
PORT_COVERED(LoadTimeAttackText);
PORT_COVERED(LoadIntroSprite);
PORT_COVERED(LoadStartMenuSprite);
PORT_COVERED(PlayIntroSFXPlane2);
PORT_COVERED(PlayIntroSFXPlane3);
PORT_COVERED(PlayIntroSFXPlane_Close);
PORT_COVERED(PlayIntroSFXPlane_Far);
PORT_COVERED(StartMenu);
PORT_COVERED(HandleStartMenuSelection);
PORT_COVERED(InitTimeAttackDescription);
PORT_COVERED(TimeAttackDescription);
PORT_COVERED(VBlank_Title);
