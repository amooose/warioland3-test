// Running code by address: the CPU, which the tests run the original
// routines on. Only in the development build; the game doesn't use it.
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
// Call the routine at addr (in the currently mapped bank) and run it to
// completion, through hooks or the interpreter. Used by native code to call
// routines that may or may not have been ported yet.
void gb_call(GB *gb, uint16_t addr);
// Runs the native routine at addr straight from native code, if it has one
// that returns (not HOOK_MANUAL_RET): no CPU dispatch, return address or
// stack, as a direct call. False if there's none (then use gb_call_ret).
// a call by address into code with no native routine: it runs from the bank
// mapped, so with bank mapped for it
void gb_call_asm_in(GB *gb, uint8_t bank, uint16_t addr);
bool gb_call_native(GB *gb, uint16_t addr);
// The same for the routine at bank:addr, found and run whatever bank is
// mapped (no bank switch): native code that knows its callee's bank
bool gb_call_native_in(GB *gb, int bank, uint16_t addr);
// The asm's jp addr at the end of a routine, from a hook that returns
// normally: what runs there returns for it. A ROM routine with a native
// routine that returns, or RAM code ram_tail_jump knows, runs directly;
// anything else runs on the CPU at this sp until its ret pops the hook's
// return address, which the hook's own return then pops again (sp is put
// back; nothing is written). No stack is used that the asm doesn't.
void gb_tail_jump(GB *gb, uint16_t addr);
// gb_call, but pushing ret as the return address, as the asm's own call
// would: for callees that may look at the stack. ret is where the asm's call
// instruction returns to; it is never executed here.
void gb_call_ret(GB *gb, uint16_t addr, uint16_t ret);
// The same, for a callee that may pop past the call's frame and return to
// the caller's caller (as the game's block functions are free to): then it
// returns false, with PC and SP where the code left them, and the native
// caller (a PORT_JUMP) must return straight away.
bool gb_call_ret_unwind(GB *gb, uint16_t addr, uint16_t ret);

// Debugging: dump recently executed instructions, stop-and-dump at an address.
void cpu_dump_history(GB *gb, int n);
void cpu_set_breakpoint(int bank, uint16_t addr);

#ifdef __cplusplus
}
#endif

#endif
