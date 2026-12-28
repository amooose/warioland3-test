// Per-frame traces: the whole machine state, hashed region by region once
// per game frame (each pass through the main loop), from the pure asm run
// of an input script. Checking a trace replays the same script with the
// native routines on and compares every frame, which tests the port as a
// whole rather than one routine at a time.
#ifndef TRACE_H
#define TRACE_H

#include "gb.h"
#include "input.h"

// Replay `input` in the pure interpreter until end_frame and write the
// trace to path.
bool trace_write(GB *gb, const InputScript *input, int end_frame, const char *path);

// Replay `input` with the native routines on, feeding each game frame the
// buttons the trace recorded for it, and compare every frame against the
// trace at path. At the first mismatch, rerun the asm to that frame and
// print the bytes that differ. Returns true if every frame matched. With
// profile_path, also write there what the interpreter still ran (asm the
// native routines don't cover yet), by label.
bool trace_check(GB *gb, const InputScript *input, const char *path, const char *profile_path);
// --screen-diffs: when the trace matches, rerun the asm for the frames whose
// screen alone differs and write dir/<game frame>.png (the asm's screen,
// then the port's) and dir/report.txt (the rows and pixels that differ)
void trace_screen_diffs(const char *dir);
// --romx-report: gb->romx_reads by label
bool write_romx_report(const GB *gb, const char *path);

#endif
