// A room's objects: loading their data, and putting objects in the object
// slots, from the object map or from another object.
//
// An object's data (its entry in wObjDataPointers): its id, interaction,
// the top of its box, sprites, update function and flags. The creation
// data another object gives has a whole box, a frameset, and a state.
#pragma once

#include "level_part.hpp"
#include "object.hpp"
#include "../data/named.hpp"

namespace wl3::level {

class ObjectLoader : public LevelPart {
public:
	explicit ObjectLoader(GB *gb) : LevelPart(gb, rom::SPAWN_OBJECT_BANK) {}

	// wObjDataPointers, the graphics and the palettes for wObjectGroup
	void load_group();
	void load_hidden_figure();

	// Entry `object` at hPos, for the block at `block` of the block map
	void spawn(uint8_t object, uint16_t block);
	// From the creation data at `data`: where the current object is, or
	// its offset (y, x) from there, which comes first in the data
	void create_here(uint16_t data);
	void create_nearby(uint16_t data);
	// Fills in the rest of a new object, from the high byte of its x (at
	// `x_at`) on
	void fill_in(ObjectSlot object, uint16_t data);
	void despawn_all();

private:
	int free_slot() const; // -1 without one
	bool new_object(ObjectSlot &object); // it has the current one's block
	RomPtr load_pointers(RomPtr from, uint8_t count);
};

void despawn_all_objects(GB *gb); // DespawnAllObjects
void load_object_group(GB *gb); // LoadObjectGroupData

} // namespace wl3::level
