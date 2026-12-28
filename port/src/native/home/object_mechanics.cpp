// What objects share (src/home/object_mechanics.asm); see
// object_mechanics.hpp.
#include "memory.hpp"
#include "object_mechanics.hpp"

namespace wl3::home {

namespace {

constexpr int NUM_SPRITES = 40, SPRITE_SIZE = 4;

}

void move_object_x(GB *gb, int dx)
{
	Memory mem(gb);
	mem.cur_obj_x() = static_cast<uint16_t>(mem.cur_obj_x() + dx);
}

void move_object_y(GB *gb, int dy)
{
	Memory mem(gb);
	mem.cur_obj_y() = static_cast<uint16_t>(mem.cur_obj_y() + dy);
}

void set_object_frameset_ptr(GB *gb, uint16_t frameset)
{
	Memory mem(gb);
	mem.current_object().frameset_ptr() = frameset;
	mem.cur_obj_frame_duration() = 0;
	mem.cur_obj_frameset_offset() = 0;
}

// UpdateObjSprite, plain: see object_mechanics.hpp
void update_obj_sprite(GB *gb, uint8_t id, const uint8_t *sprite)
{
	Memory mem(gb);
	uint8_t bank = mem.rom_bank();
	// the object's OAM bank, from its id's high nibble
	auto sprite_bank = static_cast<uint8_t>(((id >> 4) & 0x7) | BANK_OAM_180000);
	bankswitch(gb, sprite_bank, ADDR_UpdateObjSprite);
	uint8_t y = sprite[0], x = sprite[1], frame = sprite[2];
	mem.cur_sprite_y_coord() = y;
	mem.cur_sprite_x_coord() = x;
	mem.cur_sprite_frame() = frame;
	// the OAM pointer plus frame * 2 (an 8-bit add a)
	uint16_t entry = static_cast<uint16_t>((sprite[3] | sprite[4] << 8) + static_cast<uint8_t>(frame * 2));
	RomPtr data(gb, sprite_bank, RomPtr(gb, sprite_bank, entry).word());
	uint8_t &used = mem.virtual_oam_byte_size();
	while (used < NUM_SPRITES * SPRITE_SIZE && *data != 0x80) {
		uint8_t *oam = &mem.virtual_oam() + used;
		oam[0] = static_cast<uint8_t>(data[0] + y); // SPRITEOAMSTRUCT_YCOORD
		oam[1] = static_cast<uint8_t>(data[1] + x); // SPRITEOAMSTRUCT_XCOORD
		oam[2] = data[2]; // SPRITEOAMSTRUCT_TILE_ID
		oam[3] = data[3]; // SPRITEOAMSTRUCT_ATTRIBUTES
		used += SPRITE_SIZE;
		data += 4;
	}
	bankswitch(gb, bank, ADDR_UpdateObjSprite);
}

void update_object_animation(GB *gb)
{
	Memory mem(gb);
	uint8_t duration = mem.cur_obj_frame_duration();
	mem.cur_obj_frame_duration() = static_cast<uint8_t>(duration - 1);
	if (duration) // sub 1 / ret nc
		return;
	uint8_t bank = mem.rom_bank();
	bankswitch(gb, BANK_Frameset_68000, ADDR_UpdateObjectAnimation);
	RomPtr frameset(gb, BANK_Frameset_68000, mem.current_object().frameset_ptr());
	RomPtr entry = frameset + mem.cur_obj_frameset_offset();
	if (*entry != 0xff) {
		mem.cur_obj_frame() = *entry;
		mem.cur_obj_frameset_offset() = static_cast<uint8_t>(mem.cur_obj_frameset_offset() + 2);
		mem.cur_obj_frame_duration() = entry[1];
	} else { // .reset
		mem.cur_obj_frameset_offset() = 2;
		mem.cur_obj_frame() = frameset[0];
		mem.cur_obj_frame_duration() = frameset[1];
	}
	bankswitch(gb, bank, ADDR_HomeJumpRet);
}

void update_object_frame(GB *gb)
{
	Memory mem(gb);
	if (mem.cur_obj_frame_duration()) // sub 1 / ret nc
		return;
	uint8_t bank = mem.rom_bank();
	bankswitch(gb, BANK_Frameset_68000, ADDR_UpdateObjectFrame);
	RomPtr frameset(gb, BANK_Frameset_68000, mem.current_object().frameset_ptr());
	uint8_t frame = frameset[mem.cur_obj_frameset_offset()];
	mem.cur_obj_frame() = frame == 0xff ? frameset[0] : frame;
	bankswitch(gb, bank, ADDR_HomeJumpRet);
}

void set_one_way_platform_action(GB *gb)
{
	Memory mem(gb);
	if (mem.cur_obj_flags() & OBJFLAG_STEPPED)
		return;
	// wCurObjCollBoxTop + wCurObjScreenYPos + $2a + 3, against Wario's + $2a
	auto top = static_cast<uint8_t>(mem.cur_obj_screen_y_pos() + 0x2a + 3 + mem.cur_obj_coll_box_top());
	if (static_cast<uint8_t>(mem.wario_screen_y_pos() + 0x2a) < top)
		return; // Wario is over the collision box
	mem.cur_obj_action() = (1 << NO_ACTIONS_F) | 1; // no_actions_for 1
}

} // namespace wl3::home
