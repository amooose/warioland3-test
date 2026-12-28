// The tests' entry points into level/start_room.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/start_room.cpp"
#include "hook.hpp"

using wl3::level::RoomStart;

// No caller reads a register these leave
PORT_EX(StartRoom_FromTransition, 0, ALL_REGISTERS) { RoomStart(gb).from_transition(); }
PORT_EX(StartRoom_FromLevelStart, 0, ALL_REGISTERS) { RoomStart(gb).from_level_start(); }
PORT_EX(SetWarioPositionToSpawn, 0, ALL_REGISTERS) { RoomStart(gb).place_wario(); }
// hl = a position (big-endian y, then x)
PORT_EX(GetNextLevelRoomID, 0, ALL_REGISTERS)
{
	const wl3::Memory mem(gb);
	const uint16_t pos = REG_HL(gb);
	RoomStart(gb).set_room_id(mem[pos], mem[static_cast<uint16_t>(pos + 2)]);
}
