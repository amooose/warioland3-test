// Where the level's objects are placed (spawn_edge.asm, the first half of
// block_queue.asm, and a room's start in start_room.asm). See
// object_map.hpp.
#include "object_map.hpp"
#include "object.hpp"
#include "../home/level_map.hpp"

namespace wl3::level {

// ---- The map ----

uint8_t ObjectMap::object_at(home::ObjMapBlock block) const
{
	const uint8_t pair = mem_[address(block)];
	return block.parity & 1 ? pair >> 4 : pair & 0x0f;
}

void ObjectMap::put_object_at(home::ObjMapBlock block, uint8_t object)
{
	Byte pair = mem_[address(block)];
	if (block.parity & 1)
		pair = static_cast<uint8_t>((pair & 0x0f) | object << 4 | object >> 4);
	else
		pair = static_cast<uint8_t>((pair & 0xf0) | object);
}

// The object map's block at hPos, its SRAM bank mapped (and in wccec)
home::ObjMapBlock ObjectMap::map_block_at_hpos()
{
	home::ObjMapBlock block = home::obj_map_block(gb_, mem_.point());
	uint8_t bank = BANK_sLevelBlockObjectMap;
	block.row = mem_.object_spawn_block_y();
	for (; bank < BANK_sLevelBlockObjectMap + 2 && block.row >= MAP_END; bank++)
		block.row = static_cast<uint8_t>(block.row - (MAP_END - MAP_TOP));
	mem_.object_map_bank() = bank;
	map_sram(bank);
	return block;
}

void ObjectMap::next_across(home::ObjMapBlock &block)
{
	if (!block.parity)
		block.col++;
	block.parity ^= 1;
}

// Down a row, and back to the left of the view
void ObjectMap::next_row_of_view(home::ObjMapBlock &block)
{
	block.col = static_cast<uint8_t>(block.col - BLOCKS_IN_VIEW / 2);
	if (++block.row != MAP_END)
		return;
	block.row = MAP_TOP;
	mem_.object_map_bank() = static_cast<uint8_t>(mem_.object_map_bank() + 1);
	map_sram(mem_.object_map_bank());
}

void ObjectMap::spawn(uint8_t object, uint16_t block)
{
	in_objects_wram([&] {
		routines_.in_bank(BANK_SpawnObject, ADDR_SpawnObject, [&] { spawn_object(gb_, object, block); });
	});
}

// ---- A room's start ----

// Within the room's limits (wc0c4 to wc0c7)
bool ObjectMap::in_room(home::ObjMapBlock block) const
{
	const uint8_t left = mem_.unk_c0c6(), right = mem_.unk_c0c7();
	if (static_cast<uint8_t>(right - 1) < block.col || left > block.col)
		return false;
	const uint8_t above = mem_.object_map_bank() == BANK_sLevelBlockObjectMap ? 0 : MAP_END - MAP_TOP;
	const uint8_t top = static_cast<uint8_t>(mem_.unk_c0c5() - above), bottom = static_cast<uint8_t>(mem_.unk_c0c4() - above - 1);
	return bottom >= block.row && top <= block.row;
}

void ObjectMap::spawn_in_view()
{
	mem_.pos_y() = mem_.block_y();
	mem_.pos_x() = mem_.block_x();
	home::ObjMapBlock block = map_block_at_hpos();
	mem_.unused_object_parity() = 1;
	block.parity = 1;
	for (int down = 0; down < BLOCKS_IN_VIEW; down++) {
		for (int across = 0; across < BLOCKS_IN_VIEW; across++) {
			const uint8_t object = object_at(block);
			if (object && object != WARIO_SPAWN && in_room(block)) {
				home::obj_map_block_to_hpos(gb_, block);
				spawn(object, static_cast<uint16_t>(block.row << 8 | home::level_col(block.col, block.parity)));
			}
			next_across(block);
		}
		next_row_of_view(block);
	}
}

void ObjectMap::find_wario_spawn()
{
	const uint8_t screen = mem_.wario_spawn_pos();
	mem_.pos_x() = static_cast<uint16_t>((screen & 0x0f) << 8);
	mem_.pos_y() = static_cast<uint16_t>((screen >> 4) << 8);
	home::ObjMapBlock block = map_block_at_hpos();
	for (int across = 0; object_at(block) != WARIO_SPAWN;) {
		next_across(block);
		if (++across == BLOCKS_IN_VIEW) {
			across = 0;
			next_row_of_view(block);
		}
	}
	home::obj_map_block_to_hpos(gb_, block);
}

// ---- What scrolls into view ----

// The first block to look at, its SRAM bank mapped; false once the level's
// over
bool ObjectMap::find_edge(uint16_t &block)
{
	if (mem_.level_end_screen())
		return false;
	block = home::block_ptr(gb_, mem_.block_point()).ptr;
	map_sram(mem_.block_ptr_bank());
	return true;
}

void ObjectMap::spawn_at(uint16_t block)
{
	if (!(mem_[block] & BLOCK_HAS_OBJECT))
		return;
	const uint8_t row = static_cast<uint8_t>(block >> 8), column = static_cast<uint8_t>(block);
	const uint8_t object = object_at(home::obj_map_col(gb_, row, column));
	if (!object)
		return;
	home::level_block_to_hpos(gb_, row, column);
	spawn(object, block);
}

void ObjectMap::spawn_column()
{
	uint16_t block;
	if (!find_edge(block))
		return;
	for (int i = 0; i < COLUMN_BLOCKS; i++) {
		spawn_at(block);
		block = static_cast<uint16_t>(block + 0x100);
		if (block >> 8 == MAP_END) {
			block = static_cast<uint16_t>(MAP_TOP << 8 | (block & 0xff));
			mem_.block_ptr_bank() = static_cast<uint8_t>(mem_.block_ptr_bank() + 1);
			map_sram(mem_.block_ptr_bank());
		}
	}
}

void ObjectMap::spawn_row()
{
	uint16_t block;
	if (!find_edge(block))
		return;
	for (int i = 0; i < ROW_BLOCKS; i++) {
		spawn_at(block);
		block = static_cast<uint16_t>((block & 0xff00) | static_cast<uint8_t>(block + 1));
	}
}

// ---- An object's block ----

ObjectMap::Place ObjectMap::place_of(ObjectSlot object) const
{
	uint8_t bank = BANK_sLevelBlockObjectMap, page = object.unk02();
	for (; bank < BANK_sLevelBlockObjectMap + 2 && page >= MAP_END; bank++)
		page = static_cast<uint8_t>(page - (MAP_END - MAP_TOP));
	return {bank, static_cast<uint16_t>(page << 8 | object.unk01())};
}

home::ObjMapBlock ObjectMap::map_block_of(ObjectSlot object)
{
	const Place place = place_of(object);
	mem_.block_ptr_bank() = place.bank;
	const home::ObjMapBlock block = home::obj_map_col(gb_, static_cast<uint8_t>(place.ptr >> 8), static_cast<uint8_t>(place.ptr));
	map_sram(mem_.object_map_bank());
	return block;
}

void ObjectMap::mark_unspawned(Place place)
{
	in_sram(place.bank, [&] { mem_[place.ptr] |= BLOCK_HAS_OBJECT; });
}

void ObjectMap::despawn(uint16_t at)
{
	in_objects_wram([&] {
		const ObjectSlot object = mem_.object(at);
		in_sram(BANK_sLevelBlockObjectMap, [&] {
			const Place place = place_of(object);
			object.flags() = 0;
			mark_unspawned(place);
		});
	});
}

void ObjectMap::set(uint16_t at, uint8_t id)
{
	in_objects_wram([&] {
		const ObjectSlot object = mem_.object(at);
		in_sram(BANK_sLevelBlockObjectMap, [&] {
			put_object_at(map_block_of(object), id);
			Place place;
			in_sram(BANK_sLevelBlockObjectMap, [&] {
				place = place_of(object);
				mark_unspawned(place);
			});
			mem_.block_ptr_bank() = place.bank;
			home::level_block_to_hpos(gb_, static_cast<uint8_t>(place.ptr >> 8), static_cast<uint8_t>(place.ptr));
			routines_.in_bank(BANK_SpawnObject, ADDR_SpawnObject, [&] { spawn_object(gb_, id, place.ptr); });
		});
	});
}

void ObjectMap::clear(uint16_t at)
{
	in_objects_wram([&] {
		const ObjectSlot object = mem_.object(at);
		in_sram(BANK_sLevelBlockObjectMap, [&] { put_object_at(map_block_of(object), 0); });
	});
}

void despawn_object(GB *gb, ObjectSlot object) { ObjectMap(gb).despawn(object.addr()); }
void set_object_block(GB *gb, ObjectSlot object, uint8_t nybble) { ObjectMap(gb).set(object.addr(), nybble); }
void clear_object_block(GB *gb, ObjectSlot object) { ObjectMap(gb).clear(object.addr()); }

} // namespace wl3::level

using wl3::level::ObjectMap;

// No caller reads a register these leave. (SpawnRowEdgeObjects goes down a
// column of blocks, for a scroll along a row, and SpawnColEdgeObjects
// across.)
PORT_EX(SpawnRowEdgeObjects, 0, ALL_REGISTERS) { ObjectMap(gb).spawn_column(); }
PORT_EX(SpawnColEdgeObjects, 0, ALL_REGISTERS) { ObjectMap(gb).spawn_row(); }
PORT_EX(Func_896f, 0, ALL_REGISTERS) { ObjectMap(gb).spawn_in_view(); }
PORT_EX(DespawnObject, 0, ALL_REGISTERS) { ObjectMap(gb).despawn(static_cast<uint16_t>(REG_HL(gb) - OBJ_UNK_02)); }
PORT_EX(Func_ba42, 0, ALL_REGISTERS) { ObjectMap(gb).set(static_cast<uint16_t>(REG_HL(gb) - OBJ_UNK_02), gb->cpu.e); }
PORT_EX(Func_bb2d, 0, ALL_REGISTERS) { ObjectMap(gb).clear(static_cast<uint16_t>(REG_HL(gb) - OBJ_UNK_02)); }
