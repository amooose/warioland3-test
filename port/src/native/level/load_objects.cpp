// A room's objects (load_objects.asm). See load_objects.hpp.
#include "load_objects.hpp"
#include "../home/pals.hpp"

namespace wl3::level {

// ---- A new object ----

int ObjectLoader::free_slot() const
{
	for (int n = 0; n < NUM_OBJECTS; n++) {
		if (!mem_.object_slot(n).active())
			return n;
	}
	return -1;
}

void ObjectLoader::spawn(uint8_t object, uint16_t block)
{
	const uint8_t x_screen = mem_.pos_x().hi();
	if (x_screen >= LEVEL_WIDTH / 16)
		return;
	const int n = free_slot();
	if (n < 0 || !(mem_[block] & BLOCK_HAS_OBJECT))
		return;
	mem_[block] &= ~BLOCK_HAS_OBJECT;

	ObjectSlot obj = mem_.object_slot(n);
	obj.unk01() = static_cast<uint8_t>(block);
	obj.unk02() = static_cast<uint8_t>(((mem_.object_map_bank() - 1) << 5) + (block >> 8));
	obj.y() = mem_.pos_y();
	obj.x().lo() = mem_.pos_x().lo();
	obj.x().hi() = x_screen;

	const RomPtr data(gb_, BANK_SpawnObject, Word(gb_, wObjDataPointers + static_cast<uint8_t>((object - 1) << 1)));
	obj.id() = data[0];
	obj.interaction_type() = data[1];
	obj.coll_box_top() = data[2];
	obj.coll_box_bottom() = 0;
	obj.frame() = 0;
	obj.oam_ptr() = data.word(3);
	obj.frame_duration() = 0x7f;
	obj.sub_state() = 1 | OBJSUBFLAG_UNINITIALISED;
	obj.state() = OBJSTATE_00;
	obj.action() = 2 | (1 << 7);
	obj.update_function() = data.word(5);
	obj.flags() = data[7] | OBJFLAG_ACTIVE | OBJFLAG_INVISIBLE;
}

// (the asm goes through the fields with inc e, so they stay in a page)
void ObjectLoader::fill_in(uint8_t x_hi, uint16_t x_at, uint16_t data)
{
	mem_[x_at] = x_hi;
	const uint16_t id_at = static_cast<uint16_t>(x_at + 1);
	RomPtr src(gb_, BANK__CreateObjectFromCurObjPos, data);
	auto set = [&](uint8_t field, uint8_t value) {
		mem_[static_cast<uint16_t>((id_at & 0xff00) | static_cast<uint8_t>(id_at + field - OBJ_ID))] = value;
	};
	auto copy = [&](uint8_t first, uint8_t last) {
		for (uint8_t field = first; field <= last; field++, ++src)
			set(field, *src);
	};
	copy(OBJ_ID, OBJ_COLLBOX_RIGHT);
	copy(OBJ_OAM_PTR, OBJ_OAM_PTR + 3); // and its frameset
	set(OBJ_FRAME_DURATION, 0);
	set(OBJ_FRAMESET_OFFSET, 0);
	copy(OBJ_STATE_DURATION, OBJ_STATE);
	set(OBJ_ACTION, OBJACTION_NONE);
	copy(OBJ_UPDATE_FUNCTION, OBJ_UPDATE_FUNCTION + 1);
	set(OBJ_FLAGS, *src | OBJFLAG_ACTIVE | OBJFLAG_TRANSIENT);
}

bool ObjectLoader::new_object(ObjectSlot &object)
{
	const int n = free_slot();
	if (n < 0)
		return false;
	object = mem_.object_slot(n);
	object.flags() = OBJFLAG_ACTIVE | OBJFLAG_TRANSIENT;
	object.unk01() = mem_.cur_obj_unk01();
	object.unk02() = mem_.cur_obj_unk02();
	return true;
}

void ObjectLoader::create_here(uint16_t data)
{
	ObjectSlot object = mem_.object_slot(0);
	if (!new_object(object))
		return;
	object.y() = mem_.cur_obj_y();
	object.x().lo() = mem_.cur_obj_x().lo();
	fill_in(mem_.cur_obj_x().hi(), object.addr() + OBJ_X_POS + 1, data);
}

void ObjectLoader::create_nearby(uint16_t data)
{
	ObjectSlot object = mem_.object_slot(0);
	if (!new_object(object))
		return;
	const RomPtr offset(gb_, BANK__CreateObjectAtRelativePos, data);
	object.y() = static_cast<uint16_t>(mem_.cur_obj_y() + static_cast<int8_t>(offset[0]));
	const auto x = static_cast<uint16_t>(mem_.cur_obj_x() + static_cast<int8_t>(offset[1]));
	object.x().lo() = static_cast<uint8_t>(x);
	fill_in(static_cast<uint8_t>(x >> 8), object.addr() + OBJ_X_POS + 1, data + 2);
}

// Those from the object map go back to it
void ObjectLoader::despawn_all()
{
	for (int n = 0; n < NUM_OBJECTS; n++) {
		ObjectSlot object = mem_.object_slot(n);
		if (!object.active())
			continue;
		if (object.flags() & OBJFLAG_TRANSIENT) {
			object.flags() = 0;
			continue;
		}
		routines_.in_bank(BANK_DespawnObject, ADDR_DespawnObject,
			[&] { despawn_object(gb_, static_cast<uint16_t>(object.addr() + OBJ_UNK_02)); });
	}
}

// ---- A room's object group ----

// Up to count pointers into wObjDataPointers, or to a $ffxx one; returns
// what follows them
RomPtr ObjectLoader::load_pointers(RomPtr from, uint8_t count)
{
	const uint16_t page = wObjDataPtr01 & 0xff00;
	uint8_t at = static_cast<uint8_t>(wObjDataPtr01);
	uint8_t &left = mem_.unk_ffa0();
	for (left = count; left; --left) {
		const uint16_t object = from.word();
		from += 2;
		if (object >> 8 == 0xff)
			break;
		mem_[static_cast<uint16_t>(page | at++)] = static_cast<uint8_t>(object);
		mem_[static_cast<uint16_t>(page | at++)] = static_cast<uint8_t>(object >> 8);
	}
	return from;
}

void ObjectLoader::load_hidden_figure()
{
	load_pointers(ROM(gb_, LoadHiddenFigureData) + 0x1e, 13); // .pointers
}

// A group: the data of the chest, the key and the musical coin, and the
// palette they share; the enemies' graphics, their data and palettes
void ObjectLoader::load_group()
{
	constexpr uint8_t BANK_ENEMY_GFX = 0x68; // of the first slot; one for each
	static constexpr uint16_t SLOTS[] = {v1Tiles0, v1Tiles0 + 0x40 * TILE_SIZE, v1Tiles1, v1Tiles1 + 0x40 * TILE_SIZE};

	for (int i = 0; i < 16; i++)
		Word(gb_, wObjDataPointers + 2 * i) = ADDR_DummyObjectData;
	const uint8_t group = mem_.object_group();
	if (group == OBJECT_GROUP_HIDDEN_FIGURE) {
		load_hidden_figure();
		return;
	}

	const RomPtr entry = ROM(gb_, ObjectGroups) + group * 4;
	const RomPtr items = entry.with_addr(entry.word(0)), enemies = entry.with_addr(entry.word(2));
	for (int i = 0; i < 6; i++)
		mem_[wChestObjDataPtr + i] = items[i];
	home::copy_short(gb_, items + 6, wTempPals2 + 3 * PAL_SIZE, PAL_SIZE);

	mem_[rVBK] = 1;
	uint8_t &set = mem_.unk_ffa0();
	set = enemies[0];
	for (int i = 0; i < 4; i++) {
		const uint8_t bank = static_cast<uint8_t>(BANK_ENEMY_GFX + set + i);
		const RomPtr tiles(gb_, bank, enemies.word(1 + 2 * i));
		routines_.in_bank(bank, ADDR_Decompress, [&] { routines_.decompress(tiles, SLOTS[i]); });
	}
	mem_[rVBK] = 0;
	home::load_obj_pals(gb_, load_pointers(enemies + 9, 13));
}

void spawn_object(GB *gb, uint8_t index, uint16_t at) { ObjectLoader(gb).spawn(index, at); }
void create_object_from_cur_obj_pos(GB *gb, uint16_t params) { ObjectLoader(gb).create_here(params); }
void create_object_at_relative_pos(GB *gb, uint16_t params) { ObjectLoader(gb).create_nearby(params); }
void despawn_all_objects(GB *gb) { ObjectLoader(gb).despawn_all(); }
void load_object_group(GB *gb) { ObjectLoader(gb).load_group(); }

} // namespace wl3::level

using wl3::level::ObjectLoader;

// No caller reads a register these leave
PORT_EX(SpawnObject, 0, ALL_REGISTERS) { ObjectLoader(gb).spawn(gb->cpu.c, REG_DE(gb)); }
PORT_EX(CreateObject_GotPos, 0, ALL_REGISTERS) { ObjectLoader(gb).fill_in(gb->cpu.a, REG_HL(gb), REG_BC(gb)); }
PORT_EX(_CreateObjectFromCurObjPos, 0, ALL_REGISTERS) { ObjectLoader(gb).create_here(REG_BC(gb)); }
PORT_EX(_CreateObjectAtRelativePos, 0, ALL_REGISTERS) { ObjectLoader(gb).create_nearby(REG_BC(gb)); }
PORT_EX(DespawnAllObjects, 0, ALL_REGISTERS) { ObjectLoader(gb).despawn_all(); }
PORT_EX(LoadHiddenFigureData, 0, ALL_REGISTERS) { ObjectLoader(gb).load_hidden_figure(); }
PORT_EX(LoadObjectGroupData, 0, ALL_REGISTERS) { ObjectLoader(gb).load_group(); }
