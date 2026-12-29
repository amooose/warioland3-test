// The disassembly's labels, built into the development build (generated
// sym_table.c, see tools/gen.c).
#ifndef WL3_SYMTAB_H
#define WL3_SYMTAB_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
	const char *name;
	uint8_t bank;
	uint16_t addr;
} SymEntry;

extern const SymEntry wl3_syms[];
extern const int wl3_nsyms;

// Returns false if the symbol is unknown.
bool sym_lookup(const char *name, int *bank, uint16_t *addr);
// Name of the label at or before an address (for debugging); NULL if none.
const char *sym_name_at(int bank, uint16_t addr);

#endif
