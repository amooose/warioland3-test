// Movement by the objects' own tables: distances for each frame, along y
// (wCurObjVar3 is the place in it) or x (wCurObjVar2). A table ends in $80:
// its last distance goes on, or it starts over.
#include "shared_states.hpp"
#include "../collisions.hpp"

namespace wl3::level {

uint8_t SharedStates::next_distance(Byte index, uint16_t table, bool loop)
{
	const uint16_t page = table & 0xff00;
	const uint8_t at = static_cast<uint8_t>(index + table);
	uint8_t distance = table_byte(static_cast<uint16_t>(page | at));
	if (distance == TABLE_END) {
		if (!loop)
			return table_byte(static_cast<uint16_t>(page | static_cast<uint8_t>(at - 1)));
		index = 0;
		distance = table_byte(table);
	}
	index = index + 1;
	return distance;
}

void SharedStates::move_y_by(uint16_t table, bool loop) { move_y(next_distance(var3(), table, loop)); }

void SharedStates::move_x_by(uint16_t table, bool loop)
{
	const uint8_t distance = next_distance(var2(), table, loop);
	x() = static_cast<uint16_t>(x() + static_cast<int8_t>(distance));
}

// A platform takes Wario along
void SharedStates::move_platform_y_by(uint16_t table)
{
	const uint8_t distance = next_distance(var3(), table, false);
	move_y(distance);
	if (!(flags() & OBJFLAG_STEPPED))
		return;
	flags() &= ~OBJFLAG_STEPPED;
	home::move_wario_y(gb_, distance);
	routines_.in_bank(BANK_Func_19720, ADDR_Func_19720, [&] { follow_ground(gb_); });
}

// Steps of a number of frames (wCurObjVar1 counts them), dy and dx, from
// wCurObjVar2 / 3 on; after a 0 they start over
void SharedStates::move_by_steps(uint16_t start)
{
	var1() = var1() - 1;
	if (var1())
		return;
	uint16_t at = static_cast<uint16_t>(var3() << 8 | var2());
	if (!table_byte(at))
		at = start;
	const Step step{table_byte(at), table_byte(static_cast<uint16_t>(at + 1)),
		table_byte(static_cast<uint16_t>(at + 2))};
	at = static_cast<uint16_t>(at + 3);
	var1() = step.frames;
	var2() = static_cast<uint8_t>(at);
	var3() = static_cast<uint8_t>(at >> 8);
	move_y(step.dy);
	x() = static_cast<uint16_t>(x() + static_cast<int8_t>(step.dx));
}

void apply_obj_movement(GB *gb, bool x, uint16_t table, bool loop)
{
	if (x)
		SharedStates(gb).move_x_by(table, loop);
	else
		SharedStates(gb).move_y_by(table, loop);
}

void apply_obj_set_movement(GB *gb, uint16_t start) { SharedStates(gb).move_by_steps(start); }
void move_platform_y(GB *gb, uint16_t table) { SharedStates(gb).move_platform_y_by(table); }

} // namespace wl3::level
