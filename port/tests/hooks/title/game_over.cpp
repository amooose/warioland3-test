// The tests' entry points into title/game_over.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/title/game_over.cpp"
#include "hook.hpp"

using wl3::title::GameOver;

// MainStateTable calls it, whose caller sets every register it uses after
PORT_EX(GameOverStateTable, 0, ALL_REGISTERS) { wl3::title::run_game_over(gb); }

// Farcalled from InitLevel only: there, hCallFunc's pop af gives back f,
// a is set next, and LevelStateTable clobbers b to l.
PORT_EX(LoadHiddenFigureGfx, 0, ALL_REGISTERS)
{
	GameOver(gb).load_hidden_figure_gfx();
}

// The routines implemented inside this module (they have no hooks).
PORT_COVERED(_GameOverStateTable);
PORT_COVERED(InitGameOverScreen);
PORT_COVERED(UpdateGameOverScreen);
PORT_COVERED(Func_db3e4);
PORT_COVERED(GameOverReset);
PORT_COVERED(LoadGameOverPals);
PORT_COVERED(LoadGameOverGfx);
PORT_COVERED(Func_db4cf);
PORT_COVERED(Func_db4e9);
