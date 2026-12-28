// The tests' entry points into pause/pause.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/pause/pause.cpp"
#include "hook.hpp"

using wl3::pause::PauseMenu;

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(PauseMenuStateTable, 0, ALL_REGISTERS) { wl3::pause::run_pause_menu(gb); }

// Action Help's state table calls it (push_wram BANK("GFX RAM") around
// _ReturnToPauseMenuFromActionHelp) and uses no register after it.
PORT_EX(ReturnToPauseMenuFromActionHelp, 0, ALL_REGISTERS)
{
	wl3::pause::return_from_action_help(gb);
}

// hl = the object; farcalled from the musical coins screen too, which uses
// no register after it.
PORT_EX(LoadPauseMenuSprite, 0, ALL_REGISTERS)
{
	PauseMenu(gb).draw(wl3::MenuObject(gb, REG_HL(gb)));
}

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(_PauseMenuStateTable);
PORT_COVERED(_ReturnToPauseMenuFromActionHelp);
PORT_COVERED(InitPauseMenu);
PORT_COVERED(InitPauseMenu_SkipBackupVRAM);
PORT_COVERED(UpdatePauseMenu);
PORT_COVERED(ExitPauseMenu);
PORT_COVERED(PrintNumberMusicCoins);
PORT_COVERED(HandlePauseMenuInput);
PORT_COVERED(LoadPauseMenuPals);
PORT_COVERED(LoadPauseMenuGfx);
PORT_COVERED(Func_1f403f);
