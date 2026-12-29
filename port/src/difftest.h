#ifndef DIFFTEST_H
#define DIFFTEST_H

#include "gb.h"
#include "input.h"

// Play the game in the pure interpreter from its current state until
// end_frame (optionally with scripted input). Every time a routine that has a native
// hook is called, run both the original asm and the hook from that exact
// state and compare the resulting machine state. Returns true if every
// comparison matched.
bool difftest_run(GB *gb, const InputScript *input, int end_frame);

// Play the game in the pure interpreter until end_frame and write how many
// times each global ROM label was entered, one "<name> <count>" per line.
bool coverage_run(GB *gb, const InputScript *input, int end_frame, const char *out_path);

// --fuzz-aim (see difftest.c), and what the asm between aim_lo and aim_hi
// read, as in GB.test.read_log, and compared
void fuzz_set_aim(void);
extern uint16_t aim_lo, aim_hi;
extern uint32_t aim_reads[256];
extern int aim_nreads, aim_nvalues;
extern uint8_t aim_values[256];
void fuzz_configure(int variants, const char *only, int shard_i, int shard_n, bool verbose);
bool fuzz_run(GB *gb, const InputScript *input, int end_frame);

#endif
