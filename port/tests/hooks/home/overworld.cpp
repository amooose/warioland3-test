// The tests' entry points into home/overworld.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/overworld.cpp"
#include "flags.hpp"
#include "hook.hpp"

using namespace wl3::home;
namespace flags = wl3::flags;
using wl3::Memory;
using wl3::Word;
using wl3::Byte;

// a = the treasure: a = TRUE and carry if collected, else z. Leaves hl at
// its byte, d = its bit and e = 1 or $10 (bit 2's nybble)
PORT(IsTreasureCollected)
{
	CPU &cpu = gb->cpu;
	uint8_t treasure = cpu.a;
	uint16_t at = static_cast<uint16_t>(wTreasuresCollected + (treasure >> 3));
	cpu.e = (treasure & 4) ? 0x10 : 1;
	cpu.d = static_cast<uint8_t>(cpu.e << (treasure & 3));
	SET_HL(gb, at);
	bool collected = is_treasure_collected(gb, treasure);
	cpu.a = collected ? TRUE : 0;
	cpu.f = collected ? FLAG_C : (FLAG_Z | FLAG_H); // scf, or and's
}

// hl += a * 2: de = a * 2, a = its carry, f as add hl, de's (z from adc)
static void add_offset(GB *gb, uint8_t index)
{
	CPU &cpu = gb->cpu;
	uint16_t offset = static_cast<uint16_t>(index * 2);
	uint16_t hl = REG_HL(gb);
	unsigned sum = hl + offset;
	SET_DE(gb, offset);
	cpu.a = static_cast<uint8_t>(offset >> 8);
	cpu.f = static_cast<uint8_t>(flags::z(cpu.a) | ((hl & 0xfff) + offset > 0xfff ? FLAG_H : 0)
		| (sum > 0xffff ? FLAG_C : 0));
	SET_HL(gb, sum);
}

PORT(AddOffsetInPointerTable) { add_offset(gb, gb->cpu.a); }

// ld a, [hli] / ld h, [hl] / ld l, a (or to de)
PORT(GetPointerFromTableHL)
{
	add_offset(gb, gb->cpu.a);
	uint16_t ptr = Word(gb, REG_HL(gb));
	gb->cpu.a = static_cast<uint8_t>(ptr);
	SET_HL(gb, ptr);
}

PORT(GetPointerFromTableDE)
{
	add_offset(gb, gb->cpu.a);
	uint16_t entry = REG_HL(gb);
	uint16_t ptr = Word(gb, entry);
	gb->cpu.a = static_cast<uint8_t>(ptr);
	SET_DE(gb, ptr);
	SET_HL(gb, entry + 1);
}

PORT(GetCthWordFromAthTable)
{
	add_offset(gb, gb->cpu.a);
	SET_HL(gb, static_cast<uint16_t>(Word(gb, REG_HL(gb))));
	add_offset(gb, gb->cpu.c);
}

PORT(GetByteFromPointerInHL)
{
	uint16_t ptr = Word(gb, REG_HL(gb));
	SET_HL(gb, ptr);
	gb->cpu.a = Memory(gb)[ptr];
}

// hl = y, x: hl = their tile; b, c = the row's offset, a = h, f as the
// add of h
PORT(GetOWCoordInTilemap)
{
	uint16_t pos = REG_HL(gb);
	Memory mem(gb);
	const wl3::state::Map map(gb);
	uint8_t y = mem[pos] & 0xf8;
	ow_map_tile(gb, mem[pos], mem[static_cast<uint16_t>(pos + 1)]);
	uint16_t tile = map.tilemap_ptr();
	uint8_t rows = static_cast<uint8_t>(y << 2 | y >> 6);
	CPU &cpu = gb->cpu;
	cpu.b = rows & 0x0f;
	cpu.c = rows & 0xf0;
	SET_HL(gb, tile);
	cpu.a = static_cast<uint8_t>(tile >> 8);
	cpu.f = flags::add(cpu.b, static_cast<uint8_t>(wTilemap >> 8));
}

// b = the map side, d = the level's index in it
PORT(LoadLevelName)
{
	CPU &cpu = gb->cpu;
	uint16_t src = load_level_name(gb, cpu.b, cpu.d);
	cpu.b = static_cast<uint8_t>(cpu.b << 4 | cpu.b >> 4);
	cpu.c = 0;
	cpu.d = static_cast<uint8_t>(cpu.d * 2);
	cpu.e = 0;
	SET_HL(gb, src);
	cpu.a = 32 - 1;
	cpu.f = FLAG_Z; // xor a
}

