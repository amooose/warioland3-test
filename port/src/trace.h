// Per-frame traces: the whole machine state, hashed region by region once
// per game frame (each pass through the main loop), from the pure asm run
// of an input script. Checking a trace replays the same script with
// the game and compares every frame.
#ifndef TRACE_H
#define TRACE_H

#include "gb.h"
#include "input.h"

// Replay `input` in the pure interpreter until end_frame and write the
// trace to path.
bool trace_write(GB *gb, const InputScript *input, int end_frame, const char *path);

// Replay `input` with the game, feeding each game frame the
// buttons the trace recorded for it, and compare every frame against the
// trace at path. At the first mismatch, rerun the asm to that frame and
// print the bytes that differ. Returns true if every frame matched.
bool trace_check(GB *gb, const InputScript *input, const char *path);
// --screen-diffs: when the trace matches, rerun the asm for the frames whose
// screen alone differs and write dir/<game frame>.png (the asm's screen,
// then the port's) and dir/report.txt (the rows and pixels that differ)
void trace_screen_diffs(const char *dir);
#endif
