// A room's objects (load_objects.asm). See load_objects.hpp.
#include "load_objects.hpp"
#include "../home/pals.hpp"
#include "../data/named.hpp"
#include "../../coop/coop.hpp"

namespace wl3::level {

// ---- A new object ----

int ObjectLoader::free_slot() const
{
	for (int n = 0; n < NUM_OBJECTS; n++) {
		if (!object_.slot(n).active())
			return n;
	}
	return -1;
}

void ObjectLoader::spawn(uint8_t object, uint16_t block)
{
	const uint8_t x_screen = blocks_state_.pos_x().hi();
	if (x_screen >= LEVEL_WIDTH / 16)
		return;
	const int n = free_slot();
	if (n < 0 || !(mem_[block] & BLOCK_HAS_OBJECT))
		return;
	const uint8_t spot_hi = static_cast<uint8_t>(((object_.map_bank() - 1) << 5) + (block >> 8));
	if (coop::partner_has(spot_hi, static_cast<uint8_t>(block)))
		return;
	mem_[block] &= ~BLOCK_HAS_OBJECT;

	ObjectSlot obj = object_.slot(n);
	obj.map_spot_lo() = static_cast<uint8_t>(block);
	obj.map_spot_hi() = spot_hi;
	obj.y() = blocks_state_.pos_y();
	obj.x().lo() = blocks_state_.pos_x().lo();
	obj.x().hi() = x_screen;

	const RomPtr data(gb_, rom::SPAWN_OBJECT_BANK, object_.data(static_cast<uint8_t>(object - 1) & 0x7f));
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

// All after its position
void ObjectLoader::fill_in(ObjectSlot object, uint16_t data)
{
	RomPtr src(gb_, rom::CREATE_OBJECT_FROM_CUR_OBJ_POS_BANK, data);
	auto copy = [&](uint8_t first, uint8_t last) {
		for (uint8_t field = first; field <= last; field++, ++src)
			object.field(field) = *src;
	};
	copy(OBJ_ID, OBJ_COLLBOX_RIGHT);
	copy(OBJ_OAM_PTR, OBJ_OAM_PTR + 3); // and its frameset
	object.frame_duration() = 0;
	object.frameset_offset() = 0;
	copy(OBJ_STATE_DURATION, OBJ_STATE);
	object.action() = OBJACTION_NONE;
	copy(OBJ_UPDATE_FUNCTION, OBJ_UPDATE_FUNCTION + 1);
	object.flags() = *src | OBJFLAG_ACTIVE | OBJFLAG_TRANSIENT;
}

bool ObjectLoader::new_object(ObjectSlot &object)
{
	const int n = free_slot();
	if (n < 0)
		return false;
	object = object_.slot(n);
	object.flags() = OBJFLAG_ACTIVE | OBJFLAG_TRANSIENT;
	object.map_spot_lo() = object_.map_spot_lo();
	object.map_spot_hi() = object_.map_spot_hi();
	return true;
}

void ObjectLoader::create_here(uint16_t data)
{
	ObjectSlot object = object_.slot(0);
	if (!new_object(object))
		return;
	object.y() = object_.y();
	object.x() = object_.x();
	fill_in(object, data);
}

void ObjectLoader::create_nearby(uint16_t data)
{
	ObjectSlot object = object_.slot(0);
	if (!new_object(object))
		return;
	const RomPtr offset(gb_, rom::CREATE_OBJECT_AT_RELATIVE_POS_BANK, data);
	object.y() = static_cast<uint16_t>(object_.y() + static_cast<int8_t>(offset[0]));
	object.x() = static_cast<uint16_t>(object_.x() + static_cast<int8_t>(offset[1]));
	fill_in(object, data + 2);
}

// Those from the object map go back to it
void ObjectLoader::despawn_all()
{
	for (int n = 0; n < NUM_OBJECTS; n++) {
		ObjectSlot object = object_.slot(n);
		if (!object.active())
			continue;
		if (object.flags() & OBJFLAG_TRANSIENT) {
			object.flags() = 0;
			continue;
		}
		despawn_object(gb_, object);
	}
}

// ---- A room's object group ----

// The enemies' data come after the chest's, the key's and the coin's
constexpr int FIRST_ENEMY = (wObjDataPtr01 - wObjDataPointers) / 2;

// Up to count pointers into the kinds of objects, or to a $ffxx one; returns
// what follows them
RomPtr ObjectLoader::load_pointers(RomPtr from, uint8_t count)
{
	int n = FIRST_ENEMY;
	uint8_t &left = object_.objects_left();
	for (left = count; left; --left) {
		const uint16_t object = from.word();
		from += 2;
		if (object >> 8 == 0xff)
			break;
		object_.data(n++) = object;
	}
	return from;
}

void ObjectLoader::load_hidden_figure()
{
	load_pointers(rom::LOAD_HIDDEN_FIGURE_DATA.at(gb_) + 0x1e, 13); // .pointers
}

// A group: the data of the chest, the key and the musical coin, and the
// palette they share; the enemies' graphics, their data and palettes
void ObjectLoader::load_group()
{
	constexpr uint8_t BANK_ENEMY_GFX = 0x68; // of the first slot; one for each
	static constexpr uint16_t SLOTS[] = {v1Tiles0, v1Tiles0 + 0x40 * TILE_SIZE, v1Tiles1, v1Tiles1 + 0x40 * TILE_SIZE};

	for (int i = 0; i < 16; i++)
		object_.data(i) = rom::DUMMY_OBJECT_DATA;
	const uint8_t group = object_.group();
	if (group == OBJECT_GROUP_HIDDEN_FIGURE) {
		load_hidden_figure();
		return;
	}

	const RomPtr entry = rom::OBJECT_GROUPS.at(gb_) + group * 4;
	const RomPtr items = entry.with_addr(entry.word(0)), enemies = entry.with_addr(entry.word(2));
	for (int i = 0; i < 6; i++)
		object_.item_data(i) = items[i];
	home::copy_short(gb_, items + 6, screen_.ob_pals(3), PAL_SIZE);

	display_.use_vram(1);
	uint8_t &set = object_.objects_left();
	set = enemies[0];
	for (int i = 0; i < 4; i++) {
		const uint8_t bank = static_cast<uint8_t>(BANK_ENEMY_GFX + set + i);
		const RomPtr tiles(gb_, bank, enemies.word(1 + 2 * i));
		routines_.decompress(tiles, SLOTS[i]);
	}
	display_.use_vram(0);
	home::load_obj_pals(gb_, load_pointers(enemies + 9, 13));
}

void spawn_object(GB *gb, uint8_t index, uint16_t at) { ObjectLoader(gb).spawn(index, at); }
void create_object_from_cur_obj_pos(GB *gb, uint16_t params) { ObjectLoader(gb).create_here(params); }
void create_object_at_relative_pos(GB *gb, uint16_t params) { ObjectLoader(gb).create_nearby(params); }
void despawn_all_objects(GB *gb) { ObjectLoader(gb).despawn_all(); }
void load_object_group(GB *gb) { ObjectLoader(gb).load_group(); }

} // namespace wl3::level
