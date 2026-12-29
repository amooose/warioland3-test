// The label lookups; see symtab.h.
#include "symtab.h"

#include <stddef.h>
#include <string.h>

bool sym_lookup(const char *name, int *bank, uint16_t *addr)
{
	for (int i = 0; i < wl3_nsyms; i++) {
		if (!strcmp(wl3_syms[i].name, name)) {
			*bank = wl3_syms[i].bank;
			*addr = wl3_syms[i].addr;
			return true;
		}
	}
	return false;
}

const char *sym_name_at(int bank, uint16_t addr)
{
	const SymEntry *best = NULL;
	for (int i = 0; i < wl3_nsyms; i++) {
		const SymEntry *s = &wl3_syms[i];
		bool same_region = addr < 0x4000 ? (s->addr < 0x4000) :
			(addr < 0x8000 ? (s->bank == bank && s->addr >= 0x4000 && s->addr < 0x8000) : (s->addr >= 0x8000));
		if (!same_region || s->addr > addr)
			continue;
		if (!best || s->addr > best->addr)
			best = s;
	}
	return best ? best->name : NULL;
}
