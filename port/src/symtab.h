// The disassembly's labels, built into the development build (generated
// sym_table.c, see tools/gen.c).
#ifndef WL3_SYMTAB_H
#define WL3_SYMTAB_H

#include <stdint.h>

typedef struct {
	const char *name;
	uint8_t bank;
	uint16_t addr;
} SymEntry;

extern const SymEntry wl3_syms[];
extern const int wl3_nsyms;

#endif
