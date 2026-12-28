// The game (src/native), as the frontend runs it.
#ifndef GAME_H
#define GAME_H

#include "gb.h"

#ifdef __cplusplus
extern "C" {
#endif

// Whether the game can go on from the machine as it is: at power-on, or in a
// state saved between two of its frames. (The development build also saves
// states in the middle of the original's code.)
bool game_can_play(const GB *gb);
// Plays it, from there. Doesn't return: gb->frame_cb is called every frame,
// and gb->loop_cb between the game's.
void game_play(GB *gb);

#ifdef __cplusplus
}
#endif

#endif
