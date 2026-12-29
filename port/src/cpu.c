// The CPU loop: services interrupts and halt, and runs the original's code
// (interp.c). Only in the development build.
#include "cpu.h"
#include "symtab.h"

#include <stdio.h>

#define PC (gb->cpu.pc)

// Execution history, for debugging crashes and --break.
#define HISTORY_LEN 256
static struct {
	uint16_t pc, sp;
	uint8_t bank, a;
} history[HISTORY_LEN];
static unsigned history_pos;

static int break_bank = -1;
static uint16_t break_addr;
static int break_count;

void cpu_set_breakpoint(int bank, uint16_t addr)
{
	break_bank = addr < 0x4000 ? 0 : bank;
	break_addr = addr;
}

void cpu_dump_history(GB *gb, int n)
{
	if (n > HISTORY_LEN)
		n = HISTORY_LEN;
	fprintf(stderr, "last %d instructions (oldest first):\n", n);
	for (int i = n; i > 0; i--) {
		unsigned idx = (history_pos - (unsigned)i) % HISTORY_LEN;
		uint16_t pc = history[idx].pc;
		int bank = pc < 0x4000 ? 0 : history[idx].bank;
		const char *name = sym_name_at(bank, pc);
		fprintf(stderr, "  %02x:%04x a=%02x sp=%04x  %s\n", bank, pc, history[idx].a, history[idx].sp,
			name ? name : "?");
	}
	(void)gb;
}

static int service_interrupts(GB *gb)
{
	uint8_t pending = gb->ie & gb->io[0x0f] & 0x1f;
	if (!pending)
		return 0;
	gb->cpu.halted = false;
	if (!gb->cpu.ime)
		return 0;
	int i = 0;
	while (!(pending & (1 << i)))
		i++;
	gb->io[0x0f] &= (uint8_t)~(1 << i);
	gb->cpu.ime = false;
	gb_push16(gb, PC);
	PC = (uint16_t)(0x40 + i * 8);
	return 20;
}

int cpu_step(GB *gb)
{
	int cycles = service_interrupts(gb);
	if (cycles)
		return cycles;
	if (gb->cpu.halted)
		return 4;
	if (gb->pc_cb)
		gb->pc_cb(gb, gb->rom_bank);
	unsigned idx = history_pos++ % HISTORY_LEN;
	history[idx].pc = PC;
	history[idx].sp = gb->cpu.sp;
	history[idx].bank = (uint8_t)gb->rom_bank;
	history[idx].a = gb->cpu.a;
	if (break_bank >= 0 && PC == break_addr && (PC >= 0x4000 ? gb->rom_bank : 0) == break_bank) {
		fprintf(stderr, "break #%d at frame %llu\n", ++break_count, (unsigned long long)gb->frame_count);
		cpu_dump_history(gb, HISTORY_LEN);
	}
	cycles = interp_exec(gb);
	// EI takes effect after the instruction following it.
	if (gb->cpu.ime_delay && --gb->cpu.ime_delay == 0)
		gb->cpu.ime = true;
	return cycles;
}
