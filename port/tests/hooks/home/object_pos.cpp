// The tests' entry points into home/object_pos.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/home/object_pos.cpp"
#include "hook.hpp"

using namespace wl3::home;

// The hooks leave the registers the asm leaves, but for a and f (live.py:
// no caller reads them)

// hl = the position (hPos): h = the row, l = the column, b = the parity;
// c = the row, d = the x position's high byte
PORT_EX(Func_cc0, 0, R_A | R_F)
{
	uint16_t pos = REG_HL(gb);
	ObjMapBlock block = obj_map_block(gb, wl3::position_at(gb, pos));
	gb->cpu.d = wl3::Memory(gb)[static_cast<uint16_t>(pos + 2)];
	gb->cpu.c = block.row;
	gb->cpu.h = block.row;
	gb->cpu.l = block.col;
	gb->cpu.b = block.parity;
}
// h, l, b = the block (kept); d = the x offset in the block
PORT_EX(Func_cf8, 0, R_A | R_F)
{
	ObjMapBlock block{gb->cpu.h, gb->cpu.l, gb->cpu.b};
	obj_map_block_to_hpos(gb, block);
	gb->cpu.d = static_cast<uint8_t>((block.parity ^ 1) * 16 + 8);
}
// h, l = the level block: d = h - $a0, e = l, b = the parity
PORT_EX(Func_d3e, 0, R_A | R_F)
{
	uint8_t h = gb->cpu.h, l = gb->cpu.l;
	gb->cpu.b = level_block_to_hpos(gb, h, l);
	gb->cpu.d = static_cast<uint8_t>(h - 0xa0);
	gb->cpu.e = l;
}
PORT_EX(Func_d81, 0, R_A | R_F) { gb->cpu.l = level_col(gb->cpu.l, gb->cpu.b); }
PORT_EX(Func_d8c, 0, R_A | R_F)
{
	ObjMapBlock block = obj_map_col(gb, gb->cpu.h, gb->cpu.l);
	gb->cpu.l = block.col;
	gb->cpu.b = block.parity;
}
