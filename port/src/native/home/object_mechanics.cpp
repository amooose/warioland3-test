// What objects share (src/home/object_mechanics.asm); see
// object_mechanics.hpp.
#include "memory.hpp"
#include "object_mechanics.hpp"
#include "../data/home/object_mechanics.hpp"

namespace wl3::home {

namespace {

constexpr int NUM_SPRITES = 40, SPRITE_SIZE = 4;

}

void move_object_x(GB *gb, int dx)
{
	const state::Object object(gb);
	object.x() = static_cast<uint16_t>(object.x() + dx);
}

void move_object_y(GB *gb, int dy)
{
	const state::Object object(gb);
	object.y() = static_cast<uint16_t>(object.y() + dy);
}

void set_object_frameset_ptr(GB *gb, uint16_t frameset)
{
	const state::Object object(gb);
	object.current().frameset_ptr() = frameset;
	object.frame_duration() = 0;
	object.frameset_offset() = 0;
}

// UpdateObjSprite, plain: see object_mechanics.hpp
void update_obj_sprite(GB *gb, uint8_t id, const uint8_t *sprite)
{
	const state::Sprites sprites(gb);
	// the object's OAM bank, from its id's high nibble
	auto sprite_bank = static_cast<uint8_t>(((id >> 4) & 0x7) | sprites::OBJ_SPRITE);
	uint8_t y = sprite[0], x = sprite[1], frame = sprite[2];
	sprites.cur_sprite_y_coord() = y;
	sprites.cur_sprite_x_coord() = x;
	sprites.cur_sprite_frame() = frame;
	// the OAM pointer plus frame * 2 (an 8-bit add a)
	uint16_t entry = static_cast<uint16_t>((sprite[3] | sprite[4] << 8) + static_cast<uint8_t>(frame * 2));
	RomPtr data(gb, sprite_bank, RomPtr(gb, sprite_bank, entry).word());
	uint8_t &used = sprites.virtual_oam_byte_size();
	while (used < NUM_SPRITES * SPRITE_SIZE && *data != 0x80) {
		uint8_t *oam = &sprites.virtual_oam() + used;
		oam[0] = static_cast<uint8_t>(data[0] + y); // SPRITEOAMSTRUCT_YCOORD
		oam[1] = static_cast<uint8_t>(data[1] + x); // SPRITEOAMSTRUCT_XCOORD
		oam[2] = data[2]; // SPRITEOAMSTRUCT_TILE_ID
		oam[3] = data[3]; // SPRITEOAMSTRUCT_ATTRIBUTES
		used += SPRITE_SIZE;
		data += 4;
	}
}

void update_object_animation(GB *gb)
{
	const state::Object object(gb);
	uint8_t duration = object.frame_duration();
	object.frame_duration() = static_cast<uint8_t>(duration - 1);
	if (duration) // sub 1 / ret nc
		return;
	RomPtr frameset(gb, frames::OBJECT_ANIMATION, object.current().frameset_ptr());
	RomPtr entry = frameset + object.frameset_offset();
	if (*entry != 0xff) {
		object.frame() = *entry;
		object.frameset_offset() = static_cast<uint8_t>(object.frameset_offset() + 2);
		object.frame_duration() = entry[1];
	} else { // .reset
		object.frameset_offset() = 2;
		object.frame() = frameset[0];
		object.frame_duration() = frameset[1];
	}
}

void update_object_frame(GB *gb)
{
	const state::Object object(gb);
	if (object.frame_duration()) // sub 1 / ret nc
		return;
	RomPtr frameset(gb, frames::OBJECT_ANIMATION, object.current().frameset_ptr());
	uint8_t frame = frameset[object.frameset_offset()];
	object.frame() = frame == 0xff ? frameset[0] : frame;
}

void set_one_way_platform_action(GB *gb)
{
	const state::Object object(gb);
	const state::Wario wario(gb);
	if (object.flags() & OBJFLAG_STEPPED)
		return;
	// wCurObjCollBoxTop + wCurObjScreenYPos + $2a + 3, against Wario's + $2a
	auto top = static_cast<uint8_t>(object.screen_y_pos() + 0x2a + 3 + object.coll_box_top());
	if (static_cast<uint8_t>(wario.screen_y_pos() + 0x2a) < top)
		return; // Wario is over the collision box
	object.action() = (1 << NO_ACTIONS_F) | 1; // no_actions_for 1
}

} // namespace wl3::home
