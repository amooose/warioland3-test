// The tests' entry points into level/load_objects.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/load_objects.cpp"
#include "hook.hpp"

using wl3::level::ObjectLoader;

// No caller reads a register these leave
PORT_EX(SpawnObject, 0, ALL_REGISTERS) { ObjectLoader(gb).spawn(gb->cpu.c, REG_DE(gb)); }
PORT_EX(CreateObject_GotPos, 0, ALL_REGISTERS) 
{
	const wl3::ObjectSlot object(gb, static_cast<uint16_t>(REG_HL(gb) - (OBJ_X_POS + 1)));
	if (object.addr() % OBJ_STRUCT_LENGTH) // no slot's
		gb->test.unrealistic = true;
	object.x().hi() = gb->cpu.a;
	ObjectLoader(gb).fill_in(object, REG_BC(gb));
}
PORT_EX(_CreateObjectFromCurObjPos, 0, ALL_REGISTERS) { ObjectLoader(gb).create_here(REG_BC(gb)); }
PORT_EX(_CreateObjectAtRelativePos, 0, ALL_REGISTERS) { ObjectLoader(gb).create_nearby(REG_BC(gb)); }
PORT_EX(DespawnAllObjects, 0, ALL_REGISTERS) { ObjectLoader(gb).despawn_all(); }
PORT_EX(LoadHiddenFigureData, 0, ALL_REGISTERS) { ObjectLoader(gb).load_hidden_figure(); }
PORT_EX(LoadObjectGroupData, 0, ALL_REGISTERS) { ObjectLoader(gb).load_group(); }
