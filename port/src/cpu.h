// The CPU, which the tests run the original's code on. Only in the development build; the game doesn't use it.
#ifndef CPU_H
#define CPU_H

#include "gb.h"

#ifdef __cplusplus
extern "C" {
#endif

// Execute one instruction (or service an interrupt). Returns T-cycles used.
int cpu_step(GB *gb);
// Runs one instruction of the original code at PC (interp.c); returns its
// cycles.
int interp_exec(GB *gb);
// Debugging: dump recently executed instructions, stop-and-dump at an address.
void cpu_dump_history(GB *gb, int n);
void cpu_set_breakpoint(int bank, uint16_t addr);

#ifdef __cplusplus
}
#endif

#endif
