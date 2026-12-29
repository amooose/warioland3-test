// Where the level's objects are placed: the object map, and the bit in the
// block map that says an object hasn't spawned.
//
// The object map is in SRAM with the block map, half as wide: a nybble a
// block, 1 to 14 for an entry in the room's object data, 15 for where
// Wario comes in. Objects spawn as their blocks scroll into view, and go
// back to their place when they despawn.
//
// An object remembers its block in OBJ_UNK_01 and OBJ_UNK_02: its column,
// and its row counted on through both SRAM banks.
#pragma once

#include "level_part.hpp"
#include "../home/object_pos.hpp"
#include "../data/named.hpp"

namespace wl3::level {

class ObjectMap : public LevelPart {
public:
	explicit ObjectMap(GB *gb) : LevelPart(gb, rom::SPAWN_ROW_EDGE_OBJECTS_BANK) {}

	// -- Spawning --
	void spawn_in_view(); // all round the screen, as a room starts
	void spawn_column(); // at wBlockPos, which has just scrolled into view
	void spawn_row();
	// Finds where Wario comes in, from wWarioSpawnPos on; leaves its
	// position in hPos
	void find_wario_spawn();

	// -- An object's block (row: the address of its OBJ_UNK_02) --
	void despawn(uint16_t at); // it can spawn again
	void set(uint16_t at, uint8_t id); // another object there, and spawns it
	void clear(uint16_t at);

private:
	enum : uint8_t { WARIO_SPAWN = 0x0f };
	enum { BLOCKS_IN_VIEW = 16, COLUMN_BLOCKS = 12, ROW_BLOCKS = 13 };

	// A block in the block map
	struct Place {
		uint8_t bank;
		uint16_t ptr;
	};

	static uint16_t address(home::ObjMapBlock block) { return static_cast<uint16_t>(block.row << 8 | block.col); }
	uint8_t object_at(home::ObjMapBlock block) const;
	void put_object_at(home::ObjMapBlock block, uint8_t object);
	home::ObjMapBlock map_block_at_hpos();
	static void next_across(home::ObjMapBlock &block);
	void next_row_of_view(home::ObjMapBlock &block);
	bool in_room(home::ObjMapBlock block) const;

	Place place_of(ObjectSlot object) const;
	home::ObjMapBlock map_block_of(ObjectSlot object); // and maps its SRAM bank
	void mark_unspawned(Place place);

	bool find_edge(uint16_t &block);
	void spawn_at(uint16_t block);
	void spawn(uint8_t object, uint16_t block);
};

} // namespace wl3::level
