// The game's RAM structs (the disassembly's src/macros/wram.asm) as views: a
// class per struct, its fields by name, over the original's bytes. The layout
// and the byte orders are the original's (the traces and the fuzzer compare
// memory), a view is just where its struct starts.
#pragma once

#include "native.hpp"

namespace wl3 {

// A struct of SIZE bytes kept in WRAM bank BANK
template <int BANK, int SIZE>
class Struct {
public:
	Struct(GB *gb, uint16_t base) : gb_(gb), base_(base), bytes_(stored_struct(gb, BANK, base, SIZE)) {}
	// None: what was looked for isn't there
	explicit Struct(GB *gb) : gb_(gb), base_(0), bytes_(nowhere()) {}
	uint16_t addr() const { return base_; }

protected:
	uint8_t &byte(int offset) const { return bytes_[offset]; }
	Little16 &word(int offset) const { return reinterpret_cast<Little16 &>(bytes_[offset]); }
	Big16 &word_be(int offset) const { return reinterpret_cast<Big16 &>(bytes_[offset]); }

	GB *gb_;
	uint16_t base_;
	uint8_t *bytes_;
};

// sprite_oam_struct: where a sprite is and what it shows
template <int BANK, int SIZE>
class Sprite : public Struct<BANK, SIZE> {
	using Base = Struct<BANK, SIZE>;

public:
	using Base::Base;
	uint8_t &y() const { return this->byte(0); }
	uint8_t &x() const { return this->byte(1); }
	uint8_t &frame() const { return this->byte(2); }
	uint8_t &attributes() const { return this->byte(3); }
	const uint8_t *oam() const { return &y(); } // the four
};

// the shadow of a cutscene's object
class ShadowSprite : public Sprite<2, 4> {
public:
	using Sprite::Sprite;
};

// a sprite in the bank mapped, for the hooks
class SpriteOam : public Sprite<-1, 4> {
public:
	using Sprite::Sprite;
};

// scene_obj_struct: an object of the overworld's and the cutscenes' scenes
// (wSceneObj1 on, wOWUIObj1 on, wCurSceneObj): a sprite and its animation
class SceneObject : public Sprite<2, 8> {
public:
	static constexpr int LENGTH = 8;

	using Sprite::Sprite;
	uint8_t &duration() const { return byte(4); }
	uint8_t &frameset_offset() const { return byte(5); }
	uint8_t &state() const { return byte(6); }
	uint8_t &script_var() const { return byte(7); } // a counter, for most

	// state, from its first frame
	void copy_from(const SceneObject &from) const { for (int i = 0; i < LENGTH; i++) byte(i) = from.byte(i); }
	void clear() const { for (int i = 0; i < LENGTH; i++) byte(i) = 0; }
	void start(uint8_t new_state) const
	{
		duration() = 0;
		frameset_offset() = 0;
		state() = new_state;
	}
};

// hdma_config_struct: a VRAM DMA for V-Blank to do
class HdmaConfig : public Struct<2, 5> {
public:
	using Struct::Struct;
	Big16 &source() const { return word_be(0); }
	Big16 &dest() const { return word_be(2); }
	uint8_t &mode() const { return byte(4); } // the length, as rVDMA_LEN takes it

	void set(uint16_t src, uint16_t to, uint8_t len) const
	{
		source() = src;
		dest() = to;
		mode() = len;
	}
	void set(const uint8_t *state, uint16_t to, uint8_t len) const { set(state::Storage(gb_).address(state), to, len); }
};

// pal_config_struct: palettes for V-Blank to load, or to fade
class PalConfig : public Struct<2, 6> {
public:
	using Struct::Struct;
	static constexpr uint8_t BACKGROUND = static_cast<uint8_t>(rBGPI), SPRITES = static_cast<uint8_t>(rOBPI);
	uint8_t &which() const { return byte(0); } // the set they're of, 0 for nothing to do
	uint8_t &index() const { return byte(1); }
	uint8_t &number() const { return byte(2); }
	Big16 &source() const { return word_be(3); }
	uint8_t &total_steps() const { return byte(5); }