// a = the value for [bc]; if [hl] is $80, also clears [bc | 7]
PORT(Func_3c29)
{
	CPU &cpu = gb->cpu;
	Memory mem(gb);
	mem[REG_BC(gb)] = cpu.a;
	cpu.a = mem[REG_HL(gb)];
	cpu.f = flags::cp(cpu.a, 0x80);
	if (cpu.a != 0x80)
		return;
	cpu.c |= 0x07;
	cpu.a = 0;
	cpu.f = FLAG_Z; // xor a
	mem[REG_BC(gb)] = 0;
}

// hl = struct, de = table of (y, x) offsets: adds the y offset of the
// counter's entry (the counter at [hl | 7]) to [hl]; bc = the x, a = it,
// de = the offsets, hl = the next entry, f as inc c's
PORT(Func_3c35)
{
	CPU &cpu = gb->cpu;
	Memory mem(gb);
	uint16_t obj = REG_HL(gb);
	Byte counter = mem[static_cast<uint16_t>(obj | 7)];
	uint8_t step = counter;
	counter = static_cast<uint8_t>(step + 1);
	uint16_t entry = static_cast<uint16_t>(REG_DE(gb) + step * 2);
	cpu.d = mem[entry];
	cpu.e = mem[entry + 1];
	SET_HL(gb, entry + 2);
	uint8_t y = mem[obj];
	mem[obj] = static_cast<uint8_t>(y + cpu.d);
	cpu.b = static_cast<uint8_t>(obj >> 8);
	cpu.f = flags::inc(flags::add(y, cpu.d), static_cast<uint8_t>(obj));
	cpu.c = static_cast<uint8_t>(obj + 1);
	cpu.a = mem[REG_BC(gb)];
}

PORT(Func_3c03)
{
	start_hdma(gb, static_cast<uint8_t>(gb->rom_bank));
	CPU &cpu = gb->cpu;
	SET_HL(gb, w2d0b5 + 5);
	cpu.c = static_cast<uint8_t>(rVDMA_SRC_HIGH + 4);
	cpu.a = 0;
	cpu.f = FLAG_Z; // xor a
}

// hl = tilemap, b = its bank: leaves CopyHLToDE_BC's hl, de and bc, and
// pop af's a and f (the bank it came from, the entry flags)
PORT(LoadFarBGMap)
{
	uint8_t rom = wl3::state::Game(gb).rom_bank();
	uint16_t src = REG_HL(gb);
	load_far_bg_map(gb, gb->cpu.b, src);
	SET_HL(gb, src + 18 * TILEMAP_WIDTH);
	SET_DE(gb, v0BGMap0 + 18 * TILEMAP_WIDTH);
	SET_BC(gb, 0);
	gb->cpu.a = rom;
}

// hl = pal config: a = the last byte, b = 0, c = the data register, f as
// the last dec b's (carry clear from the xor a)
PORT(ApplyPalConfig)
{
	PalConfigEnd end = apply_pal_config(gb, wl3::PalConfig(gb, REG_HL(gb)));
	CPU &cpu = gb->cpu;
	SET_HL(gb, end.src);
	cpu.b = 0;
	cpu.c = end.data_reg;
	cpu.a = end.last;
	cpu.f = FLAG_Z | FLAG_N;
}

// hl = OW obj, de = relative positions: z when the movement has finished
// (Func_3c35, then Func_3c29's registers)
static void ow_movement(GB *gb, bool mirrored)
{
	uint16_t obj = REG_HL(gb);
	if (obj & 7) // no object's
		gb->test.unrealistic = true;
	OWMovement end = apply_ow_movement(gb, wl3::SceneObject(gb, obj), REG_DE(gb), mirrored);
	CPU &cpu = gb->cpu;
	SET_BC(gb, end.finished ? obj | 7 : obj + 1);
	cpu.d = end.dy;
	cpu.e = end.dx;
	SET_HL(gb, end.entry);
	cpu.a = end.finished ? 0 : end.next;
	cpu.f = end.finished ? static_cast<uint8_t>(FLAG_Z) : flags::cp(end.next, 0x80);
}

PORT(ApplyOWMovement_Mirrored) { ow_movement(gb, true); }
PORT(ApplyOWMovement) { ow_movement(gb, false); }

// clears w2d0c0's $10 bytes, leaving WriteAToHL_BCTimes's registers
PORT(Func_3c76)
{
	CPU &cpu = gb->cpu;
	cpu.a = 0;
	cpu.f = FLAG_Z; // xor a
	SET_HL(gb, w2d0c0);
	SET_BC(gb, 0x10);
	gb_call(gb, ADDR_WriteAToHL_BCTimes);
}
