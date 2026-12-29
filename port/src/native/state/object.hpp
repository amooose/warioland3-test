// The object being updated, and the room's.
#pragma once

#include "storage.hpp"

namespace wl3::state {

class Object : public Storage {
public:
	using Storage::Storage;

	uint8_t &group() const { return field<uint8_t, 0>(wObjectGroup); }
	uint8_t &slope_interaction() const { return field<uint8_t, 0>(wObjSlopeInteraction); }
	Big16 &ptr() const { return field<Big16, 0>(wObjPtr); }
	uint8_t &map_bank() const { return field<uint8_t, 0>(wccec); }
	uint8_t &spawn_block_y() const { return field<uint8_t, 0>(wObjectSpawnBlockY); }
	uint8_t &spawn_block_x() const { return field<uint8_t, 0>(wObjectSpawnBlockX); }
	uint8_t &unused_object_parity() const { return field<uint8_t, 0>(wUnused_ObjectParity); }
	uint8_t &objects() const { return field<uint8_t, 1>(wObjects); }
	uint8_t &flags() const { return field<uint8_t, 1>(wCurObjFlags); }
	uint8_t &map_spot_lo() const { return field<uint8_t, 1>(wCurObjUnk01); }
	uint8_t &map_spot_hi() const { return field<uint8_t, 1>(wCurObjUnk02); }
	uint8_t &id() const { return field<uint8_t, 1>(wCurObjId); }
	uint8_t &interaction_type() const { return field<uint8_t, 1>(wCurObjInteractionType); }
	uint8_t &coll_box_top() const { return field<uint8_t, 1>(wCurObjCollBoxTop); }
	uint8_t &coll_box_bottom() const { return field<uint8_t, 1>(wCurObjCollBoxBottom); }
	uint8_t &coll_box_left() const { return field<uint8_t, 1>(wCurObjCollBoxLeft); }
	uint8_t &coll_box_right() const { return field<uint8_t, 1>(wCurObjCollBoxRight); }
	uint8_t &screen_y_pos() const { return field<uint8_t, 1>(wCurObjScreenYPos); }
	uint8_t &screen_x_pos() const { return field<uint8_t, 1>(wCurObjScreenXPos); }
	uint8_t &frame() const { return field<uint8_t, 1>(wCurObjFrame); }
	uint8_t &frameset_ptr() const { return field<uint8_t, 1>(wCurObjFramesetPtr); }
	uint8_t &frame_duration() const { return field<uint8_t, 1>(wCurObjFrameDuration); }
	uint8_t &frameset_offset() const { return field<uint8_t, 1>(wCurObjFramesetOffset); }
	uint8_t &state_duration() const { return field<uint8_t, 1>(wCurObjStateDuration); }
	uint8_t &var1() const { return field<uint8_t, 1>(wCurObjVar1); }
	uint8_t &var2() const { return field<uint8_t, 1>(wCurObjVar2); }
	uint8_t &var3() const { return field<uint8_t, 1>(wCurObjVar3); }
	uint8_t &sub_state() const { return field<uint8_t, 1>(wCurObjSubState); }
	uint8_t &state() const { return field<uint8_t, 1>(wCurObjState); }
	uint8_t &action() const { return field<uint8_t, 1>(wCurObjAction); }
	uint8_t &touched_side() const { return field<uint8_t, 1>(wCurObjUnk1d); }
	uint8_t &update_function() const { return field<uint8_t, 1>(wCurObjUpdateFunction); }
	uint8_t &backup() const { return hram_field<uint8_t>(hCurObjBackup); }
	uint8_t &thrown_obj_interaction_type() const { return hram_field<uint8_t>(hThrownObjInteractionType); }
	uint8_t &fall_speed() const { return hram_field<uint8_t>(hffa0); }
	uint8_t &objects_left() const { return hram_field<uint8_t>(hffa0); }
	uint8_t &collided_obj_state_light() const { return hram_field<uint8_t>(hCollidedObjState_Light); }
	uint8_t &thrown_obj_state_light() const { return hram_field<uint8_t>(hThrownObjState_Light); }
	uint8_t &collided_obj_state_heavy() const { return hram_field<uint8_t>(hCollidedObjState_Heavy); }
	uint8_t &thrown_obj_state_heavy() const { return hram_field<uint8_t>(hThrownObjState_Heavy); }
	Little16 &y() const { return field<Little16, 1>(wCurObjYPos); }
	Little16 &x() const { return field<Little16, 1>(wCurObjXPos); }
	uint8_t &item_data(int n) const { return field<uint8_t, BANK_wChestObjDataPtr>(static_cast<uint16_t>(wChestObjDataPtr + n)); } // the chest's, the key's and the coin's
	// the data of the room's kinds of objects
	Little16 &data(int n) const { return field<Little16, BANK_wObjDataPointers>(static_cast<uint16_t>(wObjDataPointers + 2 * n)); }

	// The structs (structs.hpp): the object at base, in slot n (0 to 7), the
	// current one, and the first slot's object wanted() is true of, or the first
	// active one with the id; false (as a bool) if none
	ObjectSlot at(uint16_t base) const;
	ObjectSlot slot(int n) const;
	ObjectSlot current() const;
	template <class F>
	ObjectSlot find(F wanted) const;
	ObjectSlot active(uint8_t id) const;
};

} // namespace wl3::state
