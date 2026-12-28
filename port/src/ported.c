// Runtime support for hand-ported routines.
#include "ported.h"

#include <stdio.h>
#include <stdlib.h>

void gb_map_rom_bank(GB *gb, uint8_t bank)
{
	wr8(gb, wROMBank, bank);
	gb_write(gb, 0x2100, bank); // rROMB0 + $100, as home's bankswitch
}

void gb_call_asm_in(GB *gb, uint8_t bank, uint16_t addr)
{
	uint8_t back = rd8(gb, wROMBank);
	if (addr >= 0x4000 && addr < 0x8000)
		gb_map_rom_bank(gb, bank);
	gb_call(gb, addr);
	if (addr >= 0x4000 && addr < 0x8000)
		gb_map_rom_bank(gb, back);
}

void gb_mapped_read_in_play(const GB *gb, uint16_t addr)
{
	static int reported;
	if (gb->test.active || reported >= 10)
		return;
	reported++;
	fprintf(stderr, "port: a ROM read at %04x through the bank mapped (pc %04x, frame %llu)\n", addr, gb->cpu.pc,
		(unsigned long long)gb->frame_count);
}

void port_register(const PortInfo *info)
{
	hook_register(info->name, info->fn, info->flags, info->clobbers);
}

// A plain call or jump into a ROMX routine only works if its bank is
// mapped. Under test, a fuzzed state can get there with any bank mapped (the
// asm would run whatever the bank holds): the check is unrealistic, and the
// call is skipped. Returns false then.
static bool check_bank(GB *gb, int bank, uint16_t addr)
{
	if (addr < 0x4000 || addr >= 0x8000 || gb->rom_bank == bank)
		return true;
	gb->test.unrealistic = true;
	return false;
}

void port_call(GB *gb, int bank, uint16_t addr, const char *name)
{
	// in play, a native callee runs straight from its bank
	(void)name;
	if (gb_switches_banks(gb)) {
		if (check_bank(gb, bank, addr))
			gb_call(gb, addr);
	} else if (!gb_call_native_in(gb, bank, addr)) {
		gb_call_asm_in(gb, (uint8_t)bank, addr);
	}
}

void port_jump(GB *gb, int bank, uint16_t addr, const char *name)
{
	(void)name;
	if (gb_switches_banks(gb))
		check_bank(gb, bank, addr);
	else if (addr >= 0x4000 && addr < 0x8000)
		gb_map_rom_bank(gb, (uint8_t)bank); // the CPU goes on there
	gb->cpu.pc = addr;
}

static void hcall_ret(GB *gb, uint16_t addr, uint16_t ret)
{
	// Same as the hcall macro: ld a, LOW / ldh / ld a, HIGH / ldh /
	// call hCallFunc
	wr8(gb, hCallFuncPointer, (uint8_t)addr);
	gb->cpu.a = (uint8_t)(addr >> 8);
	wr8(gb, hCallFuncPointer + 1, gb->cpu.a);
	uint8_t entry_bank = rd8(gb, wROMBank);
	// In play, a native callee runs straight from its bank and address, no
	// bank switched: hCallFunc's effects but the bank's (the callee gets a
	// = the bank; after, a = the entry bank and f as at the call, from its
	// push af / pop af)
	if (!ret && !gb_switches_banks(gb)) {
		uint8_t bank = rd8(gb, hCallFuncBank), f = gb->cpu.f, a = gb->cpu.a;
		gb->cpu.a = bank;
		if (gb_call_native_in(gb, bank, addr)) {
			gb->cpu.a = entry_bank;
			gb->cpu.f = f;
			return;
		}
		gb->cpu.a = a;
	}
	if (ret)
		gb_call_ret(gb, hCallFunc, ret);
	else
		gb_call(gb, hCallFunc);
	// hCallFunc always maps the entry bank back before it returns. Coming
	// back with another bank mapped means the callee unwound hCallFunc's
	// own frame (a fuzzed jump table landing mid-routine on a pop), so the
	// asm caller goes on to run code from the wrong bank, which C code
	// can't follow.
	if (gb->test.active && gb->rom_bank != entry_bank)
		gb->test.unrealistic = true;
}

void port_hcall(GB *gb, uint16_t addr)
{
	hcall_ret(gb, addr, 0);
}

void port_farcall(GB *gb, int bank, uint16_t addr)
{
	port_farcall_ret(gb, bank, addr, 0);
}

void port_farcall_ret(GB *gb, int bank, uint16_t addr, uint16_t ret)
{
	// Same as the farcall macro: ld a, BANK / ldh [hCallFuncBank], a / hcall
	wr8(gb, hCallFuncBank, (uint8_t)bank);
	hcall_ret(gb, addr, ret);
}