	void set(uint8_t first, uint8_t count, uint16_t src) const
	{
		index() = first;
		number() = count;
		source() = src;
	}
	void set(uint8_t first, uint8_t count, const uint8_t *pals) const { set(first, count, state::Storage(gb_).address(pals)); }
};

// obj_struct: a level object, in one of wObj1 to wObj8 or the current one's
// copy, wCurObj. (Slots start at multiples of their length, $20, so a page
// also names the one at its start: ObjectSlot(mem, wCurObj & 0xff00).)
class ObjectSlot : public Struct<BANK_wObjects, OBJ_STRUCT_LENGTH> {
public:
	using Struct::Struct;

	// whether there is one (find_object's result)
	explicit operator bool() const { return base_ != 0; }
	bool active() const { return flags() & OBJFLAG_ACTIVE; }
	void clear() const { for (int i = 0; i < OBJ_STRUCT_LENGTH; i++) byte(i) = 0; }
	uint8_t &field(int offset) const { return byte(offset); } // OBJ_*
	// from's fields from the first to the last (OBJ_*)
	void copy_from(const ObjectSlot &from, int first, int last) const
	{
		for (int i = first; i <= last; i++)
			byte(i) = from.byte(i);
	}

	uint8_t &flags() const { return byte(OBJ_FLAGS); } // OBJFLAG_*
	uint8_t &map_spot_lo() const { return byte(OBJ_UNK_01); }
	uint8_t &map_spot_hi() const { return byte(OBJ_UNK_02); }
	Little16 &y() const { return word(OBJ_Y_POS); }
	Little16 &x() const { return word(OBJ_X_POS); }
	uint8_t &id() const { return byte(OBJ_ID); }
	uint8_t &interaction_type() const { return byte(OBJ_INTERACTION_TYPE); }
	uint8_t &coll_box_top() const { return byte(OBJ_COLLBOX_TOP); }
	uint8_t &coll_box_bottom() const { return byte(OBJ_COLLBOX_BOTTOM); }
	uint8_t &coll_box_left() const { return byte(OBJ_COLLBOX_LEFT); }
	uint8_t &coll_box_right() const { return byte(OBJ_COLLBOX_RIGHT); }
	uint8_t &screen_y() const { return byte(OBJ_SCREEN_Y_POS); }
	uint8_t &screen_x() const { return byte(OBJ_SCREEN_X_POS); }
	uint8_t &frame() const { return byte(OBJ_FRAME); }
	Little16 &oam_ptr() const { return word(OBJ_OAM_PTR); }
	Little16 &frameset_ptr() const { return word(OBJ_FRAMESET_PTR); }
	uint8_t &frame_duration() const { return byte(OBJ_FRAME_DURATION); }
	uint8_t &frameset_offset() const { return byte(OBJ_FRAMESET_OFFSET); }
	uint8_t &state_duration() const { return byte(OBJ_STATE_DURATION); }
	uint8_t &var1() const { return byte(OBJ_VAR_1); }
	uint8_t &var2() const { return byte(OBJ_VAR_2); }
	uint8_t &var3() const { return byte(OBJ_VAR_3); }
	uint8_t &sub_state() const { return byte(OBJ_SUBSTATE); } // and OBJSUBFLAG_*
	uint8_t &state() const { return byte(OBJ_STATE); }
	uint8_t &action() const { return byte(OBJ_ACTION); }
	uint8_t &touched_side() const { return byte(OBJ_UNK_1D); }
	Little16 &update_function() const { return word(OBJ_UPDATE_FUNCTION); }
	// high byte first, as the asm does through h's page (which may point at
	// the MBC's registers, where the order shows)
	void set_update_function(uint16_t routine) const
	{
		update_function().hi() = static_cast<uint8_t>(routine >> 8);
		update_function().lo() = static_cast<uint8_t>(routine);
	}
};

inline ObjectSlot state::Object::at(uint16_t base) const { return ObjectSlot(gb_, base); }
inline ObjectSlot state::Object::slot(int n) const { return at(static_cast<uint16_t>(wObj1 + n * OBJ_STRUCT_LENGTH)); }
template <class F>
ObjectSlot state::Object::find(F wanted) const
{
	for (int n = 0; n < NUM_OBJECTS; n++)
		if (wanted(slot(n)))
			return slot(n);
	return ObjectSlot(gb_);
}
inline ObjectSlot state::Object::active(uint8_t id) const
{
	return find([id](ObjectSlot o) { return o.id() == id && o.active(); });
}
inline ObjectSlot state::Object::current() const { return at(wCurObj); }
inline SpriteOam Memory::sprite(uint16_t base) const { return SpriteOam(gb_, base); }
inline SceneObject state::SceneObjects::at(uint16_t base) const { return SceneObject(gb_, base); }
inline SceneObject state::SceneObjects::object(int n) const { return at(static_cast<uint16_t>(wCurSceneObj + n * SceneObject::LENGTH)); }
inline SceneObject state::SceneObjects::ui(int n) const { return at(static_cast<uint16_t>(wOWUIObj1 + (n - 1) * SceneObject::LENGTH)); }
inline ShadowSprite state::SceneObjects::shadow(int n) const { return ShadowSprite(gb_, static_cast<uint16_t>(wCurSceneObj + n * 4)); }
inline SceneObject state::SceneWario::object() const { return SceneObject(gb_, wSceneWario); }
inline SceneObject state::MapWario::object() const { return SceneObject(gb_, w2d100); }
inline SceneObject state::SceneObjects::compass() const { return at(wCompassObj); }
inline SceneObject state::SceneObjects::bar_coin() const { return at(wCompassObjFrame); }
inline SceneObject state::MapPath::preview_arrow() const { return SceneObject(gb_, w2d880); }
inline SceneObject state::MapPath::preview_arrow(int n) const { return SceneObject(gb_, static_cast<uint16_t>(w2d800 + n * 0x20)); }
inline PalConfig state::MapPals::bg() const { return at(wPalConfig1); }
inline PalConfig state::MapPals::objects() const { return at(wPalConfig2); }
inline HdmaConfig state::VBlank::scene_tiles() const { return hdma_at(wHDMA); }
inline HdmaConfig state::VBlank::name_tiles() const { return hdma_at(w2d0b5); }
inline HdmaConfig state::VBlank::hdma_at(uint16_t base) const { return HdmaConfig(gb_, base); }
inline PalConfig state::MapPals::at(uint16_t base) const { return PalConfig(gb_, base); }

// particle_struct: a small effect in the level
class Particle : public Struct<0, PARTICLE_STRUCT_LENGTH> {
public:
	using Struct::Struct;
	uint8_t &id() const { return byte(PARTICLE_STRUCT_ID); } // PARTICLE_*, 0 for none
	uint8_t &initialised() const { return byte(PARTICLE_STRUCT_INITIALISED); }
	Big16 &y() const { return word_be(PARTICLE_STRUCT_Y_POS); }
	Big16 &x() const { return word_be(PARTICLE_STRUCT_X_POS); }
	uint8_t &duration() const { return byte(PARTICLE_STRUCT_DURATION); }
	uint8_t &frameset_offset() const { return byte(PARTICLE_STRUCT_FRAMESET_OFFSET); }
	uint8_t &frame() const { return byte(PARTICLE_STRUCT_FRAME); }
};
inline Particle state::Particles::particle(int n) const { return Particle(gb_, static_cast<uint16_t>(wParticles + n * PARTICLE_STRUCT_LENGTH)); }

} // namespace wl3
