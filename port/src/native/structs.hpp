// The game's RAM structs (the disassembly's src/macros/wram.asm) as views: a
// class per struct, its fields by name, over the original's bytes. The layout
// and the byte orders are the original's (the traces and the fuzzer compare
// memory), a view is just where its struct starts.
#pragma once

#include "native.hpp"

namespace wl3 {

class Struct {
public:
	Struct(Memory mem, uint16_t base) : mem_(mem), base_(base) {}
	uint16_t addr() const { return base_; }

protected:
	uint16_t at(int offset) const { return static_cast<uint16_t>(base_ + offset); }
	Byte byte(int offset) const { return mem_[at(offset)]; }
	Word word(int offset) const { return mem_.word(at(offset)); } // low byte first
	WordBE word_be(int offset) const { return WordBE(mem_.gb(), at(offset)); }

	Memory mem_;
	uint16_t base_;
};

// sprite_oam_struct: where a sprite is and what it shows
class SpriteOam : public Struct {
public:
	using Struct::Struct;
	Byte y() const { return byte(0); }
	Byte x() const { return byte(1); }
	Byte frame() const { return byte(2); }
	Byte attributes() const { return byte(3); }
};

// scene_obj_struct: an object of the overworld's and the cutscenes' scenes
// (wSceneObj1 on, wOWUIObj1 on, wCurSceneObj): a sprite and its animation
class SceneObject : public SpriteOam {
public:
	using SpriteOam::SpriteOam;
	Byte duration() const { return byte(4); }
	Byte frameset_offset() const { return byte(5); }
	Byte state() const { return byte(6); }
	Byte unk7() const { return byte(7); } // a counter, for most

	// state, from its first frame
	void start(uint8_t new_state) const
	{
		duration() = 0;
		frameset_offset() = 0;
		state() = new_state;
	}
};

// hdma_config_struct: a VRAM DMA for V-Blank to do
class HdmaConfig : public Struct {
public:
	using Struct::Struct;
	WordBE source() const { return word_be(0); }
	WordBE dest() const { return word_be(2); }
	Byte mode() const { return byte(4); } // the length, as rVDMA_LEN takes it

	void set(uint16_t src, uint16_t to, uint8_t len) const
	{
		source() = src;
		dest() = to;
		mode() = len;
	}
};

// pal_config_struct: palettes for V-Blank to load, or to fade
class PalConfig : public Struct {
public:
	using Struct::Struct;
	Byte reg() const { return byte(0); } // rBGPI or rOBPI's low byte, 0 for none
	Byte index() const { return byte(1); }
	Byte number() const { return byte(2); }
	WordBE source() const { return word_be(3); }
	Byte total_steps() const { return byte(5); }

	void set(uint8_t first, uint8_t count, uint16_t src) const
	{
		index() = first;
		number() = count;
		source() = src;
	}
};

// obj_struct: a level object, in one of wObj1 to wObj8 or the current one's
// copy, wCurObj. (Slots start at multiples of their length, $20, so a page
// also names the one at its start: ObjectSlot(mem, wCurObj & 0xff00).)
class ObjectSlot : public Struct {
public:
	using Struct::Struct;

	// whether there is one (find_object's result)
	explicit operator bool() const { return base_ != 0; }
	bool active() const { return flags() & OBJFLAG_ACTIVE; }

	Byte flags() const { return byte(OBJ_FLAGS); } // OBJFLAG_*
	Byte unk01() const { return byte(OBJ_UNK_01); }
	Byte unk02() const { return byte(OBJ_UNK_02); }
	Word y() const { return word(OBJ_Y_POS); }
	Word x() const { return word(OBJ_X_POS); }
	Byte id() const { return byte(OBJ_ID); }
	Byte interaction_type() const { return byte(OBJ_INTERACTION_TYPE); }
	Byte coll_box_top() const { return byte(OBJ_COLLBOX_TOP); }
	Byte coll_box_bottom() const { return byte(OBJ_COLLBOX_BOTTOM); }
	Byte coll_box_left() const { return byte(OBJ_COLLBOX_LEFT); }
	Byte coll_box_right() const { return byte(OBJ_COLLBOX_RIGHT); }
	Byte screen_y() const { return byte(OBJ_SCREEN_Y_POS); }
	Byte screen_x() const { return byte(OBJ_SCREEN_X_POS); }
	Byte frame() const { return byte(OBJ_FRAME); }
	Word oam_ptr() const { return word(OBJ_OAM_PTR); }
	Word frameset_ptr() const { return word(OBJ_FRAMESET_PTR); }
	Byte frame_duration() const { return byte(OBJ_FRAME_DURATION); }
	Byte frameset_offset() const { return byte(OBJ_FRAMESET_OFFSET); }
	Byte state_duration() const { return byte(OBJ_STATE_DURATION); }
	Byte var1() const { return byte(OBJ_VAR_1); }
	Byte var2() const { return byte(OBJ_VAR_2); }
	Byte var3() const { return byte(OBJ_VAR_3); }
	Byte sub_state() const { return byte(OBJ_SUBSTATE); } // and OBJSUBFLAG_*
	Byte state() const { return byte(OBJ_STATE); }
	Byte action() const { return byte(OBJ_ACTION); }
	Byte unk1d() const { return byte(OBJ_UNK_1D); }
	Word update_function() const { return word(OBJ_UPDATE_FUNCTION); }
	// high byte first, as the asm does through h's page (which may point at
	// the MBC's registers, where the order shows)
	void set_update_function(uint16_t routine) const
	{
		update_function().hi() = static_cast<uint8_t>(routine >> 8);
		update_function().lo() = static_cast<uint8_t>(routine);
	}
};

inline ObjectSlot Memory::object(uint16_t base) const { return ObjectSlot(*this, base); }
inline ObjectSlot Memory::object_slot(int n) const { return object(static_cast<uint16_t>(wObj1 + n * OBJ_STRUCT_LENGTH)); }
template <class F>
ObjectSlot Memory::find_object(F wanted) const
{
	for (int n = 0; n < NUM_OBJECTS; n++)
		if (wanted(object_slot(n)))
			return object_slot(n);
	return object(0);
}
inline ObjectSlot Memory::active_object(uint8_t id) const
{
	return find_object([id](ObjectSlot o) { return o.id() == id && o.active(); });
}
inline ObjectSlot Memory::current_object() const { return object(wCurObj); }
inline SpriteOam Memory::sprite(uint16_t base) const { return SpriteOam(*this, base); }
inline SceneObject Memory::scene_object(uint16_t base) const { return SceneObject(*this, base); }
inline HdmaConfig Memory::hdma_config(uint16_t base) const { return HdmaConfig(*this, base); }
inline PalConfig Memory::pal_config(uint16_t base) const { return PalConfig(*this, base); }

} // namespace wl3
