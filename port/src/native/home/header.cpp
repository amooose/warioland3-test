// The interrupts, as the CPU takes them (src/home/header.asm): the game
// uses V-Blank's, whose work is vblank.cpp's. (In play the game's loop calls
// it, start.cpp; these are for the tests.)
#include "system.hpp"
#include "vblank.hpp"

// rst $28: jumps to entry a of the table that follows the rst
PORT_EX(JumpTable, HOOK_MANUAL_RET, 0)
{
	const uint8_t doubled = static_cast<uint8_t>(gb->cpu.a * 2);
	const uint16_t table = gb_pop16(gb);
	const uint16_t entry = static_cast<uint16_t>(table + doubled);
	const wl3::Memory mem(gb);
	SET_DE(gb, doubled);
	SET_HL(gb, mem.word(entry));
	gb->cpu.a = gb->cpu.l;
	// add hl, de, keeping add a, a's z
	gb->cpu.f = static_cast<uint8_t>((doubled ? 0 : FLAG_Z) | ((table & 0x0fff) + doubled > 0x0fff ? FLAG_H : 0)
		| (table + doubled > 0xffff ? FLAG_C : 0));
	JUMP_TO(REG_HL(gb));
}

// Keeps every register, then reti
PORT_EX(VBlank, HOOK_MANUAL_RET, 0)
{
	const CPU before = gb->cpu;
	wl3::home::vblank_interrupt(gb);
	gb->cpu.a = before.a;
	gb->cpu.f = before.f;
	SET_BC(gb, before.b << 8 | before.c);
	SET_DE(gb, before.d << 8 | before.e);
	SET_HL(gb, before.h << 8 | before.l);
	JUMP_TO(gb_pop16(gb));
	gb->cpu.ime = true;
}

// Where the boot ROM hands over: nop / jp Start
PORT_EX(EntryPoint, HOOK_MANUAL_RET, 0)
{
	wl3::home::start(gb);
	JUMP_TO(ADDR_InitWithoutDemoPowerUpReset__GameLoop);
}

// The interrupt vectors
static void reti(GB *gb)
{
	JUMP_TO(gb_pop16(gb));
	gb->cpu.ime = true;
}

PORT_EX(VBlankVector, HOOK_MANUAL_RET, 0) { JUMP_TO(ADDR_VBlank); }
PORT_EX(LCDVector, HOOK_MANUAL_RET, 0) { JUMP_TO(wLCDFunc); }
PORT_EX(TimerVector, HOOK_MANUAL_RET, 0) { reti(gb); }
PORT_EX(SerialVector, HOOK_MANUAL_RET, 0) { reti(gb); }
PORT_EX(JoypadVector, HOOK_MANUAL_RET, 0) { reti(gb); }
